#include "fdps_game.h"
#include "fdps_battle.h"
#include "fdps_res.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

static const char *g_data_dir = "/home/ted/Projects/fdps-re/FDPS";
static const char *g_pending_sfx = NULL;
static void deobfuscate(uint8_t *buf, size_t len);
static void load_save(fdps_save_t *sv);

static void request_sfx(const char *name) { g_pending_sfx = name; }

const char *fdps_game_take_sfx(void) {
    const char *s = g_pending_sfx;
    g_pending_sfx = NULL;
    return s;
}

/* 事件条件表 funcs_12A33（表@0x6028C，16 项）对应的队伍检查。
 * sub_109B0(id) = ManData[id].flags5 & 1（该单位是否在队）。 */
static int in_party(fdps_game_t *g, int id) {
    if (id < 0 || id >= g->save.unit_count) return 0;
    return (g->save.units[id].flags5 & 1) != 0;
}

/* 返回该条件是否满足（1=满足走分支，0=不满足） */
static int event_condition(fdps_game_t *g, int idx) {
    switch (idx) {
        case 0:  return in_party(g, 2);                    /* 3A120: 费塔加 */
        case 1:  return 1;                                 /* 3A1C0: 无条件 */
        case 2:  return in_party(g, 0) || in_party(g, 4);   /* 3A220 */
        case 3: case 4: case 5: case 13: case 15:
                 return in_party(g, 3);                    /* 3A2D0/340/3B0: 裘娜 */
        case 6:  return 1;                                 /* 3A420 */
        case 7:  /* 3A480: 15/16/17/18 四个角色齐 */
                 return in_party(g,15) && in_party(g,16) && in_party(g,17) && in_party(g,18);
        case 8:  return in_party(g, 6) || in_party(g, 7);   /* 3A5B0 */
        case 9:  /* 3A630: 8 个指定角色全在队 */
                 return in_party(g,0)&&in_party(g,1)&&in_party(g,2)&&in_party(g,3)&&
                        in_party(g,4)&&in_party(g,5)&&in_party(g,6)&&in_party(g,7);
        case 10: return in_party(g, 8);                    /* 3A710 */
        case 11: case 12: case 14: return 1;               /* 3A780/7E0/840 */
        default: return 0;
    }
}

void fdps_game_reload_save(fdps_game_t *g) { load_save(&g->save); }

int fdps_game_save(fdps_game_t *g) {
    fdps_save_t *sv = &g->save;
    if (!sv->has_save) return -1;

    /* 同步运行时单位 → ManData 记录（offset 4771, stride 80） */
    for (int i = 0; i < sv->unit_count && i < 32; ++i) {
        uint8_t *r = sv->plain + 4771 + 80 * i;
        fdps_unit_t *u = &sv->units[i];
        r[0] = (uint8_t)(u->pair & 0xFF);
        r[1] = (uint8_t)((u->pair >> 8) & 0xFF);
        r[6] = u->faction;
        r[7] = u->face;
        r[8] = u->speaker;
        r[0x21] = u->level;
        r[0x40] = (uint8_t)(u->hp & 0xFF);
        r[0x41] = (uint8_t)((u->hp >> 8) & 0xFF);
        r[0x42] = (uint8_t)(u->hp_max & 0xFF);
        r[0x43] = (uint8_t)((u->hp_max >> 8) & 0xFF);
        r[0x44] = (uint8_t)(u->mp & 0xFF);
        r[0x45] = (uint8_t)((u->mp >> 8) & 0xFF);
        r[0x46] = (uint8_t)(u->mp_max & 0xFF);
        r[0x47] = (uint8_t)((u->mp_max >> 8) & 0xFF);
    }
    /* 金钱 → 0x30CD (u32 LE) */
    uint8_t *m = sv->plain + 0x30CD;
    uint32_t money = (uint32_t)sv->money;
    m[0]=(uint8_t)money; m[1]=(uint8_t)(money>>8);
    m[2]=(uint8_t)(money>>16); m[3]=(uint8_t)(money>>24);
    /* 道具/剧情进度：场景号 → 12485，队伍数 → 12492 */
    sv->plain[12485] = (uint8_t)sv->scenario;
    sv->plain[12492] = (uint8_t)sv->party_count;

    /* 重算校验和：sum(plain[0:size-4]) → 末 4 字节 LE */
    uint32_t sum = 0;
    for (size_t i = 0; i + 4 < FDPS_SAVE_SIZE; ++i) sum += sv->plain[i];
    size_t tail = FDPS_SAVE_SIZE - 4;
    sv->plain[tail+0] = (uint8_t)sum;
    sv->plain[tail+1] = (uint8_t)(sum>>8);
    sv->plain[tail+2] = (uint8_t)(sum>>16);
    sv->plain[tail+3] = (uint8_t)(sum>>24);

    /* 重新混淆（异或流，同一函数）到 raw，写临时文件后替换 */
    memcpy(sv->raw, sv->plain, FDPS_SAVE_SIZE);
    deobfuscate(sv->raw, FDPS_SAVE_SIZE);

    char path[1024], tmp[1024];
    snprintf(path, sizeof path, "%s/FDE.SAV", g_data_dir);
    snprintf(tmp, sizeof tmp, "%s.tmp", path);
    FILE *f = fopen(tmp, "wb");
    if (!f) return -1;
    size_t w = fwrite(sv->raw, 1, FDPS_SAVE_SIZE, f);
    fclose(f);
    if (w != FDPS_SAVE_SIZE) { remove(tmp); return -1; }
    if (rename(tmp, path) != 0) { remove(tmp); return -1; }
    sv->valid = 1;
    printf("FDPS: saved FDE.SAV (money=%d units=%d checksum=0x%08X)\n",
           sv->money, sv->unit_count, sum);
    return 0;
}

int fdps_game_bgm_track(const fdps_game_t *g) {
    switch (g->scene) {
        case SCENE_LOGO:    return 2;   /* 开场动画曲 */
        case SCENE_TITLE:   return 3;   /* 标题菜单曲 */
        case SCENE_CHAPTER: return 4;   /* 章节标题 */
        case SCENE_INTRO:   return 5;   /* 剧情 */
        case SCENE_FIELD: case SCENE_STATUS: case SCENE_ITEM:
                            return 6;   /* 地图探索 */
        case SCENE_BATTLE:  return 7;   /* 战斗 */
        default: return 0;
    }
}

static uint8_t *g_fon = NULL;
static size_t g_fon_size = 0;
static uint8_t *g_fdetxt00 = NULL;
static size_t g_fdetxt00_size = 0;
static uint8_t *g_logo = NULL;
static size_t g_logo_size = 0;
static uint8_t *g_chapter = NULL;
static size_t g_chapter_size = 0;
static uint8_t *g_face = NULL;
static size_t g_face_size = 0;
static uint8_t *g_stboard = NULL;
static size_t g_stboard_size = 0;
static uint8_t *g_stsel = NULL;
static size_t g_stsel_size = 0;
static uint32_t g_stboard_pal[256];
static uint32_t g_dynasty_pal[256];
static uint32_t g_fde_pal[256];
static uint32_t g_fight_pal[256];
static uint8_t *g_map_mpl = NULL; static size_t g_map_mpl_size = 0;
static uint8_t *g_map_cel = NULL; static size_t g_map_cel_size = 0;
static uint8_t *g_map_cod = NULL; static size_t g_map_cod_size = 0;
static uint8_t *g_battle_attr = NULL; static size_t g_battle_attr_size = 0;
static fdps_battle_grid_t g_battle_grid;
const struct fdps_battle_grid_t *fdps_game_battle_grid(void) { return &g_battle_grid; }
static uint8_t *g_battle_bg = NULL; static size_t g_battle_bg_size = 0;
static uint8_t *g_status_bg = NULL; static size_t g_status_bg_size = 0;
static uint8_t *g_item_bg = NULL; static size_t g_item_bg_size = 0;

