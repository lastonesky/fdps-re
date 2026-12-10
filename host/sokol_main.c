/* sokol_main.c - FDPS host：接入游戏状态机。 */
#include "sokol_app.h"
#include "sokol_gfx.h"
#include "sokol_time.h"
#include "sokol_glue.h"
#include "sokol_log.h"
#include "sokol_audio.h"
#include "fdps_res.h"
#include "fdps_game.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FB_W 320
#define FB_H 200

static fdps_game_t game;
static sg_image fb_img;
static sg_view fb_view;
static sg_sampler smp;
static sg_buffer vbuf;
static sg_pipeline pip;
static uint64_t last_time;

static const char *VS =
    "#version 450\n"
    "layout(location=0) in vec2 pos;\n"
    "layout(location=0) out vec2 uv;\n"
    "void main(){ uv = pos*0.5+0.5; gl_Position=vec4(pos,0.0,1.0); }\n";

static const char *FS =
    "#version 450\n"
    "layout(location=0) in vec2 uv;\n"
    "uniform sampler2D tex_smp;\n"
    "layout(location=0) out vec4 frag_color;\n"
    "void main(){ frag_color = texture(tex_smp, vec2(uv.x,1.0-uv.y)); }\n";

static void init(void) {
    stm_setup();
    last_time = stm_now();
    saudio_setup(&(saudio_desc){ .logger.func = slog_func });  /* 让系统决定采样率 */
    sg_setup(&(sg_desc){ .environment = sglue_environment(), .logger.func = slog_func });

    fdps_game_init(&game, NULL);

    sg_image_desc id; memset(&id, 0, sizeof(id));
    id.type = SG_IMAGETYPE_2D;
    id.usage.dynamic_update = true;
    id.width = FB_W; id.height = FB_H;
    id.pixel_format = SG_PIXELFORMAT_RGBA8;
    id.num_mipmaps = 1;
    fb_img = sg_make_image(&id);

    sg_view_desc vd; memset(&vd, 0, sizeof(vd));
    vd.texture.image = fb_img;
    fb_view = sg_make_view(&vd);

    sg_sampler_desc sd; memset(&sd, 0, sizeof(sd));
    sd.min_filter = SG_FILTER_NEAREST;
    sd.mag_filter = SG_FILTER_NEAREST;
    sd.wrap_u = SG_WRAP_CLAMP_TO_EDGE;
    sd.wrap_v = SG_WRAP_CLAMP_TO_EDGE;
    smp = sg_make_sampler(&sd);

    static float verts[] = { -1,-1, 3,-1, -1,3 };
    vbuf = sg_make_buffer(&(sg_buffer_desc){ .size = sizeof(verts), .data = SG_RANGE(verts) });

    sg_shader_desc shd; memset(&shd, 0, sizeof(shd));
    shd.vertex_func.source = VS; shd.vertex_func.entry = "main";
    shd.fragment_func.source = FS; shd.fragment_func.entry = "main";
    shd.attrs[0].base_type = SG_SHADERATTRBASETYPE_FLOAT;
    shd.attrs[0].glsl_name = "pos";
    shd.views[0].texture.stage = SG_SHADERSTAGE_FRAGMENT;
    shd.views[0].texture.image_type = SG_IMAGETYPE_2D;
    shd.views[0].texture.sample_type = SG_IMAGESAMPLETYPE_FLOAT;
    shd.samplers[0].stage = SG_SHADERSTAGE_FRAGMENT;
    shd.samplers[0].sampler_type = SG_SAMPLERTYPE_FILTERING;
    shd.texture_sampler_pairs[0].stage = SG_SHADERSTAGE_FRAGMENT;
    shd.texture_sampler_pairs[0].view_slot = 0;
    shd.texture_sampler_pairs[0].sampler_slot = 0;
    shd.texture_sampler_pairs[0].glsl_name = "tex_smp";
    sg_shader sh = sg_make_shader(&shd);

    sg_pipeline_desc pd; memset(&pd, 0, sizeof(pd));
    pd.shader = sh;
    pd.layout.attrs[0].format = SG_VERTEXFORMAT_FLOAT2;
    pd.primitive_type = SG_PRIMITIVETYPE_TRIANGLES;
    pip = sg_make_pipeline(&pd);
}

