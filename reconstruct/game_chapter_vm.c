/* RECONSTRUCTED (verbatim from Hex-Rays) — sub_21620 @0x21620
 * Chapter-event script interpreter: parses an ICONANN.SAF entry and executes
 * opcodes 0x00..0x63 (unit movement, camera, dialogue, sound, AI, scene load).
 * source: ../analysis/decomp/021620.c
 *
 * PLATFORM NOTE: the original __usercall takes (scene in EAX, filename in a2).
 * The existing host declaration/call sites pass only the filename; scene id is
 * available in dword_69CF4, so we use that for sub_2D8E0 and keep 1-arg ABI. */
#include "fdps_orig.h"
#include <string.h>

static intptr_t vmres(u32 v) {
    return v < FDPS_MEM_SIZE ? (intptr_t)FDPS_PTR(void, v) : (intptr_t)v;
}

/* Diagnostic: dump the live unit table (sprite id + hidden bit + talk id).
 * Enabled by FDPS_VM_UNITS; used to trace which on-screen actor survives the
 * black-hole cutscene. Purely observational, never affects gameplay. */
static void vm_dump_units(int v9, const char *tag) {
    if (!getenv("FDPS_VM_UNITS")) return;
    int n = FDPS_AT(i32, 0x60150);
    fprintf(stderr, "UNITS %s v9=%d n=%d:", tag, v9, n);
    for (int i = 0; i < n && i < 40; ++i) {
        intptr_t u = sub_2CFA0(i);
        fprintf(stderr, " [%d]@%d,%d/sp=%d/%s/talk=%d", i, FDPS_AT(u8, u), FDPS_AT(u8, u+1), FDPS_AT(u8, u+7),
                (FDPS_AT(u8, u+5) & 1) ? "HID" : "SHO", FDPS_AT(u8, u+49));
    }
    fprintf(stderr, "\n");
}

/* Capture the guest framebuffer at a named VM checkpoint into a raw pair
 * (<base>.idx + <base>.pal), later rendered to PNG by the host tools. */
static void vm_dump_frame(int v9, const char *tag) {
    const char *dir = getenv("FDPS_VM_FRAME_DIR");
    if (!dir) return;
    char path[512];
    snprintf(path, sizeof path, "%s/vm_%s_%04d.idx", dir, tag, v9);
    FILE *f = fopen(path, "wb");
    if (!f) return;
    u8 idx[320 * 200], pal[256 * 3];
    fdps_vram_snapshot(idx);
    fdps_dac_snapshot(pal);
    fwrite(idx, 1, sizeof idx, f);
    fwrite(pal, 1, sizeof pal, f);
    fclose(f);
    fprintf(stderr, "VMFRAME %s v9=%d -> %s\n", tag, v9, path);
}