static void load_asset(const char *name, uint8_t **dst, size_t *sz) {
    if (fdps_vfs_load(g_data_dir, name, dst, sz) == 0)
        printf("FDPS: loaded %s (%zu bytes)\n", name, *sz);
    else
        fprintf(stderr, "FDPS: failed to load %s\n", name);
}

static void load_save(fdps_save_t *sv);

static void deobfuscate(uint8_t *buf, size_t len) {
    uint16_t state = 0x00A5;
    for (size_t i = 0; i < len; ++i) {
        state = (uint16_t)(state + 0x9014);
        state = (uint16_t)((state << 3) | (state >> 13));
        buf[i] ^= (uint8_t)(state & 0xFF);
    }
}

static int checksum_ok(const uint8_t *p, size_t len) {
    uint32_t sum = 0;
    for (size_t i = 0; i + 4 < len; ++i) sum += p[i];
    uint32_t tail = (uint32_t)p[len-4] | ((uint32_t)p[len-3] << 8) |
                    ((uint32_t)p[len-2] << 16) | ((uint32_t)p[len-1] << 24);
    return sum == tail;
}

static void load_save(fdps_save_t *sv) {
    char path[1024];
    snprintf(path, sizeof path, "%s/FDE.SAV", g_data_dir);
    FILE *f = fopen(path, "rb");
    if (!f) { sv->has_save = 0; return; }
    size_t n = fread(sv->raw, 1, FDPS_SAVE_SIZE, f);
    fclose(f);
    sv->has_save = (n == FDPS_SAVE_SIZE);
    if (!sv->has_save) return;
    memcpy(sv->plain, sv->raw, FDPS_SAVE_SIZE);
    deobfuscate(sv->plain, FDPS_SAVE_SIZE);
    sv->valid = checksum_ok(sv->plain, FDPS_SAVE_SIZE);
    sv->scenario = sv->plain[12485];
    sv->man_count = sv->plain[12484];
    sv->party_count = sv->plain[12492];
    const uint8_t *m = sv->plain + 0x30CD;
    uint32_t money = (uint32_t)m[0] | ((uint32_t)m[1] << 8) |
                     ((uint32_t)m[2] << 16) | ((uint32_t)m[3] << 24);
    sv->money = (int)money;

    /* ManData: offset 4771, stride 80, count = byte[12484] */
    int un = sv->man_count;
    if (un > 32) un = 32;
    sv->unit_count = 0;
    for (int i = 0; i < un; ++i) {
        const uint8_t *r = sv->plain + 4771 + 80 * i;
        fdps_unit_t *u = &sv->units[sv->unit_count++];
        u->flags5 = r[5];
        u->faction = r[6];
        u->face = r[7];
        u->speaker = r[8];
        u->level = r[0x21];
        u->pair = (uint16_t)(r[0] | (r[1] << 8));
        u->hp    = (uint16_t)(r[0x40] | (r[0x41] << 8));
        u->hp_max= (uint16_t)(r[0x42] | (r[0x43] << 8));
        u->mp    = (uint16_t)(r[0x44] | (r[0x45] << 8));
        u->mp_max= (uint16_t)(r[0x46] | (r[0x47] << 8));
    }
    printf("FDPS: save loaded valid=%d scenario=%d man=%d party=%d money=%d units=%d\n",
           sv->valid, sv->scenario, sv->man_count, sv->party_count, sv->money, sv->unit_count);
}

void fdps_game_init(fdps_game_t *g, const char *data_dir) {
    if (data_dir) g_data_dir = data_dir;
    memset(g, 0, sizeof *g);
    g->scene = SCENE_LOGO;
    g->speaker = -1;

    load_asset("FDETXT.FON", &g_fon, &g_fon_size);
    load_asset("FDETXT00.TXT", &g_fdetxt00, &g_fdetxt00_size);
    load_asset("LOGO.SAF", &g_logo, &g_logo_size);
    load_asset("CHAPTER.SAF", &g_chapter, &g_chapter_size);
    load_asset("FACE.CEL", &g_face, &g_face_size);
    load_asset("STBOARD.CEL", &g_stboard, &g_stboard_size);
    load_asset("STSEL.CEL", &g_stsel, &g_stsel_size);
    load_asset("M000.MPL", &g_map_mpl, &g_map_mpl_size);
    load_asset("M000.CEL", &g_map_cel, &g_map_cel_size);
    load_asset("MAP00.COD", &g_map_cod, &g_map_cod_size);
    load_asset("ATTR000.DAT", &g_battle_attr, &g_battle_attr_size);
    if (fdps_battle_grid_init(&g_battle_grid, g_map_mpl, g_map_mpl_size,
                              g_battle_attr, g_battle_attr_size) == 0)
        printf("FDPS: battle grid %dx%d loaded\n", g_battle_grid.w, g_battle_grid.h);
    else
        printf("FDPS: battle grid init FAILED\n");
    load_asset("BACK00.SAF", &g_battle_bg, &g_battle_bg_size);
    load_asset("STATUS.CEL", &g_status_bg, &g_status_bg_size);
    load_asset("ITEM.CEL", &g_item_bg, &g_item_bg_size);

    uint8_t *pal = NULL; size_t pal_sz = 0;
    load_asset("DYNASTY.PAL", &pal, &pal_sz);
    if (pal_sz >= 768) fdps_palette_parse(pal, g_dynasty_pal);
    memcpy(g->pal, g_dynasty_pal, sizeof g->pal);
    free(pal);
    /* 标题画面用 STBOARD.PAL */
    pal = NULL; pal_sz = 0;
    load_asset("STBOARD.PAL", &pal, &pal_sz);
    if (pal_sz >= 768) fdps_palette_parse(pal, g_stboard_pal); else memcpy(g_stboard_pal, g_dynasty_pal, sizeof g_stboard_pal);
    free(pal);
    pal = NULL; pal_sz = 0;
    load_asset("FDE.PAL", &pal, &pal_sz);
    if (pal_sz >= 768) fdps_palette_parse(pal, g_fde_pal); else memcpy(g_fde_pal, g_dynasty_pal, sizeof g_fde_pal);
    free(pal);
    pal = NULL; pal_sz = 0;
    load_asset("FIGHT.PAL", &pal, &pal_sz);
    if (pal_sz >= 768) fdps_palette_parse(pal, g_fight_pal); else memcpy(g_fight_pal, g_fde_pal, sizeof g_fight_pal);
    free(pal);

    load_save(&g->save);
    /* 启动播放原版 LOGO 动画（白底 + 彩色电脑探头） */
    g->scene = SCENE_LOGO;
    g->logo_frame = 0;
    g->items = 3;
    g->event_unit = -1;
    g->chest_x = 15; g->chest_y = 7;   /* 地图上的宝箱位置 */
    g->chest_opened = 0;
    g->gold = 0;
}

