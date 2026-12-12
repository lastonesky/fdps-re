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

STUB1(sub_30270, 0x30270)
STUB0(sub_2B870, 0x2B870)
STUB0(sub_2A920, 0x2A920)
STUB1(sub_30F80, 0x30F80)
STUB3P(sub_25990, 0x25990)
STUB0(sub_3D622, 0x3D622)
STUB0(sub_3C458, 0x3C458)
STUBV2(sub_142D0, 0x142D0)
static void stub_30CB0(const char *a1) { (void)a1; (void)fdps_stub(0x30CB0, "sub_30CB0"); }
void sub_30CB0(const char *a1) { stub_30CB0(a1); }
STUB1(sub_24460, 0x24460)
STUBV0(sub_23DF0, 0x23DF0)
STUBV0(funcs_2A82E, 0x2A82E)
static int stub_21620(const char *a1) { (void)a1; return fdps_stub(0x21620, "sub_21620"); }
int sub_21620(const char *a1) { return stub_21620(a1); }

/* VGA vsync redraw called by sub_2D550; needs platform video shim. */

/* RLE variants: original __usercall register ABI, cannot be called from C. */
STUB4(sub_56B9A, 0x56B9A)
STUB4(sub_56E84, 0x56E84)
/* sub_5738B (case 9) / sub_57686 (case 11) now reconstructed in
 * game_rle_mapped.c; only the still-missing variants remain stubs. */
STUB4(sub_57503, 0x57503)
STUB4(sub_577E4, 0x577E4)
