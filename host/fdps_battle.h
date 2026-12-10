#ifndef FDPS_BATTLE_H
#define FDPS_BATTLE_H

#include <stddef.h>
#include <stdint.h>

/* 战场网格：原版 sub_227B0 从 mNN0.mpl 读 w/h/tile，从 attrNN0.dat 读地形消耗。
 * sub_10DE0 是多源 Dijkstra 求移动范围；本模块精确移植其语义。 */
#define BATTLE_MAX_W 64
#define BATTLE_MAX_H 64

typedef struct fdps_battle_grid_t {
    int w, h;
    uint16_t tile[BATTLE_MAX_W * BATTLE_MAX_H]; /* 地形 tile 索引 */
    uint8_t cost[BATTLE_MAX_W * BATTLE_MAX_H];  /* 地形移动消耗（attr[tile*4+2]） */
    uint8_t flag[BATTLE_MAX_W * BATTLE_MAX_H];  /* 地形标志（attr[tile*4+3]） */
    uint8_t blocked[BATTLE_MAX_W * BATTLE_MAX_H]; /* 单位占用（临时，每回合重建） */
    uint8_t dist[BATTLE_MAX_W * BATTLE_MAX_H];  /* Dijkstra 结果：0xFF=不可达 */
    int valid;
} fdps_battle_grid_t;

/* 从 MPL + ATTR 二进制初始化网格 */
int fdps_battle_grid_init(fdps_battle_grid_t *g, const uint8_t *mpl, size_t mpl_size,
                          const uint8_t *attr, size_t attr_size);
/* 标记单位占用格子（战斗开始时/每次移动后调用） */
void fdps_battle_grid_occupy(fdps_battle_grid_t *g, const uint8_t *units, int count);
/* 多源 Dijkstra：算从 (sx,sy) 出发、移动力 <= range 的可达格，写 g->dist */
void fdps_battle_reachable(fdps_battle_grid_t *g, int sx, int sy, int range);
/* 沿 dist 从目标回溯到起点的路径（含终点，不含起点）。返回步数，-1=不可达。
 * 输出 path 为 (y*w+x) 编码，最多 maxlen 步。 */
int fdps_battle_path(const fdps_battle_grid_t *g, int sx, int sy, int tx, int ty,
                     uint16_t *path, int maxlen);
/* 网格坐标 → 屏幕像素（16px/格，居中于 320x200 上半屏） */
void fdps_battle_cell_to_px(const fdps_battle_grid_t *g, int x, int y, int *px, int *py);

#endif