static void draw_text_line(fdps_game_t *g, const char *txt, int x, int y, int color) {
    /* 仅支持 ASCII 提示文本，用内置简化字形；中文用 FON 绘制 */
    for (const char *p = txt; *p; ++p) {
        int ch = (unsigned char)*p;
        if (ch == ' ') continue;
        /* FDETXT.FON: glyph 0..9 = '0'..'9', 10..35 = 'A'..'Z' */
        int gx = -1;
        if (ch >= '0' && ch <= '9') gx = ch - '0';
        else if (ch >= 'A' && ch <= 'Z') gx = 10 + (ch - 'A');
        else if (ch >= 'a' && ch <= 'z') gx = 10 + (ch - 'a');
        else if (ch == '/') gx = 36;   /* 兜底：非 ASCII 用空格跳过 */
        if (gx >= 0 && gx <= 35)
            fdps_glyph_draw(g_fon, g_fon_size, gx, g->fb, 320, 200, x, y, (uint8_t)color);
        x += 16;
    }
}

static void render_logo(fdps_game_t *g) {
    memset(g->fb, 0, sizeof g->fb);
    if (g_logo && fdps_saf_sequence(g_logo, g_logo_size, g->logo_frame,
                                    g->fb, 320, 200) != 0) {
        /* 绘制简化提示：LOGO */
        draw_text_line(g, "LOGO", 112, 92, 15);
    }
}

static void render_title(fdps_game_t *g) {
    /* 真实标题背景 STBOARD.CEL (320x200) */
    memset(g->fb, 0, sizeof g->fb);
    if (g_stboard) {
        uint8_t *pix = NULL; int w = 0, h = 0;
        if (fdps_cel_frame(g_stboard, g_stboard_size, 0, &pix, &w, &h) == 0) {
            for (int y = 0; y < h && y < 200; ++y)
                for (int x = 0; x < w && x < 320; ++x)
                    g->fb[y*320+x] = pix[y*w+x];
            free(pix);
        }
    }
    /* 4 个选项：STSEL.CEL 每帧 85x8，按 3*i+state 选帧 */
    if (g_stsel) {
        for (int i = 0; i < 4; ++i) {
            int frame = 3 * i + (i == g->title_cursor ? 2 : 0);
            uint8_t *pix = NULL; int w = 0, h = 0;
            if (fdps_cel_frame(g_stsel, g_stsel_size, frame, &pix, &w, &h) == 0) {
                int dx = (320 - w) / 2, dy = 140 + i * 12;
                for (int y = 0; y < h && dy+y < 200; ++y)
                    for (int x = 0; x < w && dx+x < 320; ++x)
                        if (pix[y*w+x]) g->fb[(dy+y)*320 + dx+x] = pix[y*w+x];
                free(pix);
            }
        }
    }
}

static void render_intro(fdps_game_t *g) {
    memset(g->fb, 0, sizeof g->fb);
    for (int y = 0; y < 200; ++y)
        memset(g->fb + y * 320, (uint8_t)(1 + (y / 20) % 6), 320);

    /* 解析当前正文行（含说话人） */
    char txtname[32];
    snprintf(txtname, sizeof txtname, "FDETXT%02d.TXT", g->save.scenario + 1);
    uint8_t *txt = NULL; size_t txt_sz = 0;
    uint16_t glyphs[64]; int sp = -1, n = 0;
    if (fdps_vfs_load(g_data_dir, txtname, &txt, &txt_sz) == 0) {
        n = fdps_txt_line(txt, txt_sz, g->intro_entry, g->intro_line, glyphs, 64, &sp);
        free(txt);
    }
    if (sp >= 0) g->speaker = sp;

    /* 头像：speaker 即 FACE.CEL 帧 */
    if (g->speaker >= 0 && g_face) {
        uint8_t *pix = NULL; int w = 0, h = 0;
        if (fdps_cel_frame(g_face, g_face_size, g->speaker, &pix, &w, &h) == 0) {
            for (int y = 0; y < h && y < 120; ++y)
                for (int x = 0; x < w && x < 150; ++x) {
                    uint8_t v = pix[y*w+x];
                    if (v) g->fb[(y+8)*320 + x + 8] = v;
                }
            free(pix);
        }
    }

    /* 对白框 */
    for (int y = 132; y < 192; ++y)
        memset(g->fb + y*320 + 8, 1, 304);
    for (int x = 8; x < 312; ++x) {
        g->fb[132*320+x] = 15;
        g->fb[191*320+x] = 15;
    }

    /* 姓名：speaker+1 是 FDETXT00 中的固定姓名 entry */
    if (g->speaker >= 0 && g_fdetxt00) {
        uint16_t name[16]; int nsp = -1;
        int nn = fdps_txt_line(g_fdetxt00, g_fdetxt00_size, g->speaker + 1, 0, name, 16, &nsp);
        for (int i = 0; i < nn; ++i)
            fdps_glyph_draw(g_fon, g_fon_size, name[i], g->fb, 320, 200,
                            16 + i * 16, 136, 14);
    }

    /* 正文 */
    for (int i = 0; i < n; ++i)
        fdps_glyph_draw(g_fon, g_fon_size, glyphs[i], g->fb, 320, 200,
                        16 + i * 16, 160, 15);
}

static void render_field(fdps_game_t *g) {
    memset(g->fb, 0, sizeof g->fb);
    if (g_map_mpl && g_map_cel)
        fdps_map_render(g_map_mpl, g_map_mpl_size, g_map_cel, g_map_cel_size,
                        g->cam_x, g->cam_y, g->fb, 320, 200);

    /* 地图单位：MAP00.COD 从 +11 起每 6 字节一个 [x,type,y,?,face_lo,face_hi] */
    if (g_map_cod && g_face && g_map_cod_size >= 11) {
        int n = (int)((g_map_cod_size - 11) / 6);
        for (int i = 0; i < n; ++i) {
            const uint8_t *e = g_map_cod + 11 + 6 * i;
            int ux = e[0] - g->cam_x, uy = e[2] - g->cam_y;
            int face = e[4] | (e[5] << 8);
            if (ux < 0 || uy < 0 || ux >= 13 || uy >= 8) continue;
            uint8_t *pic = NULL; int w = 0, h = 0;
            if (fdps_cel_frame(g_face, g_face_size, face, &pic, &w, &h) == 0) {
                int dx = ux * 24, dy = uy * 24;
                for (int y = 0; y < 22 && dy+y < 200; ++y)
                    for (int x = 0; x < 22 && dx+x < 320; ++x) {
                        uint8_t v = pic[(y*h/22)*w + (x*w/22)];
                        if (v) g->fb[(dy+y)*320 + dx+x] = v;
                    }
                free(pic);
            }
        }
    }

    /* 宝箱：未打开时画金色方块 */
    if (!g->chest_opened) {
        int cx = (g->chest_x - g->cam_x) * 24, cy = (g->chest_y - g->cam_y) * 24;
        for (int y = 4; y < 20; ++y)
            for (int x = 4; x < 20; ++x)
                if (cx+x >= 0 && cy+y >= 0 && cx+x < 320 && cy+y < 200)
                    g->fb[(cy+y)*320 + cx+x] = (y<8||y>15||x<6||x>17) ? 14 : 12;
    }
    /* 玩家单位：24x24 方格位置，用兰迪斯头像的缩略作标记 */
    int px = (g->player_x - g->cam_x) * 24;
    int py = (g->player_y - g->cam_y) * 24;
    if (g_face) {
        uint8_t *pic = NULL; int w = 0, h = 0;
        if (fdps_cel_frame(g_face, g_face_size, 0, &pic, &w, &h) == 0) {
            for (int y = 0; y < 22 && py+y < 200; ++y)
                for (int x = 0; x < 22 && px+x < 320; ++x) {
                    uint8_t v = pic[(y*h/22)*w + (x*w/22)];
                    if (v) g->fb[(py+y)*320 + px+x] = v;
                }
            free(pic);
        }
    }
    /* 顶部状态条 */
    for (int x = 0; x < 320; ++x) g->fb[x] = 1;
    char buf[48];
    snprintf(buf, sizeof buf, "POS %d,%d ITEMS %d GOLD %d",
             g->player_x, g->player_y, g->items, g->gold);
    draw_text_line(g, buf, 4, 2, 15);
}

