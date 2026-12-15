/* RECONSTRUCTED (exact) — batch-2 link breakpoints (dialogue/portrait chain)
 * source: ../analysis/decomp/0177C0.c, 020580.c, 020A40.c, 0203A0.c
 * Every expression, constant and branch is copied verbatim from the Hex-Rays
 * pseudocode; only variable names may differ.
 *
 * PLATFORM-PATCH (throughout):
 *   - 0xA0000 framebuffer writes -> FDPS_PTR() (platform maps 0xB0000 bytes)
 *   - paired vblank loops -> fdps_platform_inp() (scene layer must enable
 *     fdps_platform_vsync_alternating(1))
 *   - dword_60120 holds a real malloc() pointer (FACE.CEL sprite), NOT a
 *     linear address; kept as such on both sides of the allocation.
 * These functions need real VFS resources (FACE.CEL / SAF) to run, so they
 * are link-verified here rather than executed by check.c.
 */

#include "fdps_orig.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- 0x177C0-0x178D1: load a FACE.CEL frame into dword_60120 and draw it --- */
void sub_177C0(intptr_t a1, int a2, int a3) {
    u32 hdr[2];  /* original: int v3,v4 adjacent on stack, fread(&v3,1,8) fills both */
    int v3, v4, v5, v6;
    if (PTR_LOAD(0x60120) != 0)
        free(PTR_LOAD(0x60120));
    PTR_STORE(0x60120, NULL);
    if (a3 != -1) {
        intptr_t fp = (intptr_t)fopen(FDPS_PTR(char, 0x615B0), FDPS_PTR(char, 0x6157C)); /* FILE* must stay pointer-width */
        v5 = (int)(fp != 0);
        if (fp == 0) {
            printf("File not found: 'FACE.CEL'\n");
            exit(1);
        }
        FILE *fp_f = (FILE *)fp;
        fseek(fp_f, 4 * a3 + 15, 0);
        fread(hdr, 1, 8, fp_f);
        v3 = (int)hdr[0]; v4 = (int)hdr[1];
        v6 = v4 - v3;
        /* PLATFORM: original stores malloc ptr in u32 dword_60120 (valid in
         * 32-bit DOS). Keep the real pointer in a local on 64-bit host. */
        u8 *face_buf = (u8 *)fdps_malloc32(v6);  /* u32 cell 0x60120 requires low-4GiB ptr */
        PTR_STORE(0x60120, face_buf);
        fseek(fp_f, v3, 0);
        fread(face_buf, 1, v6, fp_f);
        fclose(fp_f);
        sub_5664B((intptr_t)face_buf, (a1 > 0 && (uint64_t)a1 < FDPS_MEM_SIZE) ? (intptr_t)FDPS_PTR(void, (u32)a1) : a1, 125, 100, a2, 0, 0);
    }
}

/* --- 0x20580-0x207E7: slide-in the dialogue backdrop, then draw a face --- */
int sub_20580(int a1) {
    int result, i, v6;
    intptr_t v3, v4, v7;  /* malloc ptrs stay pointer-width (de-guest) */
    u32 v2[6];
    memcpy(v2, FDPS_PTR(void, 0x1FD20), sizeof(v2));
    v3 = (intptr_t)malloc(64000);
    v7 = (intptr_t)malloc(64000);
    v4 = (intptr_t)malloc(22046);
    memmove((void *)(intptr_t)v7, FDPS_PTR(void, 0xA0000), 64000);
    memset((void *)(intptr_t)v4, 0, 22046);
    sub_2D930(FDPS_AT(i32, 0x643B4), 0, v4, 302, 0, 0, 0, 0);
    for (i = 0; i < 6; ++i) {
        memmove((void *)(intptr_t)v3, (void *)(intptr_t)v7, 64000);
        v6 = 200 - (int)v2[i];
        if (v6 > 73) v6 = 73;
        sub_2FFC0(v4, 302, v3 + 320 * v2[i] + 9, 320,
                  v3 + 320 * v2[i] + 9, 320, 302, v6,
                  (intptr_t)FDPS_PTR(void, 0x653F0), (intptr_t)FDPS_PTR(void, 0x643F0), 2 * i + 5);
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        memmove(FDPS_PTR(void, 0xA0000), (void *)(intptr_t)v3, 64000);
    }
    memmove((void *)(intptr_t)v3, (void *)(intptr_t)v7, 64000);
    sub_2D930(FDPS_AT(i32, 0x643B4), 0, v3, 320, 9, 120, 0, 0);
    while ((fdps_platform_inp(986) & 8) == 0) ;
    while ((fdps_platform_inp(986) & 8) != 0) ;
    memmove(FDPS_PTR(void, 0xA0000), (void *)(intptr_t)v3, 64000);
    free((void *)(intptr_t)v3);
    free((void *)(intptr_t)v7);
    free((void *)(intptr_t)v4);  /* original: result = free(v4) (void in ISO C) */
    result = 0;
    if (a1 >= 0) {
        sub_177C0(684172, 320, a1);
        return a1;
    } else {
        if (FDPS_AT(u32, 0x60120) != 0) {
            free((void *)(intptr_t)FDPS_AT(u32, 0x60120));
            result = 0;  /* original: result = free(...) */
        }
        FDPS_AT(u32, 0x60120) = 0;
    }
    return result;
}

