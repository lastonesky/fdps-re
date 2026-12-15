/* RECONSTRUCTED — audio dispatch layer (platform no-op for AIL driver)
 * source: ../analysis/decomp/0305C0.c (sub_305C0 @0x305C0, RIFF WAV parser)
 *         ../analysis/decomp/030790.c (sub_30790 @0x30790, AIL playback)
 *         ../analysis/decomp/02A1C0.c (sub_2A1C0 @0x2A1C0, sound dispatch)
 *
 * Per project convention audio/CD/CRT are platform-layer no-ops; the AIL
 * DPMI driver calls (sub_3F26E/sub_3EC6B/...) are deliberately omitted.
 * The WAV header parser and the audio-enabled flag checks are exact. */
#include "fdps_orig.h"

int sub_2A1C0(intptr_t a1);
int sub_30790(u8 *a1, int a2, int a3, int a4);

/* sub_305C0: parse RIFF/WAVE fmt+data chunks, no AIL dependency. */
static int sub_305C0(u8 *a1, int a2) {
    if (a1[0] != 'R' || a1[1] != 'I' || a1[2] != 'F' || a1[3] != 'F') return -1;
    if (a1[8] != 'W' || a1[9] != 'A' || a1[10] != 'V' || a1[11] != 'E') return -1;
    u8 *v6 = a1 + 12, *v3 = NULL, *v4 = NULL;
    for (;;) {
        if (v6[0]=='f' && v6[1]=='m' && v6[2]=='t' && v6[3]==' ') v3 = v6;
        if (v6[0]=='d' && v6[1]=='a' && v6[2]=='t' && v6[3]=='a') v4 = v6;
        if (v3 && v4) break;
        v6 += *(u32 *)(v6 + 4) + 8;
    }
    *(u8 *)a2 = v3[10];                 /* bits/sample */
    *(u8 *)(a2 + 1) = v3[22];           /* channels */
    *(u32 *)(a2 + 2) = *(u32 *)(v3 + 12); /* sample rate */
    *(u32 *)(a2 + 6) = *(u32 *)(v4 + 4);  /* data size */
    *(u32 *)(a2 + 10) = (u32)(uintptr_t)(v4 + 8);
    return 0;
}

/* sub_30790: play a registered WAV. AIL playback is a platform no-op;
 * the original's "audio not initialised" path is preserved exactly. */
int sub_30790(u8 *a1, int a2, int a3, int a4) {
    (void)a2; (void)a3; (void)a4;
    if (FDPS_AT(u8, 0x69D71) == 0 || FDPS_AT(u8, 0x69D70) == 0)
        return -1;
    char v5[16] = {0};
    if (sub_305C0(a1, (int)(intptr_t)v5) != 0) return -1;
    /* AIL driver selection + playback omitted (platform layer). */
    return 0;
}

/* sub_30270 @0x30270: AIL sound-driver startup.
 * PLATFORM-PATCH: the original initialises the DOS AIL/WAV driver chain
 * (sub_3D488/sub_401BC/sub_403ED/sub_3E7D5/sub_3EA1A/sub_30540). Audio
 * playback is a documented platform no-op in this tree, so only the observable
 * flags are preserved; sub_29630 ignores the returned register block. */
int sub_30270(int a1) {
    (void)a1;
    FDPS_AT(u8, 0x69D72) = 0;  /* digital driver absent on host */
    FDPS_AT(u8, 0x69D71) = 0;  /* CD-audio driver handled by platform */
    FDPS_AT(u8, 0x69D70) = 1;  /* audio enabled flag */
    FDPS_AT(u32, 0x69D6C) = 0;
    FDPS_AT(u32, 0x69D68) = 0;
    FDPS_AT(u32, 0x69D5C) = 0;
    return 0;
}

/* sub_2A1C0: look up sound id in dword_643AC table, then play it. */
int sub_2A1C0(intptr_t a1) {
    u8 v2[4] = {0};
    int result = sub_39A60((intptr_t)FDPS_AT(u32, 0x643AC), a1, (u32 *)v2);
    if (result != 0)
        return sub_30790((u8 *)(intptr_t)result, 1, -1, -1);
    return result;
}


/* sub_3D622 @0x3D622: AIL audio shutdown/reference-count epilogue.
 * PLATFORM-PATCH: AIL and its DOS log file/vector hooks are no-ops on the
 * host (same convention as sub_30270), so the refcount and flag checks are
 * kept but no driver calls are issued.  Must not abort during game exit. */
int sub_30330(void);
int sub_3D622(void) {
    int v0 = ++FDPS_AT(i32, 0x69E6C);
    int result = 0;
    (void)v0;
    if (FDPS_AT(i32, 0x69E80) != 0 &&
        (FDPS_AT(i32, 0x69E6C) == 1 || FDPS_AT(i32, 0x69E84) != 0)) {
        result = sub_44CB2();
        if (result == 0) {
            FILE *log = (FILE *)(intptr_t)FDPS_AT(u32, 0x69E7C);
            if (log) { fclose(log); FDPS_AT(u32, 0x69E7C) = 0; }
        }
    }
    --FDPS_AT(i32, 0x69E6C);
    return result;
}