static void render_status(fdps_game_t *g) {
    memset(g->fb, 0, sizeof g->fb);
    /* 真实 STATUS.CEL 背景 */
    if (g_status_bg) {
        uint8_t *pix = NULL; int w = 0, h = 0;
        if (fdps_cel_frame(g_status_bg, g_status_bg_size, 0, &pix, &w, &h) == 0) {
            for (int y = 0; y < h && y < 200; ++y)
                for (int x = 0; x < w && x < 320; ++x)
                    g->fb[y*320+x] = pix[y*w+x];
            free(pix);
        }
    }
    draw_text_line(g, "PARTY", 16, 12, 15);

    /* 我方单位：faction 1/2，最多 4 个 */
    int shown = 0;
    for (int i = 0; i < g->save.unit_count && shown < 4; ++i) {
        fdps_unit_t *u = &g->save.units[i];
        if (u->faction != 1 && u->faction != 2) continue;
        int y = 32 + shown * 38;
        /* 头像 */
        if (g_face) {
            uint8_t *pix = NULL; int w=0,h=0;
            if (fdps_cel_frame(g_face, g_face_size, u->face, &pix, &w, &h) == 0) {
                for (int yy = 0; yy < 32 && y+yy < 200; ++yy)
                    for (int xx = 0; xx < 32; ++xx) {
                        uint8_t v = pix[(yy*h/32)*w + (xx*w/32)];
                        if (v) g->fb[(y+yy)*320 + 16+xx] = v;
                    }
                free(pix);
            }
        }
        char buf[48];
        snprintf(buf, sizeof buf, "LV %d HP %d/%d MP %d/%d",
                 u->level, u->hp, u->hp_max, u->mp, u->mp_max);
        draw_text_line(g, buf, 56, y, 15);
        shown++;
    }
    char buf[48];
    snprintf(buf, sizeof buf, "ITEMS %d GOLD %d", g->items, g->gold);
    draw_text_line(g, buf, 16, 176, 15);
}

static void render_item(fdps_game_t *g) {
    memset(g->fb, 0, sizeof g->fb);
    if (g_item_bg) {
        uint8_t *pix = NULL; int w = 0, h = 0;
        if (fdps_cel_frame(g_item_bg, g_item_bg_size, 0, &pix, &w, &h) == 0) {
            for (int y = 0; y < h && y < 200; ++y)
                for (int x = 0; x < w && x < 320; ++x)
                    g->fb[y*320+x] = pix[y*w+x];
            free(pix);
        }
    }
    /* 道具列表：药草 x N */
    char buf[48];
    snprintf(buf, sizeof buf, "HERB x%d", g->items);
    draw_text_line(g, buf, 180, 48, 15);
    snprintf(buf, sizeof buf, "GOLD %d", g->gold);
    draw_text_line(g, buf, 180, 64, 15);
}