int sub_21620(const char *filename) {
    int v18 = 1, v9 = 0, v10 = 0, v15 = 0;
    void *v5[20] = {0};
    sub_2D8E0();
    intptr_t v8 = (intptr_t)sub_39820((intptr_t)FDPS_PTR(char, 0x600EC)); /* ICONANI.VFS */
    if (!v8) { printf("file not found: ICONANI\n"); sub_56510(); }
    intptr_t v7 = sub_39940(filename, v8);
    while (v7 != 0) {
        if (!v18) { free((void *)v7); goto LABEL_80; }
        sub_56523(v7);
        FDPS_AT(i32, 0x69CD0) = 0;
        u8 op = *(u8 *)(v9 + v7);
        if (getenv("FDPS_VM_DEBUG") && ((op >= 0x0A && op <= 0x0C) || op == 6 || getenv("FDPS_VM_ALL")))
            fprintf(stderr, "VM: op=%02x v9=%d n=%d args=%02x,%02x,%02x\n", op, v9,
                    FDPS_AT(i32, 0x60150), *(u8 *)(v9 + v7 + 1),
                    *(u8 *)(v9 + v7 + 2), *(u8 *)(v9 + v7 + 3));
        if (op < 0x0C) {
            if (op < 6) {
                if (op < 3) {
                    if (op != 0) {
                        if (op <= 1) v9 = sub_21F30(v7, v9);
                        else v9 = sub_220D0(v7, v9);
                    } else v18 = 0;
                } else if (op <= 3) {
                    sub_1FF30(FDPS_AT(i32,0x60124), *(u8 *)(v9+v7+1), 655360, 320, 208, 0, 109);
                    v9 += 2;
                } else if (op <= 4) {
                    int a2v = *(u8 *)(v9+v7+1);
                    if (a2v == 255) a2v = v15;
                    sub_23800(FDPS_AT(i32,0x69CF4), a2v, *(u8 *)(v9+v7+2));
                    v9 += 3;
                } else v9 = sub_21E00(v7, v9);
            } else if (op <= 6) {
                char nm[16];
                snprintf(nm, sizeof nm, "Icon%04d.saf", *(u8 *)(v9+v7+1));
                u32 pv = 0; sub_293D0(v8, nm, (int *)&pv);
                sub_22290(pv); free((void *)(intptr_t)pv);
                if (*(u8 *)(v9+v7+1) == 7) {
                    vm_dump_units(v9, "after SAF7");
                    vm_dump_frame(v9, "saf7");
                }
                v9 += 2;
            } else if (op < 9) {
                if (op <= 7) {
                    int i = *(u8 *)(v9+v7+1); if (i == 255) i = -1;
                    sub_30960(i); v9 += 2;
                } else {
                    char nm[16];
                    snprintf(nm, sizeof nm, "Icon%04d.wav", *(u8 *)(v9+v7+1));
                    if (v10 < 20) {
                        u32 pv = 0; sub_293D0(v8, nm, (int *)&pv);
                        v5[v10] = (void *)(intptr_t)pv;
                        sub_30790((u8 *)(intptr_t)pv, 1, -1, -1); ++v10;
                    }
                    v9 += 2;
                }
            } else if (op <= 9) v9 = sub_221B0(v7, v9);
            else if (op <= 0x0A) {
                int idx = *(u8 *)(v9+v7+1);
                if (idx < FDPS_AT(i32,0x60150)) {
                    intptr_t u = sub_2CFA0(idx);
                    FDPS_AT(u8,u)   = *(u8 *)(v9+v7+2);
                    FDPS_AT(u8,u+1) = *(u8 *)(v9+v7+3);
                    FDPS_AT(u8,u+3) = *(u8 *)(v9+v7+4);
                }
                v9 += 5;
            } else {
                int idx = *(u8 *)(v9+v7+1);
                if (idx < FDPS_AT(i32,0x60150)) {
                    FDPS_AT(u8, sub_2CFA0(idx)+5) |= 1;
                    if (getenv("FDPS_VM_DEBUG") && idx == 0x0E)
                        fprintf(stderr, "HIDE unit=%d sprite=%d v9=%d n=%d\n",
                                idx, FDPS_AT(u8, sub_2CFA0(idx)+7), v9,
                                FDPS_AT(i32,0x60150));
                    if (v9 == 793) {
                        vm_dump_units(v9, "after HIDE14@793");
                        vm_dump_frame(v9, "hide793");
                    }
                    if (v9 == 904) {
                        vm_dump_units(v9, "after HIDE13@904");
                        vm_dump_frame(v9, "hide904");
                    }
                }
                v9 += 2;
            }
        } else if (op <= 0x0C) {
            int idx = *(u8 *)(v9+v7+1);
            if (idx < FDPS_AT(i32,0x60150)) {
                FDPS_AT(u8, sub_2CFA0(idx)+5) &= ~1;
                memset(FDPS_PTR(void, sub_2CFA0(idx)+34), 0, 6);
                if (getenv("FDPS_VM_DEBUG") && idx == 0x0E)
                    fprintf(stderr, "SHOW unit=%d sprite=%d v9=%d n=%d\n",
                            idx, FDPS_AT(u8, sub_2CFA0(idx)+7), v9,
                            FDPS_AT(i32,0x60150));
                if (v9 == 803) {
                    vm_dump_units(v9, "after SHOW14@803");
                    vm_dump_frame(v9, "show803");
                }
            }
            v9 += 2;
        } else if (op < 0x12) {
            if (op < 0x0F) {
                if (op <= 0x0D) {
                    FDPS_AT(i32,0x69CE4) = 24**(u8 *)(v9+v7+1);
                    FDPS_AT(i32,0x69CE0) = 24**(u8 *)(v9+v7+2);
                    FDPS_AT(i32,0x69CD4) = FDPS_AT(i32,0x69CE4)+24;
                    FDPS_AT(i32,0x69CCC) = FDPS_AT(i32,0x69CE0)+24;
                    v9 += 3;
                } else { sub_223E0(*(u8 *)(v9+v7+1)); v9 += 2; }
            } else if (op <= 0x0F) { sub_22450(*(u8 *)(v9+v7+1)); v9 += 2; }
            else if (op <= 0x10) v9 = sub_224C0(v7, v9);
            else { FDPS_AT(i32,0x69CF4)=*(u8 *)(v9+v7+1); sub_22720(); v9 += 2; }
        } else if (op <= 0x12) {
            intptr_t u = sub_2CFA0(*(u8 *)(v9+v7+1));
            int idx = *(u8 *)(v9+v7+2);
            FDPS_AT(u8,u+idx+37) = *(u8 *)(v9+v7+3);
            v9 += 4;
        } else if (op < 0x15) {
            if (op <= 0x13) {
                FDPS_AT(u8, 0x640D8 + *(u8 *)(v9+v7+1)) = *(u8 *)(v9+v7+2);
                v9 += 3; sub_2E6A0();
            } else {
                intptr_t map = vmres(FDPS_AT(u32, FDPS_AT(u32,0x69CB0)));
                int rows = FDPS_AT(i16, map+7);
                intptr_t cell = map + 2*(*(u8 *)(v9+v7+2)*rows + *(u8 *)(v9+v7+1)) + 11;
                FDPS_AT(i16, cell) = *(i16 *)(v9+v7+3);
                v9 += 5;
            }
        } else if (op <= 0x15) {
            sub_22F10((u8 *)PTR_LOAD(0x643CC), 0, 255,
                      *(u8 *)(v9+v7+1), *(u8 *)(v9+v7+2), *(u8 *)(v9+v7+3));
            v9 += 4;
        } else if (op < 0x62) {
            if (op != 97) { v18 = 0; continue; }
            for (int i = 0; i < 10; ++i) { FDPS_AT(i32,0x69CEC)=99; sub_1DD00(3); }
            sub_23950(); v9++;
        } else if (op <= 0x62) {
            sub_10010(*(u8 *)(v9+v7+1), *(u8 *)(v9+v7+2)); v9 += 3;
        } else {
            if (op != 99) { v18 = 0; continue; }
            sub_225D0(); v9++;
        }
    }
LABEL_80:
    /* PLATFORM-PATCH: LABEL_80 frees the VFS handle (v8), per the decompile
     * (free(v8) @LABEL_80). The !v18 exit path already freed v7, so freeing
     * v7 here too was a double-free and leaked v8. */
    free((void *)v8);
    for (int i = 0; i < v10; ++i) free((void *)v5[i]);
    FDPS_AT(i32, 0x69CD0) = 1;
    return FDPS_AT(i32, 0x69CF4);
}
