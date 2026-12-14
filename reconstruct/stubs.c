/* Every unreconstructed original function is an explicit abort.
 * This is deliberate: no guessed return value may enter the code tree. */

#include "fdps_orig.h"

#define STUB0(name, ea) int name(void) { return fdps_stub(ea, #name); }
#define STUB1(name, ea) int name(int a1) { (void)a1; return fdps_stub(ea, #name); }
#define STUB2(name, ea) int name(int a1, int a2) { (void)a1; (void)a2; return fdps_stub(ea, #name); }
#define STUB3P(name, ea) int name(int a1, int a2, int *a3) { (void)a1; (void)a2; (void)a3; return fdps_stub(ea, #name); }
#define STUB7(name, ea) int name(int a1, int a2, int a3, int a4, int a5, int a6, int a7) { (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; return fdps_stub(ea, #name); }
#define STUBV0(name, ea) void name(void) { (void)fdps_stub(ea, #name); }
#define STUBV1(name, ea) void name(int a1) { (void)a1; (void)fdps_stub(ea, #name); }
#define STUBV2(name, ea) void name(int a1, int a2) { (void)a1; (void)a2; (void)fdps_stub(ea, #name); }
#define STUB4(name, ea) int name(int a1, int a2, int a3, int a4) { (void)a1; (void)a2; (void)a3; (void)a4; return fdps_stub(ea, #name); }
#define STUB2P(name, ea) int name(int a1, intptr_t *a2) { (void)a1; (void)a2; return fdps_stub(ea, #name); }
#define STUBV3(name, ea) void name(int a1, int a2, int a3) { (void)a1; (void)a2; (void)a3; (void)fdps_stub(ea, #name); }
#define STUB8(name, ea) int name(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8) { (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; return fdps_stub(ea, #name); }

STUB1(sub_30F80, 0x30F80)
/* sub_14AA0, its menu input/condition chain are reconstructed; only the
 * settings screen sub_17C90 and the two unit-interaction paths remain STUB. */
STUB8(sub_17C90, 0x17C90)
/* sub_15460 / sub_16A90 / sub_1E3C0 (NPC interaction + phase wrap-up)
 * are now reconstructed in game_interaction.c, together with their full
 * dependency closure (27 functions incl. the funcs_12A48[30] callback table). */
STUB0(sub_3D622, 0x3D622)
STUB1(sub_24460, 0x24460)
STUB0(sub_23DF0, 0x23DF0)
/* sub_30A30 reconstructed in game_interaction.c */

/* VGA vsync redraw called by sub_2D550; needs platform video shim. */

/* RLE variants: original __usercall register ABI, cannot be called from C. */
STUB4(sub_56B9A, 0x56B9A)
STUB4(sub_56E84, 0x56E84)
/* sub_5738B (case 9) / sub_57686 (case 11) now reconstructed in
 * game_rle_mapped.c; only the still-missing variants remain stubs. */
STUB4(sub_57503, 0x57503)
STUB4(sub_577E4, 0x577E4)