static void render_battle(fdps_game_t *g) {
    memset(g->fb, 0, sizeof g->fb);
    /* 真实战斗背景 BACK00.SAF (14x5 tile = 336x120)，取前 320x120 */
    if (g_battle_bg)
        fdps_saf_sequence(g_battle_bg, g_battle_bg_size, 0, g->fb, 320, 200);

    /* 可达格高亮：玩家回合选中我方单位后，用原版 Dijkstra 结果着色 */
    if (g_battle_grid.valid && g->turn == 0 && g->active_unit < g->save.unit_count) {
        fdps_unit_t *au = &g->save.units[g->active_unit];
        int ax = au->pair & 0xFF, ay = (au->pair >> 8) & 0xFF;
        fdps_battle_grid_occupy(&g_battle_grid,
                                (const uint8_t *)g->save.units, g->save.unit_count);
        /* 起点自身不阻挡 */
        if (ax >= 0 && ax < g_battle_grid.w && ay >= 0 && ay < g_battle_grid.h)
            g_battle_grid.blocked[ay * g_battle_grid.w + ax] = 0;
        fdps_battle_reachable(&g_battle_grid, ax, ay, 5); /* 移动力 5 */
        for (int cy = 0; cy < g_battle_grid.h; ++cy)
            for (int cx = 0; cx < g_battle_grid.w; ++cx) {
                uint8_t d = g_battle_grid.dist[cy * g_battle_grid.w + cx];
                if (d == 0xFF) continue;
                int px = cx * 16 - g->cam_x * 16 + 4;
                int py = cy * 16 - g->cam_y * 16 + 2;
                if (px < 0 || px + 14 > 320 || py < 0 || py + 14 > 130) continue;
                for (int yy = 0; yy < 14; ++yy)
                    for (int xx = 0; xx < 14; ++xx) {
                        uint8_t *p = &g->fb[(py+yy)*320 + px+xx];
                        if ((xx==0||yy==0||xx==13||yy==13)) *p = 3; /* 可达框 */
                        else if ((*p) == 0) *p = 2;                  /* 淡蓝填充 */
                    }
            }
    }

    /* 移动路径高亮：选中的目标路径（黄色点） */
    if (g_battle_grid.valid) {
        for (int s = 0; s < g->move_path_len; ++s) {
            int cell = g->move_path[s];
            int cx = cell % g_battle_grid.w, cy = cell / g_battle_grid.w;
            int px = cx * 16 - g->cam_x * 16 + 8;
            int py = cy * 16 - g->cam_y * 16 + 8;
            if (px < 0 || px >= 320 || py < 0 || py >= 200) continue;
            for (int yy = 0; yy < 2; ++yy)
                for (int xx = 0; xx < 2; ++xx)
                    if (px+xx < 320 && py+yy < 200) g->fb[(py+yy)*320 + px+xx] = 47;
        }
    }

    /* 战场单位：按 16px 网格定位，带摄像机偏移 */
    for (int i = 0; i < g->save.unit_count; ++i) {
        fdps_unit_t *u = &g->save.units[i];
        int ux = u->pair & 0xFF, uy = (u->pair >> 8) & 0xFF;
        int dx = ux * 16 - g->cam_x * 16 + 2;
        int dy = uy * 16 - g->cam_y * 16 + 1;
        if (dx < -16 || dx >= 320 || dy < -16 || dy >= 130) continue;
        uint8_t border = (u->faction == 2) ? 14 : (u->faction == 1 ? 12 : 8);
        for (int e = 0; e < 14; ++e) {
            if (dy >= 0 && dy < 130 && dx+e >= 0 && dx+e < 320) g->fb[dy*320+dx+e] = border;
            if (dy+14 >= 0 && dy+14 < 130 && dx+e >= 0 && dx+e < 320) g->fb[(dy+14)*320+dx+e] = border;
        }
        if (g_face) {
            uint8_t *pix = NULL; int w=0,h=0;
            if (fdps_cel_frame(g_face, g_face_size, u->face, &pix, &w, &h) == 0) {
                for (int yy = 0; yy < 14 && dy+yy >= 0 && dy+yy < 130; ++yy)
                    for (int xx = 0; xx < 14 && dx+xx >= 0 && dx+xx < 320; ++xx) {
                        uint8_t v = pix[(yy*h/14)*w + (xx*w/14)];
                        if (v) g->fb[(dy+yy)*320 + dx+xx] = v;
                    }
                free(pix);
            }
        }
    }

    /* 指令菜单面板（下半屏）：FIGHT.PAL 里 0=黑，16=白 */
    for (int y = 130; y < 200; ++y)
        for (int x = 8; x < 312; ++x)
            g->fb[y*320+x] = 0;
    for (int x = 8; x < 312; ++x) { g->fb[130*320+x] = 16; g->fb[199*320+x] = 16; }
    /* 指令菜单：右侧 5 个框（MOVE/ATTACK/MAGIC/ITEM/EVADE），选中项橙高亮 */
    for (int i = 0; i < 5; ++i) {
        int y = 133 + i * 13;
        uint8_t col = (i == g->title_cursor && g->battle_mode == 0) ? 47 : 16;
        for (int x = 200; x < 300; ++x) { g->fb[y*320+x] = col; g->fb[(y+10)*320+x] = col; }
        for (int yy = y; yy <= y+10; ++yy) { g->fb[yy*320+200] = col; g->fb[yy*320+299] = col; }
    }
    /* 菜单文字标签（ASCII 字形） */
    static const char *labels[5] = {"MOVE","ATK","MAGIC","ITEM","EVADE"};
    for (int i = 0; i < 5; ++i) draw_text_line(g, labels[i], 205, 134 + i*13,
                                               (i == g->title_cursor && g->battle_mode==0) ? 47 : 16);
    /* 移动目标选择模式：在网格光标处画闪烁方框 */
    if (g->battle_mode == 1 && g_battle_grid.valid) {
        int px = g->move_cursor_x * 16 - g->cam_x*16 + 1;
        int py = g->move_cursor_y * 16 - g->cam_y*16 + 1;
        for (int e = 0; e < 14; ++e) {
            if (py>=0 && py<130 && px+e>=0 && px+e<320) g->fb[py*320+px+e] = 47;
            if (py+14>=0 && py+14<130 && px+e>=0 && px+e<320) g->fb[(py+14)*320+px+e] = 47;
            if (px>=0 && px<320 && py+e>=0 && py+e<130) g->fb[(py+e)*320+px] = 47;
            if (px+14>=0 && px+14<320 && py+e>=0 && py+e<130) g->fb[(py+e)*320+px+14] = 47;
        }
    }
    /* 左侧当前单位信息框 */
    for (int y = 138; y < 186; ++y)
        for (int x = 16; x < 190; ++x)
            if (y==138||y==185||x==16||x==189) g->fb[y*320+x] = 16;
    /* 显示我方/敌方 HP 与伤害闪烁 */
    if (g->target_unit < g->save.unit_count) {
        fdps_unit_t *def = &g->save.units[g->target_unit];
        fdps_unit_t *atk = &g->save.units[g->active_unit < g->save.unit_count ? g->active_unit : 0];
        char buf[48];
        snprintf(buf, sizeof buf, "ENEMY HP %d/%d", def->hp, def->hp_max);
        draw_text_line(g, buf, 24, 146, 16);
        snprintf(buf, sizeof buf, "MP %d ITEM %d TURN%d", atk->mp, g->items, g->battle_turn_count);
        draw_text_line(g, buf, 24, 160, 16);
        if (g->turn == 1) draw_text_line(g, "ENEMY TURN", 24, 174, 47);
    }
    if (g->attack_flash > 0) {
        /* 闪烁：目标单位框闪白 */
        fdps_unit_t *def = &g->save.units[g->target_unit < g->save.unit_count ? g->target_unit : 0];
        int ux = def->pair & 0xFF, uy = (def->pair >> 8) & 0xFF;
        int dx = ux * 16 - g->cam_x*16 + 2, dy = uy * 16 - g->cam_y*16 + 1;
        for (int y = dy; y < dy+14 && y < 200; ++y)
            for (int x = dx; x < dx+18 && x < 320; ++x)
                if ((x+y+g->attack_flash) % 3 == 0) g->fb[y*320+x] = 16;
    }
}

static void render_chapter(fdps_game_t *g) {
    memset(g->fb, 0, sizeof g->fb);
    if (g_chapter && fdps_saf_sequence(g_chapter, g_chapter_size, g->logo_frame,
                                       g->fb, 320, 200) != 0) {
        draw_text_line(g, "CHAPTER", 112, 96, 15);
    }
}

static void render_scene(fdps_game_t *g) {
    /* 按场景切换调色板（与原版 sub_22F10 一致） */
    switch (g->scene) {
        case SCENE_LOGO: case SCENE_CHAPTER:
            memcpy(g->pal, g_dynasty_pal, sizeof g->pal); break;
        case SCENE_TITLE:
            memcpy(g->pal, g_stboard_pal, sizeof g->pal); break;
        case SCENE_BATTLE:
            memcpy(g->pal, g_fight_pal, sizeof g->pal); break;
        default:
            memcpy(g->pal, g_fde_pal, sizeof g->pal); break;
    }
    switch (g->scene) {
        case SCENE_LOGO:    render_logo(g); break;
        case SCENE_TITLE:   render_title(g); break;
        case SCENE_CHAPTER: render_chapter(g); break;
        case SCENE_INTRO:   render_intro(g); break;
        case SCENE_FIELD:   render_field(g); break;
        case SCENE_STATUS:  render_status(g); break;
        case SCENE_ITEM:    render_item(g); break;
        case SCENE_BATTLE:  render_battle(g); break;
        case SCENE_GAMEOVER:
            memset(g->fb, 0, sizeof g->fb);
            draw_text_line(g, "GAME OVER", 96, 96, 12);
            break;
    }
}

