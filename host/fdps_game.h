#ifndef FDPS_GAME_H
#define FDPS_GAME_H

#include <stdint.h>
#include <stddef.h>

#define FDPS_SAVE_SIZE 22987
#define FDPS_FB_W 320
#define FDPS_FB_H 200

/* 内部按键码（由 host 从 sokol 映射） */
enum {
    FDPS_KEY_UP = 1, FDPS_KEY_DOWN = 2, FDPS_KEY_LEFT = 6, FDPS_KEY_RIGHT = 7,
    FDPS_KEY_ENTER = 3, FDPS_KEY_SPACE = 4, FDPS_KEY_ESC = 5,
    FDPS_KEY_STATUS = 8, FDPS_KEY_ITEM = 9, FDPS_KEY_SAVE = 10,
};

typedef enum {
    SCENE_LOGO = 0,
    SCENE_TITLE,
    SCENE_CHAPTER,     /* 章节标题动画 CHAPTER.SAF */
    SCENE_INTRO,       /* 开场对白 */
    SCENE_FIELD,       /* 地图探索 */
    SCENE_STATUS,      /* 状态菜单 */
    SCENE_ITEM,        /* 道具菜单 */
    SCENE_BATTLE,
    SCENE_GAMEOVER,
} fdps_scene_t;

/* 存档中的单位记录（80 字节） */
typedef struct {
    uint8_t face;       /* +7 */
    uint8_t speaker;    /* +8 */
    uint8_t faction;    /* +6 */
    uint8_t flags5;     /* +5: bit0 = 在队中 (sub_109B0) */
    uint8_t level;      /* +0x21 */
    uint16_t pair;      /* +0：低字节 x，高字节 y */
    uint16_t hp, hp_max, mp, mp_max;
} fdps_unit_t;

typedef struct {
    uint8_t raw[FDPS_SAVE_SIZE];
    uint8_t plain[FDPS_SAVE_SIZE];
    int valid;              /* 校验和 OK */
    int has_save;           /* FDE.SAV 存在且有存档 */
    int scenario;           /* 当前章节 */
    int man_count;
    int party_count;
    int money;
    fdps_unit_t units[32];
    int unit_count;
} fdps_save_t;

typedef struct {
    fdps_scene_t scene;
    double scene_timer;
    int title_cursor;       /* 0 新游戏 1 继续 2 系统 3 退出 */
    int logo_frame;
    int intro_entry;        /* 当前对白 TXT entry */
    int intro_line;
    int face;               /* 当前头像帧 */
    int speaker;            /* 当前说话人 id, -1 = 旁白 */
    int player_x, player_y; /* 地图上的格子坐标 */
    int cam_x, cam_y;       /* 摄像机左上角格子 */
    int event_unit;         /* 当前触发的 COD 单位索引, -1=无 */
    int event_face;         /* 触发单位的 face/speaker */
    /* 战斗态 */
    int turn;               /* 当前行动方：0=我方 1=敌方 */
    int active_unit;        /* 当前行动的存档单位索引 */
    int target_unit;        /* 当前目标单位索引 */
    int battle_msg[8];      /* 战斗消息字形索引（简化） */
    int battle_msg_len;
    int attack_flash;       /* 攻击闪烁计时 */
    int ai_timer;           /* 敌方 AI 行动延迟 */
    /* 战斗寻路态 */
    int move_cursor_x, move_cursor_y;  /* 移动目标光标（网格坐标） */
    uint16_t move_path[256];    /* 当前移动路径 (y*w+x) */
    int move_path_len;
    int move_anim_step;        /* 路径动画当前步 */
    double move_anim_timer;
    int battle_mode;        /* 0=指令菜单 1=选移动目标 2=沿路径移动中 */
    int battle_turn_count;  /* 回合数 */
    int items;              /* 简单道具（药草）数量 */
    int chest_x, chest_y;   /* 宝箱位置 */
    int chest_opened;       /* 宝箱已开 */
    int gold;               /* 金钱 */
    /* 事件 VM */
    int event_type;         /* 当前事件类型 0..5 */
    int event_val;          /* 事件参数 u16 */
    int event_line;         /* 事件对话行 */
    int event_active;       /* 事件进行中 */
    uint8_t fb[FDPS_FB_W * FDPS_FB_H];   /* 索引帧缓冲 */
    uint32_t pal[256];                    /* RGBA 调色板 */
    fdps_save_t save;
} fdps_game_t;

void fdps_game_init(fdps_game_t *g, const char *data_dir);
void fdps_game_key(fdps_game_t *g, int key_code);
void fdps_game_tick(fdps_game_t *g, double dt);

/* 把当前帧缓冲以 PNG 写入 path（用于无头验证/截图）。返回 0 成功。 */
int fdps_game_screenshot(const fdps_game_t *g, const char *path);

/* 音效请求：game 层设置，host 层消费并播放，返回音效名或 NULL */
const char *fdps_game_take_sfx(void);

/* 当前场景应播放的 CD 音轨号（0=无音乐）。可能与上次不同，host 负责切换。 */
int fdps_game_bgm_track(const fdps_game_t *g);

/* 保存当前游戏状态到 FDE.SAV（同步单位 HP/MP、金钱、重算校验和并重混淆）。
 * 返回 0 成功，-1 失败。 */
int fdps_game_save(fdps_game_t *g);
/* 从磁盘重新载入存档（用于 LOAD 与测试往返验证） */
void fdps_game_reload_save(fdps_game_t *g);
/* 战场网格（供测试与渲染层读取，勿修改内部结构） */
struct fdps_battle_grid_t;
const struct fdps_battle_grid_t *fdps_game_battle_grid(void);

#endif