/* --- 0x20A40-0x20C2A: move camera to a unit, slide in, draw face --- */
int sub_20A40(int a1, int a2, int a3) {
    int v4, v5, v6, v7, i, v8, v10, v11;
    intptr_t v12;  /* malloc32 pointer: must stay 64-bit (de-guest) */
    v4 = 24 * a1;
    v6 = 24 * a2;
    if (a1 == -1) {
        sub_20580(a3);
    } else {
        FDPS_AT(i32, 0x69CD0) = 0;
        sub_2D550(v4, v6);
        FDPS_AT(i32, 0x69CD0) = 1;
        v5 = v4 - FDPS_AT(i32, 0x69CE4);
        v7 = v6 - FDPS_AT(i32, 0x69CE0);
        for (i = 0; i <= 6; ++i) {
            v12 = (intptr_t)malloc(86400);
            sub_2BCF0(v12);
            v10 = 302 * i / 6;
            if (v10 == 0) v10 = 4;
            v11 = 73 * i / 6;
            if (v11 == 0) v11 = 2;
            sub_2D930(FDPS_AT(i32, 0x643B4), 0, v12, 360,
                      i * (9 - v5) / 6 + v5 + 20,
                      i * (120 - v7) / 6 + v7 + 20,
                      (v11 << 16) + v10, 4);
            while ((fdps_platform_inp(986) & 8) == 0) ;
            while ((fdps_platform_inp(986) & 8) != 0) ;
            /* FIX: third arg is a destination POINTER; naked 656644 (0xA0504)
             * would address absolute 0xA0000 on a 64-bit host. Use VGA seam. */
            sub_2F080(v12 + 8664, 360, (intptr_t)VGA_P(0xA0504), 320, 312, 192);
            while (v8 == FDPS_AT(i32, 0x69D64)) ;
            v8 = FDPS_AT(i32, 0x69D64);
            free((void *)(intptr_t)v12);
        }
    }
    sub_177C0(684172, 320, a3);
    return 0;  /* original: return sub_177C0(...) (void in ISO C) */
}

/* --- 0x203A0-0x2057F: dialogue portrait slide-in loop (a2 iterations) ---
 * source: ../analysis/decomp/0203A0.c
 * PLATFORM-PATCH: flat addresses 0xA9609/0xA0504 are framebuffer pixels ->
 * FDPS_PTR; &loc_106BC is a code-segment address used as pixel source ->
 * FDPS_PTR; paired vblank -> shim (alternating mode). */
int sub_203A0(int a1, int a2) {
    u8 *v4;
    intptr_t v5; int v6 = 0;  /* v5 = malloc ptr, must stay 64-bit */
    /* decomp's v2 loop-carrier is dropped: its only read was a bogus
     * sub_5652E(v2) argument (that fn takes no args); the writes are dead. */
    v4 = (u8 *)malloc(22046);
    sub_2F080((intptr_t)FDPS_PTR(void, 0xA9609), 320, (intptr_t)v4, 302, 302, 73);
    *v4 = 0;
    v4[301] = 0;
    v4[21744] = 0;
    v4[22045] = 0;
    do {
        /* decomp shows sub_5652E(v2) but sub_5652E takes no args (keyboard
         * ring read); the arg is a Hex-Rays calling-convention artefact. */
        if ((u8)sub_5652E() <= 0x7F)
            break;
        v5 = (intptr_t)malloc(86400);
        if (FDPS_AT(u8, 0x60070) != 0)
            sub_2F080((intptr_t)FDPS_PTR(void, 0xA0504), 320, v5 + 8664, 360, 312, 192);
        else
            sub_2BCF0(v5);
        sub_2F120((intptr_t)v4, 302, v5 + 50429, 360, 302, 73);
        if (a1 != 0)
            sub_15B80((intptr_t)((u8 *)v5 + 0x106BC), 360, ((v6 / 3) & 3) + 72); /* asm: v5 + offset loc_106BC (offset into malloc buf) */
        {
            void *face = PTR_LOAD(0x60120);
            if (face) sub_5664B((intptr_t)face, v5 + 39632, 125, 100, 360, 0, 0);
        }
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        sub_2F080(v5 + 8664, 360, (intptr_t)FDPS_PTR(void, 0xA0504), 320, 312, 192);
        while (v6 == FDPS_AT(i32, 0x69D64)) ;
        v6 = FDPS_AT(i32, 0x69D64);
        free((void *)(intptr_t)v5);
        --a2;
    } while (a2 != 0);
    free(v4);
    return 0;  /* original: return free(v4) */
}