void fdps_game_key(fdps_game_t *g, int key_code) {
    if (g->scene == SCENE_LOGO) {
        g->scene = SCENE_TITLE;
        return;
    }
    if (g->scene == SCENE_TITLE) {
        if (key_code == FDPS_KEY_UP || key_code == FDPS_KEY_LEFT) { g->title_cursor = (g->title_cursor + 3) % 4; request_sfx("BEEP.WAV"); }
        if (key_code == FDPS_KEY_DOWN || key_code == FDPS_KEY_RIGHT) { g->title_cursor = (g->title_cursor + 1) % 4; request_sfx("BEEP.WAV"); }
        if (key_code == FDPS_KEY_ENTER || key_code == FDPS_KEY_SPACE) {
            request_sfx("SURE.WAV");
            switch (g->title_cursor) {
                case 0: /* 新游戏：章节标题 -> 开场对白 */
                    g->save.scenario = 0;
                    g->logo_frame = 0;
                    g->scene_timer = 0;
                    g->scene = SCENE_CHAPTER;
                    break;
                case 1: /* LOAD：读取存档后进入对应章节的剧情 */
                    load_save(&g->save);
                    g->intro_entry = 9;
                    g->intro_line = 0;
                    g->speaker = -1;
                    g->scene = SCENE_INTRO;
                    break;
                case 2: /* Continue：恢复战场记录 */
                    g->scene = SCENE_BATTLE;
                    break;
                case 3: break;
            }
        }
        return;
    }
    if (g->scene == SCENE_INTRO) {
        if (key_code == FDPS_KEY_ENTER || key_code == FDPS_KEY_SPACE) {
            g->intro_line++;
            if (g->intro_line >= 3) {
                g->intro_line = 0;
                g->intro_entry++;
            }
            /* 开场对白播完（约 entry 15）后进入地图 */
            if (g->intro_entry >= 15) {
                g->player_x = 14; g->player_y = 14;
                g->cam_x = 0; g->cam_y = 0;
                g->scene = SCENE_FIELD;
            }
        }
        return;
    }
    if (g->scene == SCENE_STATUS || g->scene == SCENE_ITEM) {
        if (key_code == FDPS_KEY_STATUS || key_code == FDPS_KEY_ITEM ||
            key_code == FDPS_KEY_ESC || key_code == FDPS_KEY_ENTER)
            g->scene = SCENE_FIELD;
        return;
    }
    if (g->scene == SCENE_FIELD) {
        if (key_code == FDPS_KEY_STATUS) { g->scene = SCENE_STATUS; request_sfx("EQUIP.WAV"); return; }
        if (key_code == FDPS_KEY_ITEM) { g->scene = SCENE_ITEM; request_sfx("EQUIP.WAV"); return; }
        if (key_code == FDPS_KEY_SAVE) {
            /* 同步玩家坐标到当前单位，然后保存 */
            if (g->save.unit_count > 0) {
                g->save.units[0].pair = (uint16_t)(g->player_x | (g->player_y << 8));
            }
            if (fdps_game_save(g) == 0) request_sfx("SURE.WAV");
            else request_sfx("MISS.WAV");
            return;
        }
        int nx = g->player_x, ny = g->player_y;
        if (key_code == FDPS_KEY_UP) ny--;
        if (key_code == FDPS_KEY_DOWN) ny++;
        if (key_code == FDPS_KEY_LEFT) nx--;
        if (key_code == FDPS_KEY_RIGHT) nx++;
        /* 地形碰撞：MPL 的 tile 12/10/11/123（道路/城堡）可通行 */
        if (g_map_mpl && (nx != g->player_x || ny != g->player_y)) {
            int mw = g_map_mpl[7] | (g_map_mpl[8] << 8);
            int mh = g_map_mpl[9] | (g_map_mpl[10] << 8);
            if (nx >= 0 && ny >= 0 && nx < mw && ny < mh) {
                int ti = g_map_mpl[11 + 2*(ny*mw+nx)] | (g_map_mpl[12 + 2*(ny*mw+nx)] << 8);
                if (ti == 12 || ti == 10 || ti == 11 || ti == 123) {
                    g->player_x = nx; g->player_y = ny;
                }
            }
        }
        if (g->player_x < 0) g->player_x = 0;
        if (g->player_y < 0) g->player_y = 0;
        if (key_code == FDPS_KEY_ENTER || key_code == FDPS_KEY_SPACE) {
            /* 宝箱：相邻且未打开 → 获得道具+金钱 */
            if (!g->chest_opened &&
                abs(g->player_x - g->chest_x) + abs(g->player_y - g->chest_y) <= 1) {
                g->chest_opened = 1;
                g->items += 2;
                g->gold += 500;
                g->attack_flash = 10;  /* 复用闪烁表示获得 */
                request_sfx("EQUIP.WAV");
                return;
            }
            /* 找相邻（曼哈顿距离<=1）的 COD 单位 */
            if (g_map_cod && g_map_cod_size >= 11) {
                int n = (int)((g_map_cod_size - 11) / 6);
                for (int i = 0; i < n; ++i) {
                    const uint8_t *e = g_map_cod + 11 + 6 * i;
                    int dx = e[0] - g->player_x, dy = e[2] - g->player_y;
                    if (abs(dx) + abs(dy) > 1) continue;
                    g->event_unit = i;
                    g->event_face = e[4] | (e[5] << 8);

                    /* 读存档单位 +49 的 3 字节事件（sub_26150/sub_1D960） */
                    int ev_type = -1, ev_val = 0, ev_unit = -1;
                    for (int u = 0; u < g->save.unit_count; ++u) {
                        const uint8_t *r = g->save.plain + 4771 + 80 * u;
                        if (r[7] != g->event_face) continue;
                        ev_unit = u;
                        uint8_t t = r[49];
                        if (t != 255 && t <= 5) {
                            ev_type = t;
                            ev_val = r[50] | (r[51] << 8);
                        }
                        break;
                    }
                    if (ev_type >= 0) {
                        g->event_type = ev_type; g->event_val = ev_val;
                        g->event_active = 1; g->event_line = 0;
                        switch (ev_type) {
                            case 0: /* 对话：val 是 TXT entry */
                                g->scene = SCENE_INTRO;
                                g->intro_entry = ev_val;
                                g->speaker = g->event_face;
                                break;
                            case 1: /* 金钱 */
                                g->gold += ev_val;
                                g->attack_flash = 10;
                                break;
                            case 2: /* 条件分支：funcs_12A33[val] 检查队伍角色 */
                                if (event_condition(g, ev_val & 0xFF)) {
                                    g->scene = SCENE_INTRO;   /* 条件满足→显示分支对话 */
                                    g->intro_entry = ev_val + 200;
                                    g->speaker = g->event_face;
                                }
                                break;
                            case 3: /* 显示 TXT（地图事件文本） */
                                g->scene = SCENE_INTRO;
                                g->intro_entry = ev_val;
                                g->speaker = -1;
                                break;
                            case 4: case 5: /* 触发战斗/状态 */
                                g->scene = SCENE_BATTLE;
                                g->turn = 0; g->active_unit = 0; g->target_unit = ev_unit >= 0 ? ev_unit : 0;
                                g->title_cursor = 0;
                                break;
                        }
                    } else if (g->event_face <= 14) {
                        g->scene = SCENE_INTRO;
                        g->intro_entry = 9; g->intro_line = 0;
                        g->speaker = g->event_face;
                    } else {
                        g->scene = SCENE_BATTLE;
                        g->turn = 0; g->active_unit = 0; g->target_unit = 0;
                        g->title_cursor = 0;
                        for (int u = 1; u < g->save.unit_count; ++u)
                            if (g->save.units[u].face == g->event_face) { g->target_unit = u; break; }
                    }
                    break;
                }
            }
        }
        /* 摄像机跟随（保持玩家在屏幕中央） */
        if (g->player_x > 6) g->cam_x = g->player_x - 6;
        if (g->player_y > 4) g->cam_y = g->player_y - 4;
        return;
    }
    if (g->scene == SCENE_BATTLE) {
        fdps_unit_t *atk = &g->save.units[g->active_unit < g->save.unit_count ? g->active_unit : 0];

        /* 移动目标选择模式：方向键在以当前单位为中心的网格上移动光标 */
        if (g->battle_mode == 1 && g->turn == 0) {
            if (key_code == FDPS_KEY_UP)    { if (g->move_cursor_y > 0) g->move_cursor_y--; return; }
            if (key_code == FDPS_KEY_DOWN)  { if (g->move_cursor_y < g_battle_grid.h-1) g->move_cursor_y++; return; }
            if (key_code == FDPS_KEY_LEFT)  { if (g->move_cursor_x > 0) g->move_cursor_x--; return; }
            if (key_code == FDPS_KEY_RIGHT) { if (g->move_cursor_x < g_battle_grid.w-1) g->move_cursor_x++; return; }
            if (key_code == FDPS_KEY_ESC) { g->battle_mode = 0; g->move_path_len = 0; return; }
            if (key_code == FDPS_KEY_ENTER || key_code == FDPS_KEY_SPACE) {
                /* 用 Dijkstra 的可达结果确认目标，回溯路径，开始沿路径移动 */
                int cc = g->move_cursor_y * g_battle_grid.w + g->move_cursor_x;
                if (cc >= 0 && cc < g_battle_grid.w * g_battle_grid.h &&
                    g_battle_grid.dist[cc] != 0xFF) {
                    int ax = atk->pair & 0xFF, ay = (atk->pair >> 8) & 0xFF;
                    g->move_path_len = fdps_battle_path(&g_battle_grid, ax, ay,
                                        g->move_cursor_x, g->move_cursor_y,
                                        g->move_path, 256);
                    if (g->move_path_len > 0) {
                        g->battle_mode = 2;      /* 沿路径动画 */
                        g->move_anim_step = 0;
                        g->move_anim_timer = 0;
                        request_sfx("EQUIP.WAV");
                    }
                } else request_sfx("MISS.WAV");
                return;
            }
            return;
        }

        if (key_code == FDPS_KEY_UP || key_code == FDPS_KEY_LEFT)
            g->title_cursor = (g->title_cursor + 4) % 5;
        if (key_code == FDPS_KEY_DOWN || key_code == FDPS_KEY_RIGHT)
            g->title_cursor = (g->title_cursor + 1) % 5;
        if (key_code == FDPS_KEY_ENTER || key_code == FDPS_KEY_SPACE) {
            if (g->turn == 0) {
                fdps_unit_t *def = &g->save.units[g->target_unit < g->save.unit_count ? g->target_unit : 0];
                int acted = 1;
                switch (g->title_cursor) {
                    case 0: { /* MOVE：进入网格目标选择 */
                        int ax = atk->pair & 0xFF, ay = (atk->pair >> 8) & 0xFF;
                        g->move_cursor_x = ax; g->move_cursor_y = ay;
                        g->battle_mode = 1;
                        g->move_path_len = 0;
                        acted = 0;
                        break;
                    }
                    case 1: { /* ATTACK */
                        request_sfx("CHESS.WAV");
                        int dmg = atk->level * 8 + (abs(g->attack_flash * 7) % 10) + 5;
                        if (def->hp > dmg) def->hp -= dmg; else def->hp = 0;
                        g->attack_flash = 20;
                        break;
                    }
                    case 2: /* MAGIC：消耗 MP，伤害更高 */
                        if (atk->mp >= 5) {
                            int dmg = atk->level * 12 + 10;
                            atk->mp -= 5;
                            if (def->hp > dmg) def->hp -= dmg; else def->hp = 0;
                            g->attack_flash = 30;
                        } else acted = 0;
                        break;
                    case 3: /* ITEM：药草回复 HP */
                        if (g->items > 0 && atk->hp < atk->hp_max) {
                            atk->hp += 30; if (atk->hp > atk->hp_max) atk->hp = atk->hp_max;
                            g->items--;
                        } else acted = 0;
                        break;
                    case 4: /* EVADE：本回合闪避反击 */
                        g->attack_flash = 0;
                        break;
                    default: acted = 0; break;
                }
                if (acted) {
                    if (def->hp == 0 && g->title_cursor >= 1 && g->title_cursor <= 2) {
                        g->scene = SCENE_FIELD;  /* 胜利回地图 */
                        g->event_unit = -1;
                        request_sfx("OPWIN.WAV");
                    } else if (g->title_cursor != 4) {
                        g->turn = 1;      /* 敌方回合 */
                        g->ai_timer = 30; /* 延迟约 0.5 秒 */
                        g->battle_turn_count++;
                    }
                }
            }
        }
        if (key_code == FDPS_KEY_ESC) g->scene = SCENE_FIELD;  /* 返回地图 */
    }
}

