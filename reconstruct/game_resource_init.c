/* RECONSTRUCTED (exact except marked platform patches)
 * source: ../analysis/decomp/018920.c/.asm.txt  (sub_18920 @0x18920)
 *         ../analysis/decomp/029630.c/.asm.txt  (sub_29630 @0x29630)
 *
 * All string symbol addresses were resolved from FDPS.EXE.i64 via IDA MCP;
 * see ../analysis/generated/strings_060000.txt.  The `+N` offsets skip junk
 * prefix bytes painted into the original string table.
 *
 * PLATFORM-PATCH: sub_56560 (DOS int 21h interrupt-vector hook) is a no-op
 * on the host; the original global state is still initialised verbatim.
 */

#include "fdps_orig.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* RECONSTRUCTED (exact) — sub_18920 @0x18920 */
int sub_18920(intptr_t a1) {
    sub_293D0(a1, FDPS_PTR(const char, 0x6160C), (int *)FDPS_PTR(void, 0x63FD8));
    sub_293D0(a1, FDPS_PTR(const char, 0x61619 + 3), (int *)FDPS_PTR(void, 0x63FEC));
    sub_293D0(a1, FDPS_PTR(const char, 0x6162C), (int *)FDPS_PTR(void, 0x63FE0));
    sub_293D0(a1, FDPS_PTR(const char, 0x61638), (int *)FDPS_PTR(void, 0x63FD4));
    sub_293D0(a1, FDPS_PTR(const char, 0x61648), (int *)FDPS_PTR(void, 0x63FD0));
    sub_293D0(a1, FDPS_PTR(const char, 0x61654), (int *)FDPS_PTR(void, 0x63FE4));
    sub_293D0(a1, FDPS_PTR(const char, 0x6165F + 1), (int *)FDPS_PTR(void, 0x63FF0));
    sub_293D0(a1, FDPS_PTR(const char, 0x61670), (int *)FDPS_PTR(void, 0x63FE8));
    return sub_293D0(a1, FDPS_PTR(const char, 0x61680), (int *)FDPS_PTR(void, 0x63FDC));
}

/* String addresses (IDA-confirmed): base + N from the decomp symbols. */
#define S_MISC      0x60128
#define S_FDEPAL    0x61CCC
#define S_FIGHTPAL  0x61CD4
#define S_CURSOR    0x61CDE + 2
#define S_COMMAND   0x61CEC
#define S_SHADOW    0x61CF8
#define S_ICONSTS   0x61D03 + 1
#define S_MESSAGE   0x61D10
#define S_NUMBER    0x61D1C
#define S_SELBAR    0x61D27 + 1
#define S_LEVUP     0x61D33 + 1
#define S_BASEWAV   0x61D3E + 2
#define S_BASEANI   0x61D4C
#define S_ADWIN     0x61D58
#define S_EASYBAR   0x61D62 + 2
#define S_BAR       0x61D70
#define S_FIELD     0x61D78
#define S_FON       0x61DA1 + 3
#define S_TXT00     0x61DAF + 1
#define S_FMER1     0x61DBD + 3
#define S_WB        0x61DCA + 2
#define S_FMER2     0x61DCF + 1
#define S_MER1      0x61DDA + 2
#define S_MER2      0x61DE5 + 3
#define S_RB        0x61DF1 + 3

/* de-guest rule: dst is a pointer-valued guest CELL (u32 linear address),
 * not a host u32*. The typed store validates it is a low-4GiB malloc32 pointer. */
static int load_required(intptr_t idx, int addr, u32 cell) {
    char name[16];
    snprintf(name, sizeof name, "%s", FDPS_PTR(const char, addr));
    void *p = (void *)(intptr_t)sub_39940(name, idx);
    PTR_STORE(cell, p);
    if (p == NULL) {
        sub_56510();
        exit(1);
    }
    return 0;
}

