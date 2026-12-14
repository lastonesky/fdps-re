/* RECONSTRUCTED structure (exact call sequences; heavy callees stubbed)
 * source: ../analysis/decomp/020E60.c .. 021E50.c (funcs_29371 table members)
 *
 * Each scene function: optional sub_23B90 setup -> sub_22720 -> sub_21620
 * with its IconNN.dat -> sub_20C30 -> optional sub_2D8E0 -> sub_2D7E0(x).
 * All calls/arguments below are copied verbatim from the decompilations. */

#include "fdps_orig.h"

int sub_23B90(int a1);
int sub_22720(void);
int sub_21620(const char *a1);

#define SCENE0(name, icon, arg) \
    int name(void) { \
        (void)sub_22720(); (void)sub_21620(icon); (void)sub_20C30(); \
        return sub_2D7E0(arg); }
#define SCENE1(name, icon, arg, s1) \
    int name(void) { \
        (void)sub_23B90(s1); (void)sub_22720(); (void)sub_21620(icon); \
        (void)sub_20C30(); return sub_2D7E0(arg); }
#define SCENE2(name, icon, s1, s2) \
    int name(void) { \
        (void)sub_23B90(s1); (void)sub_23B90(s2); (void)sub_22720(); \
        (void)sub_21620(icon); (void)sub_20C30(); return sub_2D7E0(0); }
#define SCENECLEAR(name, icon) \
    int name(void) { \
        int v0; (void)sub_22720(); (void)sub_21620(icon); v0 = sub_20C30(); \
        (void)sub_2D8E0(v0); return sub_2D7E0(0); }
#define SCENELATE(name, icon, s1) \
    int name(void) { \
        (void)sub_22720(); (void)sub_23B90(s1); (void)sub_21620(icon); \
        (void)sub_20C30(); return sub_2D7E0(0); }

int sub_20E60(void) {
    (void)sub_23B90(0);
    (void)sub_22720(); (void)sub_21620("Icon00.dat"); (void)sub_20C30();
    *(u8 *)(intptr_t)(sub_2CFA0(2) + 37) = 11;
    *(u16 *)(intptr_t)(sub_2CFA0(2) + 64) = 100;
    return sub_2D7E0(0);
}
SCENE1(sub_20EC0, "Icon01.dat", 0, 6)
SCENE1(sub_20F00, "Icon02.dat", 0, 4)
SCENE1(sub_20F40, "Icon03.dat", 0, 1)
SCENE0(sub_20F80, "Icon04.dat", 0)
SCENE0(sub_20FC0, "Icon05.dat", 0)
SCENE1(sub_21000, "Icon06.dat", 0, 3)
SCENE1(sub_21040, "Icon07.dat", 0, 2)
SCENE2(sub_21080, "Icon08.dat", 8, 9)
SCENE0(sub_210D0, "Icon09.dat", 0)
SCENE1(sub_21110, "Icon10.dat", 0, 7)
SCENE0(sub_21150, "Icon11.dat", 0)
SCENE0(sub_21190, "Icon12.dat", 0)
SCENE0(sub_211D0, "Icon13.dat", 0)
int sub_21210(void) {
    int v0;
    (void)sub_23B90(5); (void)sub_22720(); (void)sub_21620("Icon14.dat");
    v0 = sub_20C30(); (void)v0; (void)sub_2D8E0(); return sub_2D7E0(0);
}
SCENE0(sub_21260, "Icon15.dat", 0)
SCENE0(sub_212A0, "Icon16.dat", 3)
SCENE0(sub_212E0, "Icon17.dat", 0)
SCENE1(sub_21320, "Icon18.dat", 0, 11)
SCENE0(sub_21360, "Icon19.dat", 0)
SCENE0(sub_213A0, "Icon20.dat", 0)
SCENE0(sub_213E0, "Icon21.dat", 3)
SCENE0(sub_21420, "Icon22.dat", 3)
SCENELATE(sub_21460, "Icon23.dat", 10)
SCENE0(sub_214A0, "Icon24.dat", 0)
SCENE0(sub_214E0, "Icon25.dat", 0)
SCENE0(sub_21520, "Icon26.dat", 0)
SCENE0(sub_21560, "Icon27.dat", 0)
SCENE0(sub_215A0, "Icon28.dat", 0)
SCENE0(sub_215E0, "Icon29.dat", 0)

/* RECONSTRUCTED (table dispatch) — funcs_2A82E
 * source: ../analysis/decomp/02A280.asm.txt:413-417
 *   mov dword_69CF4, 0
 *   mov eax, dword_69CF4
 *   lea eax, ds:0[eax*4]
 *   call funcs_2A82E[eax]
 * The table at 0x60074 holds the 30 chapter-init functions below. Hex-Rays
 * renders the indirect call as funcs_2A82E(); on the host we dispatch on the
 * same dword_69CF4 global that the caller sets before invoking us. */
static int (*const scene_inits[30])(void) = {
    sub_20E60, sub_20EC0, sub_20F00, sub_20F40, sub_20F80,
    sub_20FC0, sub_21000, sub_21040, sub_21080, sub_210D0,
    sub_21110, sub_21150, sub_21190, sub_211D0, sub_21210,
    sub_21260, sub_212A0, sub_212E0, sub_21320, sub_21360,
    sub_213A0, sub_213E0, sub_21420, sub_21460, sub_214A0,
    sub_214E0, sub_21520, sub_21560, sub_215A0, sub_215E0
};

void funcs_2A82E(void) {
    int scene = FDPS_AT(i32, 0x69CF4);
    if (scene < 0 || scene >= 30) return;
    (void)scene_inits[scene]();
}

/* RECONSTRUCTED (table dispatch) — funcs_29371
 * main@0x291F0: v6 = funcs_29371[dword_69CF4](); v5 = sub_30F80(v6).
 * The 30 entries are the same scene-init functions listed above (verified
 * against RECON_STATUS.md "场景调度"). */
int funcs_29371(void) {
    int scene = FDPS_AT(i32, 0x69CF4);
    if (scene < 0 || scene >= 30) return 0;
    return scene_inits[scene]();
}