/* ---- 无依赖 PNG 写出（zlib stored block，每行前缀 0 过滤字节） ---- */
static void put_be32(uint8_t *p, uint32_t v) {
    p[0]=(uint8_t)(v>>24); p[1]=(uint8_t)(v>>16); p[2]=(uint8_t)(v>>8); p[3]=(uint8_t)v;
}
static uint32_t crc32_bytes(const uint8_t *p, size_t n) {
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < n; ++i) {
        c ^= p[i];
        for (int k = 0; k < 8; ++k) c = (c >> 1) ^ (0xEDB88320u & (uint32_t)-(int)(c & 1));
    }
    return c ^ 0xFFFFFFFFu;
}
static void png_chunk(FILE *f, const char *tag, const uint8_t *data, size_t n) {
    uint8_t len[4]; put_be32(len, (uint32_t)n);
    fwrite(len, 1, 4, f);
    fwrite(tag, 1, 4, f);
    fwrite(data, 1, n, f);
    size_t tn = n + 4;
    uint8_t *tmp = malloc(tn);
    memcpy(tmp, tag, 4); memcpy(tmp + 4, data, n);
    uint8_t crc[4]; put_be32(crc, crc32_bytes(tmp, tn));
    fwrite(crc, 1, 4, f);
    free(tmp);
}
int fdps_game_screenshot(const fdps_game_t *g, const char *path) {
    FILE *f = fopen(path, "wb");
    if (!f) return -1;
    static const uint8_t sig[] = {137,80,78,71,13,10,26,10};
    fwrite(sig, 1, 8, f);
    uint8_t ihdr[13]; memset(ihdr, 0, sizeof ihdr);
    /* 320x200 大端 */
    ihdr[0]=(uint8_t)(320>>24); ihdr[1]=(uint8_t)(320>>16);
    ihdr[2]=(uint8_t)(320>>8); ihdr[3]=(uint8_t)320;
    ihdr[4]=(uint8_t)(200>>24); ihdr[5]=(uint8_t)(200>>16);
    ihdr[6]=(uint8_t)(200>>8); ihdr[7]=(uint8_t)200;
    ihdr[8]=8; ihdr[9]=2;  /* 8-bit RGB, no interlace */
    png_chunk(f, "IHDR", ihdr, sizeof ihdr);

    size_t raw_n = 200 * (1 + 320 * 3);
    uint8_t *raw = malloc(raw_n);
    if (!raw) { fclose(f); return -1; }
    for (int y = 0; y < 200; ++y) {
        uint8_t *row = raw + y * (1 + 320 * 3);
        row[0] = 0;  /* filter None */
        for (int x = 0; x < 320; ++x) {
            uint32_t c = g->pal[g->fb[y*320+x]];
            row[1+3*x+0] = (uint8_t)((c >> 16) & 0xFF);
            row[1+3*x+1] = (uint8_t)((c >> 8) & 0xFF);
            row[1+3*x+2] = (uint8_t)(c & 0xFF);
        }
    }
    uLongf zlen = compressBound((uLong)raw_n);
    uint8_t *z = malloc(zlen);
    if (!z || compress(z, &zlen, raw, (uLong)raw_n) != Z_OK) {
        free(z); free(raw); fclose(f); return -1;
    }
    png_chunk(f, "IDAT", z, (size_t)zlen);
    free(z); free(raw);
    png_chunk(f, "IEND", (const uint8_t*)"", 0);
    fclose(f);
    return 0;
}