/* RECONSTRUCTED (exact except platform no-op) — sub_29630 @0x29630 */
void sub_29630(int a1) {
    (void)a1;  /* original a1 = DOS registers pointer; unused after patch */
    FDPS_AT(u8, 0x6403C) = 16;
    FDPS_AT(u8, 0x6403D) = 16;
    FDPS_AT(i32, 0x6403E) = 1;
    FDPS_AT(i32, 0x64042) = 1;
    FDPS_AT(i32, 0x64046) = 32;
    FDPS_AT(u8, 0x6404A) = 0;
    FDPS_AT(i32, 0x6404B) = 16;
    FDPS_AT(i32, 0x6404F) = 18;

    /* PLATFORM-PATCH: original sub_56560 hooks DOS int 09h; no host equivalent. */

    /* PLATFORM-PATCH: dword_64108 is consumed as a LINEAR address by all
     * record helpers (sub_23920/FDPS_PTR(...)). A 64-bit malloc pointer
     * truncated into this u32 becomes a bogus linear address, so reserve a
     * linear slot inside the mapped image instead (same fix as 0x78000 slot
     * for dword_69CD8 in game_batch3.c). */
    FDPS_AT(u32, 0x64108) = 0x79000;

    char misc_name[16] = "MISC.VFS";
    intptr_t v4 = (intptr_t)sub_39820((intptr_t)misc_name);
    if (v4 == 0) {
        printf("file not found: 'Misc.vfs'\n");
        exit(1);
    }
    sub_18920(v4);

    load_required(v4, S_FDEPAL,   0x643CC);
    load_required(v4, S_FIGHTPAL, 0x643E4);
    load_required(v4, S_CURSOR,   0x643C8);
    load_required(v4, S_COMMAND,  0x643C4);
    load_required(v4, S_SHADOW,   0x643E0);
    load_required(v4, S_ICONSTS,  0x643D8);
    load_required(v4, S_MESSAGE,  0x643B4);
    load_required(v4, S_NUMBER,   0x643DC);
    load_required(v4, S_SELBAR,   0x643A8);
    load_required(v4, S_LEVUP,    0x643A0);
    load_required(v4, S_BASEWAV,  0x643AC);
    load_required(v4, S_BASEANI,  0x643BC);
    load_required(v4, S_ADWIN,    0x643C0);

    char n[16];
    /* PLATFORM-PATCH: these buffers are real pointers used only inside this
     * function (plus free in teardown). Keeping them in intptr_t avoids the
     * 64->32 truncation that corrupted memset when stored in a u32 global. */
    snprintf(n, sizeof n, "%s", FDPS_PTR(const char, S_EASYBAR));
    intptr_t v6 = sub_39940(n, v4);
    if (v6 == 0) { sub_56510(); exit(1); }
    intptr_t buf_a4 = (intptr_t)fdps_malloc32(774);
    memset((void *)buf_a4, 0, 774);
    FDPS_AT(u32, 0x643A4) = (u32)buf_a4;  /* kept for teardown bookkeeping only */
    for (int i = 0; i < 3; ++i)
        sub_5664B(*(u32 *)(v6 + 15 + 4 * i) + v6,
                  buf_a4 + 258 * i, 43, 6, 43, 0, 0);
    free((void *)v6);

    snprintf(n, sizeof n, "%s", FDPS_PTR(const char, S_BAR));
    intptr_t v7 = sub_39940(n, v4);
    if (v7 == 0) { sub_56510(); exit(1); }
    intptr_t buf_b0 = (intptr_t)fdps_malloc32(2808);
    memset((void *)buf_b0, 0, 2808);
    FDPS_AT(u32, 0x643B0) = (u32)buf_b0;
    for (int j = 0; j < 3; ++j)
        sub_5664B(*(u32 *)(v7 + 15 + 4 * j) + v7,
                  buf_b0 + 936 * j, 117, 8, 117, 0, 0);
    free((void *)v7);
    free((void *)v4);

    char field_name[16] = "FIELD.VFS";
    intptr_t v5 = (intptr_t)sub_39820((intptr_t)field_name);
    if (v5 == 0) { printf("file not found: 'field.vfs'\n"); exit(1); }
    load_required(v5, S_FON,   0x643D4);
    load_required(v5, S_TXT00, 0x643D0);
    free((void *)v5);

    /* Build the 16-colour ramp cache files if they don't exist. */
    char fm1[16], fm2[16], m1[16], m2[16], mode[8];
    snprintf(fm1, sizeof fm1, "%s", FDPS_PTR(const char, S_FMER1));
    snprintf(fm2, sizeof fm2, "%s", FDPS_PTR(const char, S_FMER2));
    snprintf(m1, sizeof m1, "%s", FDPS_PTR(const char, S_MER1));
    snprintf(m2, sizeof m2, "%s", FDPS_PTR(const char, S_MER2));
    snprintf(mode, sizeof mode, "%s", FDPS_PTR(const char, S_WB));
    if (access(fm1, 0) != 0) {
        sub_2ACF0((intptr_t)FDPS_AT(u32, 0x643E4));
        FILE *f = fopen(fm1, mode); fwrite(FDPS_PTR(void, 0x653F0), 1, 18432, f); fclose(f);
        f = fopen(fm2, mode); fwrite(FDPS_PTR(void, 0x643F0), 1, 4096, f); fclose(f);
        sub_2ACF0((intptr_t)FDPS_AT(u32, 0x643CC));
        f = fopen(m1, mode); fwrite(FDPS_PTR(void, 0x653F0), 1, 18432, f); fclose(f);
        f = fopen(m2, mode); fwrite(FDPS_PTR(void, 0x643F0), 1, 4096, f); fclose(f);
    } else {
        snprintf(mode, sizeof mode, "%s", FDPS_PTR(const char, S_RB));
        FILE *f = fopen(m1, mode); fread(FDPS_PTR(void, 0x653F0), 1, 18432, f); fclose(f);
        f = fopen(m2, mode); fread(FDPS_PTR(void, 0x643F0), 1, 4096, f); fclose(f);
    }
}