static void play_sfx(const char *name) {
    uint8_t *pcm = NULL; size_t n = 0; int rate = 11025;
    if (fdps_wav_load("/home/ted/Games/FDPS", name, &pcm, &n, &rate) != 0) return;
    /* 8-bit unsigned PCM -> float，按 rate->44100 重复采样 */
    int sysrate = saudio_sample_rate();
    if (sysrate <= 0) sysrate = 44100;
    int factor = rate > 0 ? sysrate / rate : 4;
    if (factor < 1) factor = 1;
    static float buf[4096];
    int outn = 0;
    for (size_t i = 0; i < n && outn < 4096; ++i) {
        float v = ((int)pcm[i] - 128) / 128.0f;
        for (int k = 0; k < factor && outn < 4096; ++k)
            buf[outn++] = v;
    }
    saudio_push(buf, 4096);  /* 固定 4096，远小于 FIFO 容量 */
    free(pcm);
}

static void frame(void) {
    const char *sfx = fdps_game_take_sfx();
    if (sfx) play_sfx(sfx);
    uint64_t now = stm_now();
    double dt = stm_sec(now - last_time);
    last_time = now;
    fdps_game_tick(&game, dt);

    /* 索引帧缓冲 -> RGBA 纹理 */
    static uint32_t rgba[FB_W * FB_H];
    for (int i = 0; i < FB_W * FB_H; ++i) rgba[i] = game.pal[game.fb[i]];

    sg_image_data data; memset(&data, 0, sizeof(data));
    data.mip_levels[0].ptr = rgba;
    data.mip_levels[0].size = sizeof(rgba);
    sg_update_image(fb_img, &data);

    sg_pass pass; memset(&pass, 0, sizeof(pass));
    pass.action.colors[0].load_action = SG_LOADACTION_CLEAR;
    pass.action.colors[0].clear_value = (sg_color){0.02f,0.02f,0.04f,1.0f};
    pass.swapchain = sglue_swapchain();
    if (pass.swapchain.invalid) { sg_commit(); return; }
    sg_begin_pass(&pass);
    sg_bindings binds; memset(&binds, 0, sizeof(binds));
    binds.vertex_buffers[0] = vbuf;
    binds.views[0] = fb_view;
    binds.samplers[0] = smp;
    sg_apply_pipeline(pip);
    sg_apply_bindings(&binds);
    sg_draw(0, 3, 1);
    sg_end_pass();
    sg_commit();
}

static void cleanup(void) { sg_shutdown(); }

static int map_key(sapp_keycode k) {
    switch (k) {
        case SAPP_KEYCODE_UP: return FDPS_KEY_UP;
        case SAPP_KEYCODE_DOWN: return FDPS_KEY_DOWN;
        case SAPP_KEYCODE_LEFT: return FDPS_KEY_LEFT;
        case SAPP_KEYCODE_RIGHT: return FDPS_KEY_RIGHT;
        case SAPP_KEYCODE_ENTER: case SAPP_KEYCODE_SPACE:
        case SAPP_KEYCODE_X: case SAPP_KEYCODE_Z: return FDPS_KEY_ENTER;
        case SAPP_KEYCODE_C: return FDPS_KEY_STATUS;
        case SAPP_KEYCODE_I: return FDPS_KEY_ITEM;
        case SAPP_KEYCODE_ESCAPE: return FDPS_KEY_ESC;
        default: return FDPS_KEY_ENTER;  /* LOGO 任意键跳过 */
    }
}

static void input(const sapp_event *ev) {
    if (ev->type != SAPP_EVENTTYPE_KEY_DOWN) return;
    if (ev->key_code == SAPP_KEYCODE_ESCAPE) sapp_request_quit();
    int k = map_key(ev->key_code);
    if (k) fdps_game_key(&game, k);
}

sapp_desc sokol_main(int argc, char **argv) {
    (void)argc; (void)argv;
    return (sapp_desc){
        .init_cb = init, .frame_cb = frame, .cleanup_cb = cleanup, .event_cb = input,
        .width = FB_W * 3, .height = FB_H * 3,
        .window_title = "FDPS RE - Native Engine",
        .logger.func = slog_func,
    };
}
