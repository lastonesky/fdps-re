/* fdps_headless.c - 无窗口驱动游戏状态机，截图各场景用于自动化验证。
 * 编译: make -C host headless
 */
#include "fdps_game.h"
#include "fdps_battle.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void shot(fdps_game_t *g, const char *name) {
    char path[256];
    snprintf(path, sizeof path, "shots/%s.png", name);
    if (fdps_game_screenshot(g, path) == 0)
        printf("shot: %s (scene=%d)\n", path, (int)g->scene);
}

int main(void) {
    fdps_game_t g;
    fdps_game_init(&g, NULL);
    memset(g.fb, 0, sizeof g.fb);
    { int frames[4]={5,50,120,160};
      for (int fi=0; fi<4; ++fi) {
        g.logo_frame = frames[fi]; fdps_game_tick(&g, 0.016);
        char nm[32]; snprintf(nm,sizeof nm,"01_logo_%d",frames[fi]); shot(&g,nm);
      } }
    g.logo_frame = 0;

    /* 跳过 LOGO */
    fdps_game_key(&g, FDPS_KEY_ENTER);
    fdps_game_tick(&g, 0.016); shot(&g, "02_title");

    /* 新游戏 -> 章节标题 */
    fdps_game_key(&g, FDPS_KEY_ENTER);
    for (int i = 0; i < 10; ++i) fdps_game_tick(&g, 0.12);
    shot(&g, "03_chapter");

    /* 章节动画播完 -> 开场剧情 */
    for (int i = 0; i < 25; ++i) fdps_game_tick(&g, 0.12);
    shot(&g, "04_intro0");
    printf("scene after chapter=%d intro_entry=%d speaker=%d logo_frame=%d timer=%.3f\n",
           (int)g.scene, g.intro_entry, g.speaker, g.logo_frame, g.scene_timer);

    /* 推进几行对白 */
    for (int k = 0; k < 4; ++k) {
        fdps_game_key(&g, FDPS_KEY_ENTER);
        fdps_game_tick(&g, 0.016);
        char nm[32]; snprintf(nm, sizeof nm, "05_intro_%d", k + 1);
        shot(&g, nm);
    }

    /* 存档写回测试：改金钱→保存→重新载入验证→恢复原存档 */
    {
        const char *sav="/home/ted/Projects/fdps-re/FDPS/FDE.SAV";
        const char *bak="/tmp/FDE.SAV.savebak";
        FILE *src=fopen(sav,"rb"); FILE *dst=fopen(bak,"wb");
        if(src&&dst){uint8_t tmp[22987];size_t n=fread(tmp,1,sizeof tmp,src);fwrite(tmp,1,n,dst);fclose(src);fclose(dst);}
        g.save.money = 12345;
        fdps_game_save(&g);
        int oldmoney=g.save.money; g.save.money=0;
        fdps_game_reload_save(&g);
        printf("save roundtrip: money=%d (expect %d) valid=%d\n",g.save.money,oldmoney,g.save.valid);
        if(src=fopen(bak,"rb")){dst=fopen(sav,"wb");uint8_t tmp[22987];size_t n=fread(tmp,1,sizeof tmp,src);fwrite(tmp,1,n,dst);fclose(src);fclose(dst);}
    }

    /* 状态菜单测试（从标题直接进地图设置） */
    g.scene = SCENE_FIELD;
    fdps_game_key(&g, FDPS_KEY_STATUS);
    fdps_game_tick(&g, 0.016); shot(&g, "05_status");
    printf("status scene=%d\n", (int)g.scene);
    fdps_game_key(&g, FDPS_KEY_ENTER);  /* 返回地图 */

    /* 强制推进对白到地图场景 */
    for (int k = 0; k < 50 && g.scene == SCENE_INTRO; ++k) {
        fdps_game_key(&g, FDPS_KEY_ENTER);
        fdps_game_tick(&g, 0.016);
    }
    fdps_game_tick(&g, 0.016); shot(&g, "06_field");
    printf("field scene=%d pos=%d,%d cam=%d,%d\n",
           (int)g.scene, g.player_x, g.player_y, g.cam_x, g.cam_y);
    /* 移动玩家 */
    for (int k = 0; k < 8; ++k) fdps_game_key(&g, FDPS_KEY_RIGHT);
    fdps_game_tick(&g, 0.016); shot(&g, "06_field_move");

    /* 走到 (15,6) 按 Enter 开宝箱 (15,7) */
    g.player_x = 15; g.player_y = 6;
    fdps_game_key(&g, FDPS_KEY_ENTER);
    fdps_game_tick(&g, 0.016); shot(&g, "06_chest_open");
    printf("chest: opened=%d items=%d gold=%d\n", g.chest_opened, g.items, g.gold);
    /* 再按 Enter 触发 (14,4) 附近的敌人 -> 战斗 */
    fdps_game_key(&g, FDPS_KEY_ENTER);
    fdps_game_tick(&g, 0.016); shot(&g, "06_event_battle");
    printf("event: unit=%d face=%d scene=%d target=%d hp=%d\n",
           g.event_unit, g.event_face, (int)g.scene, g.target_unit,
           g.save.units[g.target_unit].hp);
    /* 强制进入战斗测试 AI（事件 VM 现会先触发对话） */
    g.scene = SCENE_BATTLE; g.turn = 0; g.active_unit = 0;
    g.target_unit = 1; g.title_cursor = 1; g.battle_turn_count = 0;  /* cursor 1 = ATTACK (0=MOVE) */
    int hp0_player = g.save.units[0].hp, hp0_enemy = g.save.units[1].hp;
    int pos0 = g.save.units[1].pair;
    printf("battle pos: player=(%d,%d) enemy=(%d,%d)\n",
       g.save.units[0].pair&0xFF, (g.save.units[0].pair>>8)&0xFF,
       g.save.units[1].pair&0xFF, (g.save.units[1].pair>>8)&0xFF);
    {   /* AI 寻路诊断 */
        fdps_battle_grid_t dg = *(fdps_battle_grid_t *)fdps_game_battle_grid();
        int ex=g.save.units[1].pair&0xFF, ey=(g.save.units[1].pair>>8)&0xFF;
        fdps_battle_grid_occupy(&dg,(const uint8_t*)g.save.units,g.save.unit_count);
        fdps_battle_reachable(&dg,ex,ey,5);
        int cnt=0, min_d=999, bx=ex, by=ey;
        int px=g.save.units[0].pair&0xFF, py=(g.save.units[0].pair>>8)&0xFF;
        for(int cy=0;cy<dg.h;++cy)for(int cx=0;cx<dg.w;++cx){
            if(dg.dist[cy*dg.w+cx]==0xFF||dg.blocked[cy*dg.w+cx])continue;
            cnt++;
            int d=abs(cx-px)+abs(cy-py);
            if(d<min_d){min_d=d;bx=cx;by=cy;}
        }
        printf("AI pathfind: enemy=(%d,%d) reachable=%d nearest=(%d,%d) dist_to_player=%d (was %d)\n",
               ex,ey,cnt,bx,by,min_d,abs(ex-px)+abs(ey-py));
    }
    fdps_game_key(&g, FDPS_KEY_ENTER);  /* 玩家攻击 */
    printf("player attack: enemy hp %d->%d turn=%d\n", hp0_enemy, g.save.units[1].hp, g.turn);
    /* 强制敌方回合，等待 AI 沿路径移动（验证真实寻路而非穿墙） */
    g.turn = 1; g.ai_timer = 2;
    for (int k = 0; k < 12; ++k) fdps_game_tick(&g, 0.016);
    printf("enemy AI: player hp %d->%d turn=%d turns=%d enemy_pos 0x%04X->0x%04X\n",
           hp0_player, g.save.units[0].hp, g.turn, g.battle_turn_count, pos0, g.save.units[1].pair);
    shot(&g, "06_battle_ai");

    /* 返回标题后测 Continue (cursor=2) */
    g.scene = SCENE_TITLE;
    g.title_cursor = 2;
    fdps_game_key(&g, FDPS_KEY_ENTER);
    fdps_game_tick(&g, 0.016); shot(&g, "07_continue");
    printf("after Continue: scene=%d units=%d\n", (int)g.scene, g.save.unit_count);

    /* 再返回标题测 LOAD (cursor=1) */
    g.scene = SCENE_TITLE;
    g.title_cursor = 1;
    fdps_game_key(&g, FDPS_KEY_ENTER);
    fdps_game_tick(&g, 0.016); shot(&g, "07_load");
    printf("after LOAD: scene=%d scenario=%d valid=%d\n",
           (int)g.scene, g.save.scenario, g.save.valid);

    /* 战斗寻路单元测试：可达范围 + 路径连续性 + 障碍阻挡 */
    {
        fdps_battle_grid_t grid = *(fdps_battle_grid_t *)fdps_game_battle_grid();
        if (grid.valid) {
            int sx = 15, sy = 12;  /* 网格中部 */
            if (sx >= grid.w) sx = grid.w/2;
            if (sy >= grid.h) sy = grid.h/2;
            fdps_battle_reachable(&grid, sx, sy, 5);
            int reach = 0, far = 0, dmin = 255, dmax = 0;
            for (int i = 0; i < grid.w * grid.h; ++i) {
                uint8_t d = grid.dist[i];
                if (d != 0xFF) { reach++; if (d<dmin)dmin=d; if (d>dmax)dmax=d; }
                else far++;
            }
            printf("pathfind: grid=%dx%d start=(%d,%d) reachable=%d blocked=%d dist=%d..%d\n",
                   grid.w, grid.h, sx, sy, reach, far, dmin, dmax);
            /* 找一个最远可达格，回溯路径并验证每步相邻、不穿占用格 */
            int ti = -1, td = -1;
            for (int i = 0; i < grid.w * grid.h; ++i)
                if (grid.dist[i] != 0xFF && grid.dist[i] > td) { td = grid.dist[i]; ti = i; }
            if (ti >= 0) {
                uint16_t path[256];
                int n = fdps_battle_path(&grid, sx, sy, ti%grid.w, ti/grid.w, path, 256);
                int ok = (n == td);
                int px = sx, py = sy;
                for (int s = 0; s < n; ++s) {
                    int cx = path[s]%grid.w, cy = path[s]/grid.w;
                    if (abs(cx-px)+abs(cy-py) != 1) ok = 0;
                    if (grid.blocked[cy*grid.w+cx]) ok = 0;
                    px = cx; py = cy;
                }
                printf("pathfind: longest path len=%d (expect cost=%d) contiguous=%s\n",
                       n, td, ok ? "YES" : "NO");
            }
            /* 障碍测试：把起点右侧格标记占用后，该格应不可达 */
            if (sx+1 < grid.w) {
                fdps_battle_reachable(&grid, sx, sy, 5);
                int before = grid.dist[sy*grid.w+sx+1];
                grid.blocked[sy*grid.w+sx+1] = 1;
                fdps_battle_reachable(&grid, sx, sy, 5);
                printf("pathfind: obstacle右格 dist %d -> %d (expect 255)\n", before, grid.dist[sy*grid.w+sx+1]);
                grid.blocked[sy*grid.w+sx+1] = 0;
            }
            /* 绕障测试：起点右侧+前方设墙，验证路径仍可达更远格且不穿墙 */
            memset(grid.blocked, 0, sizeof grid.blocked);
            for (int k = 1; k <= 3; ++k)
                if (sy+k < grid.h) grid.blocked[(sy+k)*grid.w+sx] = 1;  /* 正下方墙 */
            fdps_battle_reachable(&grid, sx, sy, 8);
            int beyond = (sy+4 < grid.h) ? grid.dist[(sy+4)*grid.w+sx] : 0xFF;
            printf("pathfind: 墙后格 dist=%d (可绕行应<255或地形阻挡255)\n", beyond);
        }
    }
    return 0;
}