/* 敌方 AI：选最近我方，近则攻击，远则移动一格 */
static void battle_enemy_ai(fdps_game_t *g) {
    int ei = g->target_unit;
    fdps_unit_t *enemy = &g->save.units[ei];
    int best = -1, best_d = 999;
    for (int i = 0; i < g->save.unit_count; ++i) {
        fdps_unit_t *u = &g->save.units[i];
        if (u->faction != 1 && u->faction != 2) continue;
        int ex = enemy->pair & 0xFF, ey = (enemy->pair >> 8) & 0xFF;
        int ux = u->pair & 0xFF, uy = (u->pair >> 8) & 0xFF;
        int d = abs(ex-ux) + abs(ey-uy);
        if (d < best_d) { best_d = d; best = i; }
    }
    if (best < 0) return;
    fdps_unit_t *target = &g->save.units[best];
    if (best_d <= 3) {
        int dmg = enemy->level * 5 + 3;
        if (target->hp > dmg) target->hp -= dmg; else target->hp = 0;
        g->attack_flash = 15;
        request_sfx("MISS.WAV");
        if (target->hp == 0) { g->scene = SCENE_GAMEOVER; request_sfx("REST.WAV"); }
    } else if (g_battle_grid.valid) {
        /* 原版寻路：Dijkstra 算移动范围，选一个能靠近目标且可达的格，沿真实路径移动 */
        int ex = enemy->pair & 0xFF, ey = (enemy->pair >> 8) & 0xFF;
        int tx = target->pair & 0xFF, ty = (target->pair >> 8) & 0xFF;
        fdps_battle_grid_occupy(&g_battle_grid,
                                (const uint8_t *)g->save.units, g->save.unit_count);
        if (ex >= 0 && ex < g_battle_grid.w && ey >= 0 && ey < g_battle_grid.h)
            g_battle_grid.blocked[ey * g_battle_grid.w + ex] = 0;
        fdps_battle_reachable(&g_battle_grid, ex, ey, 5);
        /* 在可达格里选曼哈顿距离目标最近的格（不进入被占格） */
        int bx = ex, by = ey, bd = abs(ex-tx) + abs(ey-ty);
        for (int cy = 0; cy < g_battle_grid.h; ++cy)
            for (int cx = 0; cx < g_battle_grid.w; ++cx) {
                int ci = cy * g_battle_grid.w + cx;
                if (g_battle_grid.dist[ci] == 0xFF || g_battle_grid.blocked[ci]) continue;
                int d = abs(cx-tx) + abs(cy-ty);
                if (d < bd) { bd = d; bx = cx; by = cy; }
            }
        uint16_t path[256];
        int plen = fdps_battle_path(&g_battle_grid, ex, ey, bx, by, path, 256);
        if (plen > 0) {
            uint16_t last = path[plen-1];     /* 沿路径走到最终格（不穿墙） */
            enemy->pair = (uint16_t)((last % g_battle_grid.w) |
                                     ((last / g_battle_grid.w) << 8));
            g->move_path_len = plen;
            memcpy(g->move_path, path, plen * sizeof(uint16_t));
            g->move_anim_step = plen;  /* AI 直接落点，动画steps已消费 */
        }
    }
    g->turn = 0;  /* 回到玩家回合 */
}

void fdps_game_tick(fdps_game_t *g, double dt) {
    if (g->attack_flash > 0) g->attack_flash--;
    /* 沿寻路结果逐格移动当前单位（动画约 0.1s/格） */
    if (g->scene == SCENE_BATTLE && g->battle_mode == 2 && g->move_path_len > 0) {
        g->move_anim_timer += dt;
        if (g->move_anim_timer >= 0.1) {
            g->move_anim_timer = 0;
            uint16_t cell = g->move_path[g->move_anim_step];
            int nx = cell % g_battle_grid.w, ny = cell / g_battle_grid.w;
            fdps_unit_t *u = &g->save.units[g->active_unit < g->save.unit_count ? g->active_unit : 0];
            u->pair = (uint16_t)(nx | (ny << 8));
            if (nx > 9) g->cam_x = nx - 9;
            if (ny > 5) g->cam_y = ny - 5;
            g->move_anim_step++;
            if (g->move_anim_step >= g->move_path_len) {
                g->battle_mode = 0;   /* 移动完成，回合继续（可再攻击） */
                g->move_path_len = 0;
            }
        }
    }
    if (g->scene == SCENE_BATTLE && g->turn == 1 && g->ai_timer > 0) {
        g->ai_timer--;
        if (g->ai_timer == 0) battle_enemy_ai(g);
    }
    if (g->scene == SCENE_LOGO) {
        g->scene_timer += dt;
        if (g->scene_timer >= 0.02) {  /* 186帧约 3.7 秒 */
            g->scene_timer = 0;
            g->logo_frame++;
            if (g->logo_frame >= 186) g->scene = SCENE_TITLE;
        }
    } else if (g->scene == SCENE_CHAPTER) {
        g->scene_timer += dt;
        if (g->scene_timer >= 0.1) {
            g->scene_timer = 0;
            g->logo_frame++;
            /* CHAPTER.SAF 共 30 帧序列 */
            if (g->logo_frame >= 30) {
                g->intro_entry = 9;
                g->intro_line = 0;
                g->speaker = -1;
                g->scene = SCENE_INTRO;
            }
        }
    }
    render_scene(g);
}

