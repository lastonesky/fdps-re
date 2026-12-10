#include "fdps_battle.h"

#include <string.h>

/* 原版 attrNN0.dat：每 tile 4 字节，+2 = 移动消耗，+3 = 标志。
 * 原版 sub_10DE0 的 Dijkstra：
 *   cost[起点]=0；四方向扩展；新cost = 当前cost + 目标格地形消耗；
 *   目标格标志 &0x40 (占用/墙) 则阻挡；标志 &0x80 则 cost 钳到 range；
 *   仅当 新cost <= range 且 新cost < 已有cost 才更新并入队 —— 即最短路。 */
static uint8_t terrain_cost(const uint8_t *attr, size_t n, int tile) {
    size_t off = 17 + 4 * (size_t)tile + 2;
    if (!attr || off >= n) return 1;
    return attr[off] ? attr[off] : 1;
}

static uint8_t terrain_flag(const uint8_t *attr, size_t n, int tile) {
    size_t off = 17 + 4 * (size_t)tile + 3;
    if (!attr || off >= n) return 0;
    return attr[off];
}

int fdps_battle_grid_init(fdps_battle_grid_t *g, const uint8_t *mpl, size_t mpl_size,
                          const uint8_t *attr, size_t attr_size) {
    memset(g, 0, sizeof *g);
    if (!mpl || mpl_size < 11) return -1;
    int w = mpl[7] | (mpl[8] << 8);
    int h = mpl[9] | (mpl[10] << 8);
    if (w <= 0 || h <= 0 || w > BATTLE_MAX_W || h > BATTLE_MAX_H) return -1;
    if (mpl_size < (size_t)(11 + 2 * w * h)) return -1;
    g->w = w; g->h = h;
    for (int i = 0; i < w * h; ++i) {
        int t = mpl[11 + 2 * i] | (mpl[12 + 2 * i] << 8);
        g->tile[i] = (uint16_t)t;
        g->cost[i] = terrain_cost(attr, attr_size, t);
        g->flag[i] = terrain_flag(attr, attr_size, t);
    }
    g->valid = 1;
    return 0;
}

void fdps_battle_grid_occupy(fdps_battle_grid_t *g, const uint8_t *units, int count) {
    if (!g->valid) return;
    memset(g->blocked, 0, sizeof g->blocked);
    for (int i = 0; i < count; ++i) {
        int x = units[80 * i];
        int y = units[80 * i + 1];
        if (x < 0 || x >= g->w || y < 0 || y >= g->h) continue;
        g->blocked[y * g->w + x] = 1;
    }
}

void fdps_battle_reachable(fdps_battle_grid_t *g, int sx, int sy, int range) {
    memset(g->dist, 0xFF, sizeof g->dist);
    if (!g->valid || sx < 0 || sx >= g->w || sy < 0 || sy >= g->h) return;
    if (range < 0) return;
    int w = g->w, h = g->h;
    /* 队列容量：网格格数（每格最多入队一次，因只在严格更小时更新） */
    uint16_t queue[BATTLE_MAX_W * BATTLE_MAX_H];
    int qh = 0, qt = 0;
    int start = sy * w + sx;
    g->dist[start] = 0;
    queue[qt++] = (uint16_t)start;
    static const int DX[4] = {0, 1, 0, -1};
    static const int DY[4] = {-1, 0, 1, 0};
    while (qh < qt) {
        int cur = queue[qh++];
        int cx = cur % w, cy = cur / w;
        uint8_t d = g->dist[cur];
        for (int k = 0; k < 4; ++k) {
            int nx = cx + DX[k], ny = cy + DY[k];
            if (nx < 0 || nx >= w || ny < 0 || ny >= h) continue;
            int ni = ny * w + nx;
            /* 原版：邻格标志 &0x40（墙）或单位占用则阻挡；
             * 起点外的格若被其他单位占据也不可进入 */
            if ((g->flag[ni] & 0x40) || g->blocked[ni]) continue;
            int nd = d + g->cost[ni];
            if (nd > range) continue;
            if (g->flag[ni] & 0x80) nd = range;  /* 原版强制钳到上限 */
            if (nd < g->dist[ni]) {
                g->dist[ni] = (uint8_t)nd;
                queue[qt++] = (uint16_t)ni;
            }
        }
    }
}

int fdps_battle_path(const fdps_battle_grid_t *g, int sx, int sy, int tx, int ty,
                     uint16_t *path, int maxlen) {
    if (!g->valid || sx < 0 || sx >= g->w || sy < 0 || sy >= g->h ||
        tx < 0 || tx >= g->w || ty < 0 || ty >= g->h) return -1;
    int w = g->w, h = g->h;
    int goal = ty * w + tx;
    if (g->dist[goal] == 0xFF) return -1;
    uint16_t rev[BATTLE_MAX_W * BATTLE_MAX_H];
    int n = 0;
    int cur = goal;
    while (cur != sy * w + sx) {
        if (n >= (int)(sizeof rev / sizeof rev[0])) return -1;
        rev[n++] = (uint16_t)cur;
        int cx = cur % w, cy = cur / w;
        uint8_t d = g->dist[cur];
        static const int DX[4] = {0, 1, 0, -1};
        static const int DY[4] = {-1, 0, 1, 0};
        int found = -1;
        for (int k = 0; k < 4; ++k) {
            int nx = cx + DX[k], ny = cy + DY[k];
            if (nx < 0 || nx >= w || ny < 0 || ny >= h) continue;
            int ni = ny * w + nx;
            /* 反向沿 dist 递减且地形消耗一致的方向回退 */
            int expect = g->dist[cur] - g->cost[cur];
            if (g->dist[ni] == expect && (g->dist[ni] + g->cost[cur] == d)) {
                found = ni; break;
            }
        }
        if (found < 0) {
            /* 回退：找任意 dist 更小且相邻（flag 0x80 特例）的格 */
            for (int k = 0; k < 4; ++k) {
                int nx = cx + DX[k], ny = cy + DY[k];
                if (nx < 0 || nx >= w || ny < 0 || ny >= h) continue;
                int ni = ny * w + nx;
                if (g->dist[ni] < d) { found = ni; break; }
            }
        }
        if (found < 0) return -1;
        cur = found;
    }
    if (n > maxlen) return -1;
    for (int i = 0; i < n; ++i) path[i] = rev[n - 1 - i];
    return n;
}

void fdps_battle_cell_to_px(const fdps_battle_grid_t *g, int x, int y, int *px, int *py) {
    if (!g->valid) { *px = *py = 0; return; }
    /* 16px/格，居中于 320x200 的战场视口（上半 136 行） */
    int gw = g->w * 16, gh = g->h * 16;
    int ox = (320 - gw) / 2, oy = 8 + (128 - gh) / 2;
    if (ox < 0) ox = 0;
    if (oy < 8) oy = 8;
    *px = ox + x * 16;
    *py = oy + y * 16;
}
