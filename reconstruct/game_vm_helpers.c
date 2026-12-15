/* RECONSTRUCTED (verbatim) — event-VM / battle helper leaves
 * source: analysis/decomp/<EA>.c for the functions below. Game logic only;
 * pointer fields use FDPS_PTR (linear unit pool) or resu() (resource ptr). */
#include "fdps_orig.h"
#include <string.h>

static intptr_t resu(u32 v) {
    return v < FDPS_MEM_SIZE ? (intptr_t)FDPS_PTR(void, v) : (intptr_t)v;
}

/* sub_28590: reduce unit HP by item effect value */
int sub_28590(int a1, int a2) {
    int v3 = sub_18BC0(a2);
    int result = sub_2CFA0(a1);
    *(i16 *)FDPS_PTR(u8, result + 68) -= FDPS_AT(u8, v3 + 5);
    return result;
}

/* sub_13C20: count units whose byte at a3 is zero, add a4 each */
int sub_13C20(int a1, int a2, int a3, int a4) {
    int v6 = 0;
    for (int i = 0; i < a1; ++i) {
        int u = sub_2CFA0(FDPS_AT(u8, i + a2));
        if (FDPS_AT(u8, a3 + u) == 0) v6 += a4;
    }
    return v6;
}

/* sub_17730: sub_2F120 HP-bar blit with clipping */
int sub_17730(intptr_t a1, int a2, int a3, int a4) {
    int result = 936 * a3;
    intptr_t base = resu(FDPS_AT(u32, 0x643B0));
    if (a4 > 0) result = sub_2F120(base + 936 * a3, 117, a1, a2, a4, 8);
    if (a4 < 0) a4 = 0;
    if (a4 < 117)
        return sub_2F120(base + a4, 117, a4 + a1, a2, 117 - a4, 8);
    return result;
}

/* sub_28EB0: random status effect on unit */
int sub_28EB0(int a1) {
    int v2 = sub_2CFA0(a1);
    int result = v2;
    for (int i = 0; i < 3; ++i) {
        if (rand() % 100 < 20 && sub_29050(a1) == 0)
            FDPS_AT(u8, i + v2 + 37) = rand() % 2 + 2;
        result = i;
    }
    return result;
}

/* sub_19230: sub_2F120 MP/exp bar blit */
int sub_19230(intptr_t a1, int a2, int a3, int a4) {
    int result = 625 * a3;
    intptr_t v5 = resu(FDPS_AT(u32, 0x64000)) + 625 * a3;
    if (a4 < 0) a4 = 0;
    if (a3 < 2) {
        v5 += 125 - a4; result = 125 - a4; a1 += 125 - a4;
    }
    if (a4 <= 125) return sub_2F120(v5, 125, a1, a2, a4, 5);
    return result;
}

/* sub_274B0: collect status bytes of adjacent fallen units */
int sub_274B0(int a1) {
    int v3 = 0;
    for (int i = 0; i < FDPS_AT(i32, 0x60150); ++i) {
        intptr_t v4 = sub_2CFA0(i);
        u8 *u = FDPS_PTR(u8, v4);
        if ((u[5] & 1) == 0 && *(i16 *)(u + 64) <= 0
            && u[49] >= 2 && u[49] <= 5)
            memmove(FDPS_PTR(void, a1 + 3 * v3++), u + 49, 3);
    }
    return v3;
}

/* sub_27570: heal amount with random bonus, clamped to max HP */
int sub_27570(int a1, int a2) {
    intptr_t v3 = sub_2CFA0(a1);
    int v4 = FDPS_AT(u16, v3 + 68);
    int v6 = FDPS_AT(u16, v3 + 70);
    int v7 = 9 * a2 / 10;
    int v8 = a2 * (rand() % (v7 != 0 ? v7 : 1)) / 1000;
    int v5 = v7 + v4 + v8;
    if (v5 > v6) v5 = v6;
    FDPS_AT(i16, v3 + 68) = (i16)v5;
    return v8 + v7;
}

/* sub_125C0: check if target tile is reachable adjacent (terrain check) */
int sub_125C0(int a1, int a2, int a3) {
    u8 *v7 = FDPS_PTR(u8, sub_2CFA0(a1));
    if (v7[38] != 0) return -1;
    int v4 = abs(a2 - (int)*v7);
    if (abs(a3 - (int)v7[1]) + v4 != 1) return -1;
    int v5 = sub_25110(a1, 0);
    if (v5 == -1) return -1;
    int v6 = sub_251D0(a1, v5);
    intptr_t t = resu(FDPS_AT(u32, 0x63FE0)) + 23 * v6;
    if (*(u8 *)(t + 11) <= 1) return 1;
    return -1;
}

/* sub_28430: damage with random variance, update HP + dword_69CEC */
int sub_28430(int a1, int a2) {
    intptr_t v3 = sub_2CFA0(a1);
    int v4 = FDPS_AT(u16, v3 + 64);
    int v6 = FDPS_AT(u16, v3 + 66);
    int v7 = a2 * (rand() % (9 * a2 / 10 != 0 ? 9 * a2 / 10 : 1)) / 1000 + 9 * a2 / 10;
    int v5 = v4 - v7; if (v5 < 0) v5 = 0;
    FDPS_AT(i16, v3 + 64) = (i16)v5;
    if (FDPS_AT(u8, v3 + 6) == 0) {
        intptr_t t = resu(FDPS_AT(u32, 0x63FD8)) + 24 * (FDPS_AT(u8, v3 + 7) - 60);
        int v8 = FDPS_AT(u8, v3 + 33) * *(u8 *)(t + 9);
        if (v5 != 0 && v6 != 0) v8 = v7 * v8 / v6;
        FDPS_AT(i32, 0x69CEC) += v8;
    }
    return v7;
}

/* sub_13E10: find a map tile matching byte_69D08/word_69D06 condition */
int sub_13E10(int a1, u8 *a2) {
    int v5 = FDPS_AT(i16, FDPS_AT(u32, 0x60144));
    int v6 = FDPS_AT(i16, FDPS_AT(u32, 0x60144) + 2);
    for (int v4 = 0; v4 < v6; ++v4) {
        for (int i = 0; i < v5; ++i) {
            sub_2B790(i, v4);
            if ((FDPS_AT(u8, 0x69D08) & 0x60) == 0x20 && FDPS_AT(i16, 0x69D06) == a1) {
                *a2 = (u8)i; a2[1] = (u8)v4;
                return 0;
            }
        }
    }
    return -1;
}

/* sub_1EDE0: draw a unit sprite at screen position */
int sub_1EDE0(intptr_t a1, int a2, int a3, char a4) {
    u8 *v8 = FDPS_PTR(u8, sub_2CFA0(a2));
    int v5 = 24 * *v8 - FDPS_AT(i32, 0x69CE4) + 24;
    int v6 = 24 * v8[1] - FDPS_AT(i32, 0x69CE0) + 18;
    int result = 4 * v8[4];
    if (v6 > 0 && v6 < 216 && v5 > 0 && v5 < 336) {
        int v7 = FDPS_AT(i32, 0x69CC8) >> 2;
        if (v7 == 3) v7 = 1;
        intptr_t pool = resu(FDPS_AT(u32, 0x60138));
        intptr_t spr = pool + *(u32 *)(pool + 4 * (12 * v8[2] + 3 * v8[3] + v7));
        return sub_5664B(spr, a1 + 360 * v6 + v5, 24, 24, 360, a3, a4);
    }
    return result;
}

/* sub_1C2B0: set unit a1 facing toward unit a2 */
u8 *sub_1C2B0(int a1, int a2) {
    u8 *v3 = FDPS_PTR(u8, sub_2CFA0(a1));
    u8 *v4 = FDPS_PTR(u8, sub_2CFA0(a2));
    if (abs((int)*v3 - (int)*v4) <= abs((int)v3[1] - (int)v4[1]))
        v3[3] = (v3[1] <= v4[1]) ? 0 : 2;
    else
        v3[3] = (*v3 <= *v4) ? 3 : 1;
    return v3;
}

/* sub_27040: heal with variance + dword_69CEC update */
int sub_27040(int a1, int a2) {
    intptr_t v3 = sub_2CFA0(a1);
    int v4 = FDPS_AT(i16, v3 + 64), v6 = FDPS_AT(i16, v3 + 66);
    int v7 = 9 * a2 / 10;
    int v8 = a2 * (rand() % (v7 != 0 ? v7 : 1)) / 1000;
    int v5 = v8 + v7 + v4; if (v5 > v6) v5 = v6;
    int v9 = v5 - FDPS_AT(i16, v3 + 64);
    FDPS_AT(i16, v3 + 64) = (i16)v5;
    int v10 = FDPS_AT(u8, v3 + 33);
    u8 sprid = FDPS_AT(u8, v3 + 7);
    if (sprid >= 0x0F && sprid < 0x22) v10 += 30;
    if (sprid < 0x3C && v6 != 0) FDPS_AT(i32, 0x69CEC) += v9 * 25 * v10 / v6;
    return v8 + v7;
}

/* sub_1D5A0: compute screen label coords for a unit */
u32 *sub_1D5A0(u32 *a1, int a2) {
    u8 *v2 = FDPS_PTR(u8, sub_2CFA0(a2));
    a1[0] = 24 * *v2 - FDPS_AT(i32, 0x69CE4) + 4;
    a1[1] = 24 * v2[1] - FDPS_AT(i32, 0x69CE0);
    if (v2[3] >= 2) {
        if ((int)a1[1] + 22 < 195) a1[1] += 22; else a1[1] += 5;
        if ((int)a1[0] - 44 > 4) a1[0] -= 44; else a1[0] += 28;
    } else {
        if ((int)a1[1] - 16 > 4) a1[1] -= 16; else a1[1] += 5;
        if ((int)a1[0] + 69 < 315) a1[0] += 24; else a1[0] -= 45;
    }
    return a1;
}

/* sub_118F0: mark map tiles blocked/unblocked around unit a1 */
int sub_118F0(int a1, int a2) {
    int v4 = FDPS_AT(i16, FDPS_AT(u32, 0x60144));
    u8 *v6 = FDPS_PTR(u8, FDPS_AT(u32, 0x69CD8));
    int result = 0;
    for (int i = 0; i < FDPS_AT(i32, 0x60150); ++i) {
        result = i;
        if (i != a1 && (v6[5] & 1) == 0) {
            u8 *v5 = FDPS_PTR(u8, FDPS_AT(u32, 0x60144) + 2 * (v6[1] * v4 + *v6) + 5);
            if (a2 != 0) { if (v6[6] != 0) *v5 = 0xFF; }
            else if (v6[6] == 0) *v5 = 0xFF;
        }
        v6 += 80;
    }
    return result;
}

/* sub_1A350: 8-step SAF slide animation (EffectCtx a4) */
u32 *sub_1A350(int a1, int a2, int *a3, u32 *a4, int a5) {
    int v7 = 0;
    a4[4] = 24;
    for (int i = 1; i <= 8; ++i) {
        memset((void *)a4[0], 0, 86400);
        a4[6] = 0;
        a4[3] = 40 * i * a5 + 24; a4[5] = (u32)a1; sub_14140(a4, 0);
        a4[3] = (40 * i - 320) * a5 + 24; a4[5] = (u32)a2; sub_14140(a4, 0);
        a4[5] = (u32)a3[2]; a4[6] = (u32)a3[0]; sub_14140(a4, 0);
        sub_14540((intptr_t *)a3, 0);
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        sub_2F080((intptr_t)a4[0] + 8856, 368, 655360, 320, 320, 200);
        while (v7 == FDPS_AT(i32, 0x69D64)) ;
        v7 = FDPS_AT(i32, 0x69D64);
    }
    return (u32 *)8;
}

/* sub_2D0F0/2D210/2D320/2D430: unit step animation in 4 directions. */
static int vm_step(int a1, int dir, int axis, int sign, int camfield) {
    u8 *v4 = FDPS_PTR(u8, FDPS_AT(u32, 0x69CD8) + 80 * a1);
    intptr_t map = resu(FDPS_AT(u32, 0x69CB0));
    int i, v5, limit;
    (void)axis; (void)sign;
    v4[3] = (u8)dir;
    switch (dir) {
    case 0: /* sub_2D0F0: move down (69CCC += 4) */
        limit = 24 * *(i16 *)(map + 9);
        v5 = 24 * v4[1];
        for (i = 1; i < 7; ++i) {
            v4[4] = (u8)i;
            if (v5 - FDPS_AT(i32, 0x69CE0) > 120 && limit - 192 > FDPS_AT(i32, 0x69CE0))
                FDPS_AT(i32, 0x69CE0) += 4;
            FDPS_AT(i32, 0x69CCC) += 4;
            int k = FDPS_AT(u8, 0x70006);
            if (k != 2 && k != 3) sub_2BC40();
        }
        if (FDPS_AT(u8, 0x70006) == 2) sub_2BC40();
        ++v4[1];
        break;
    case 2: /* sub_2D210: move up (69CCC -= 4) */
        v5 = 24 * v4[1];
        for (i = 1; i < 7; ++i) {
            v4[4] = (u8)i;
            if (v5 - FDPS_AT(i32, 0x69CE0) < 48 && FDPS_AT(i32, 0x69CE0) >= 4)
                FDPS_AT(i32, 0x69CE0) -= 4;
            FDPS_AT(i32, 0x69CCC) -= 4;
            int k = FDPS_AT(u8, 0x70006);
            if (k != 2 && k != 3) sub_2BC40();
        }
        if (FDPS_AT(u8, 0x70006) == 2) sub_2BC40();
        --v4[1];
        break;
    case 1: /* sub_2D320: move left (69CD4 -= 4) */
        v5 = 24 * v4[0];
        for (i = 1; i < 7; ++i) {
            v4[4] = (u8)i;
            if (v5 - FDPS_AT(i32, 0x69CE4) < 48 && FDPS_AT(i32, 0x69CE4) >= 4)
                FDPS_AT(i32, 0x69CE4) -= 4;
            FDPS_AT(i32, 0x69CD4) -= 4;
            int k = FDPS_AT(u8, 0x70006);
            if (k != 2 && k != 3) sub_2BC40();
        }
        if (FDPS_AT(u8, 0x70006) == 2) sub_2BC40();
        --*v4;
        break;
    default: /* sub_2D430: move right (69CD4 += 4) */
        limit = 24 * *(i16 *)(map + 7);
        v5 = 24 * v4[0];
        for (i = 1; i < 7; ++i) {
            v4[4] = (u8)i;
            if (v5 - FDPS_AT(i32, 0x69CE4) > 240 && limit - 312 > FDPS_AT(i32, 0x69CE4))
                FDPS_AT(i32, 0x69CE4) += 4;
            FDPS_AT(i32, 0x69CD4) += 4;
            int k = FDPS_AT(u8, 0x70006);
            if (k != 2 && k != 3) sub_2BC40();
        }
        if (FDPS_AT(u8, 0x70006) == 2) sub_2BC40();
        ++*v4;
        break;
    }
    v4[4] = 0;
    return sub_2DDC0(FDPS_AT(i32, 0x69CD4) / 24, FDPS_AT(i32, 0x69CCC) / 24, 0);
}
int sub_2D0F0(int a1) { return vm_step(a1, 0, 1, +1, 0x69CE0); }
int sub_2D210(int a1) { return vm_step(a1, 2, 1, -1, 0x69CE0); }
int sub_2D320(int a1) { return vm_step(a1, 1, 0, -1, 0x69CE4); }
int sub_2D430(int a1) { return vm_step(a1, 3, 0, +1, 0x69CE4); }

/* sub_1F660/1F7A0/1FBD0: add unit markers to HUD arrays. Shared core. */
static int vm_add_marker(int a1, int a2, u8 mask_byte, int use_mask) {
    u8 *v2 = FDPS_PTR(u8, sub_2CFA0(a1));
    int v3 = *v2, v4 = v2[1];
    int result = FDPS_AT(i32, 0x69CE4) / 24 - 1;
    if (result < v3 && (result = FDPS_AT(i32, 0x69CE4) / 24 + 13) > v3
        && (result = FDPS_AT(i32, 0x69CE0) / 24 - 1) <= v4
        && (result = FDPS_AT(i32, 0x69CE0) / 24 + 8) >= v4) {
        result = 0;
        for (int i = 0; i < 4; ++i) {
            if (use_mask && FDPS_AT(u8, i + a2) == 0) continue;
            if (i == 1) FDPS_AT(u8, 0x64120 + FDPS_AT(i32, 0x64378) + 1) = 8;
            else FDPS_AT(u8, 0x64120 + i + FDPS_AT(i32, 0x64378)) = 6 * i + 1;
            FDPS_AT(u8, 0x641E8 + i + FDPS_AT(i32, 0x64378)) = (u8)a1;
            FDPS_AT(u8, 0x642B0 + i + FDPS_AT(i32, 0x64378)) =
                use_mask ? FDPS_AT(u8, i + a2) : *((u8 *)&mask_byte + i);
            ++result;
        }
        FDPS_AT(i32, 0x64378) += result;
        return use_mask ? result : 3;
    }
    return result;
}
int sub_1F660(int a1) { u32 m = 909522228; return vm_add_marker(a1, 0, (u8)m, 0); }
int sub_1F7A0(int a1) { u32 m = 976828471; return vm_add_marker(a1, 0, (u8)m, 0); }
int sub_1FBD0(int a1, int a2) { return vm_add_marker(a1, a2, 0, 1); }

/* sub_28F40: apply a status effect to a unit with probability */
int sub_28F40(int a1, int a2) {
    intptr_t v4 = sub_2CFA0(a2);
    int v5;
    switch (a1) {
        case 17: v5 = 39; break;
        case 18: v5 = 37; break;
        case 19: v5 = 38; break;
        default: v5 = a1 + 34; a1 = 20; break;
    }
    intptr_t item = resu(FDPS_AT(u32, 0x63FF0)) + 7 * a1;
    int v6 = *(u8 *)(item + 2);
    if (rand() % 100 < v6) {
        if (FDPS_AT(u8, v5 + v4) == 0 && (a1 > 19 || sub_29050(a2) == 0)) {
            FDPS_AT(u8, v5 + v4) = rand() % 2 + 2;
            FDPS_AT(i32, 0x69CEC) += 10 * FDPS_AT(u8, v4 + 33);
            return 1;
        }
    }
    return 0;
}

/* sub_132B0: compute AI score for a unit group by skill id a1 */
int sub_132B0(int a1, int a2, int a3) {
    int v9 = 0;
    intptr_t v7 = resu(FDPS_AT(u32, 0x63FE0)) + 23 * a1;
    int v6 = *(i16 *)(v7 + 14);
    int v14 = *(u8 *)(v7 + 13);
    if (v14 == 11) {
        for (int i = 0; i < a2; ++i) {
            intptr_t v8 = sub_2CFA0(FDPS_AT(u8, i + a3));
            int v12 = FDPS_AT(i16, v8 + 64), v13 = FDPS_AT(i16, v8 + 66);
            int v10 = (v13 / 3 < v12) ? ((v13 / 2 < v12) ? 0 : 3) : 8;
            if ((FDPS_AT(u8, v8 + 52) & 0x80) != 0) v10 *= 3;
            v9 += v10;
        }
    } else if (v14 == 30) {
        for (int j = 0; j < a2; ++j) {
            intptr_t v8 = sub_2CFA0(FDPS_AT(u8, j + a3));
            v9 += (FDPS_AT(i16, v8 + 64) <= v6) ? 18 : 8;
        }
    }
    return v9;
}

/* sub_2FEB0: additive RGB555 blend blit (10-arg variant of sub_300F0) */
int sub_2FEB0(intptr_t a1, int a2, intptr_t a3, int a4, int a5,
              int a6, intptr_t a7, intptr_t a8, int a9, int a10) {
    int v13, v14;
    if (a10 > 8) { v13 = 2304; v14 = 0; a10 = 16 - a10; }
    else { v13 = 0; v14 = 2304; }
    intptr_t v17 = (a10 << 10) + a7;
    u8 *tbl = FDPS_PTR(u8, a7); v17 = (intptr_t)tbl + (a10 << 10);
    u8 *cube = FDPS_PTR(u8, a8);
    u32 v15 = *(u32 *)(v17 + 4 * (v13 + a9));
    int result = 0;
    for (int i = 0; i < a6; ++i) {
        result = i;
        for (int j = 0; j < a5; ++j) {
            if (*(u8 *)(j + a1) != 0) {
                u32 v16 = ((*(u32 *)(v17 + 4 * (v14 + *(u8 *)(j + a1))) + v15) >> 4) & 0x0F0F0F;
                *(u8 *)(j + a3) = cube[(v16 >> 12) | (v16 & 0xFFFF)];
            }
        }
        a1 += a2; a3 += a4;
    }
    return result;
}

/* sub_26200: apply damage to a unit list */
void sub_26200(int a1, intptr_t a2, int a3) {
    for (int i = 0; i < a1; ++i) {
        int unit = *(u8 *)(a2 + i);
        int v4 = sub_28430(unit, a3);
        sub_1F4E0(v4, 0, unit);
    }
    sub_1F310();
}

/* sub_282F0: item/skill damage on target a2 with hit-rate and guard */
int sub_282F0(int a1, int a2, int a3) {
    intptr_t v4 = sub_2CFA0(a2);
    intptr_t item = resu(FDPS_AT(u32, 0x63FF0)) + 7 * a1;
    int v8 = *(u8 *)(resu(FDPS_AT(u32, 0x63FE0)) + 23 * (FDPS_AT(u8, v4 + 32) + 1) + 9);
    i16 *v5 = (i16 *)res_p((u32)sub_18BC0(a3));
    int v9 = *v5;
    int v6;
    if (v9 < 0) {
        v6 = -v9 * FDPS_AT(i16, sub_2CFA0(a1) + 72) / 100 - FDPS_AT(i16, v4 + 74);
        if (v6 < 0) v6 = 0;
    } else v6 = v8 * v9 / 100;
    int v7 = *(u8 *)((intptr_t)v5 + 2);
    if (rand() % 100 >= v7) return 0;
    if ((a3 == 10 || a3 == 11) && sub_12550(a2)) return 0;
    return sub_28430(a2, v6);
}

/* sub_1F8E0: 8-frame unit animation montage */
void sub_1F8E0(int a1, intptr_t a2, int a3) {
    int v5 = 0;
    int v8 = a3 << 8;
    for (int i = 0; i < 8; ++i) {
        u8 *v3 = (u8 *)malloc(86400);
        sub_2BCF0((intptr_t)v3);
        char v7 = ((i / 2) & 1) ? 3 : 0;
        for (int j = 0; j < a1; ++j)
            sub_1EDE0((intptr_t)v3, *(u8 *)(a2 + j), v8, v7);
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        sub_2F080((intptr_t)v3 + 8664, 360, 656644, 320, 312, 192);
        while (v5 == FDPS_AT(i32, 0x69D64)) ;
        v5 = FDPS_AT(i32, 0x69D64);
        free(v3);
    }
}

/* sub_120D0: drain HP by 20% with a rest animation */
int sub_120D0(int a1) {
    intptr_t v2 = sub_2CFA0(a1);
    int v4 = FDPS_AT(i16, v2 + 64), v6 = FDPS_AT(i16, v2 + 66);
    if (v4 == v6 || FDPS_AT(u8, v2 + 37) || FDPS_AT(u8, v2 + 38)) return 0;
    FDPS_AT(i32, 0x69CD0) = 0;
    sub_2D7E0(a1);
    u8 *v3 = (u8 *)malloc(86400);
    sub_2BCF0((intptr_t)v3);
    sub_1EDE0((intptr_t)v3, a1, 65280, 3);
    while ((fdps_platform_inp(986) & 8) == 0) ;
    while ((fdps_platform_inp(986) & 8) != 0) ;
    sub_2F080((intptr_t)v3 + 8664, 360, 656644, 320, 312, 192);
    sub_2A1C0(0x100);  /* aRestWav id resolved at link */
    j___delay(40);
    free(v3);
    int v5 = v6 / 5 + v4; if (v5 > v6) v5 = v6;
    FDPS_AT(i16, v2 + 64) = (i16)v5;
    FDPS_AT(i32, 0x69CD0) = 1;
    return 1;
}

/* sub_2D060: dispatch step animation by direction bytes */
int sub_2D060(int a1, intptr_t a2, int a3) {
    int result = 0;
    for (int i = 0; i < a3; ++i) {
        result = i;
        int v5 = *(u8 *)(intptr_t)(a2 + i);
        if (v5 != 0) {
            if (v5 == 1) sub_2D320(a1);
            else if (v5 == 2) sub_2D210(a1);
            else sub_2D430(a1);
        } else sub_2D0F0(a1);
    }
    return result;
}

/* sub_192F0: draw HP/MP bars for a unit in a panel */
int sub_192F0(int a1, int a2, int a3) {
    intptr_t v8 = sub_2CFA0(a3);
    int v10 = FDPS_AT(i16, v8 + 64), v11 = FDPS_AT(i16, v8 + 66);
    int v12 = FDPS_AT(i16, v8 + 68), v13 = FDPS_AT(i16, v8 + 70);
    int v9, v14, v3;
    if (FDPS_AT(u8, v8 + 6) != 0) { v9 = 0; v14 = 1; v3 = 32 * a2 + 195; }
    else { v9 = 2; v14 = 19; v3 = 199 * a2 + 30; }
    intptr_t v15 = v3 + a1;
    intptr_t base = resu(FDPS_AT(u32, 0x64004));
    sub_2D930(base, v9, v15, a2, 0, 0, 0, 0);
    sub_2D930(base, v9 + 1, v15, a2, 0, 10, 0, 0);
    intptr_t v7 = v15 + 2 * a2 + v14;
    sub_19230(v7, a2, v9, v11 > 0 ? (v11 + 125 * v10 - 1) / v11 : 0);
    intptr_t v6 = v15 + 12 * a2 + v14;
    return sub_19230(v6, a2, v9 + 1, v13 > 0 ? (v13 + 125 * v12 - 1) / v13 : 0);
}

/* sub_25AF0: unit skill/item selection menu loop */
int sub_25AF0(int a1, int a2, intptr_t a3, intptr_t a4, u32 *a5) {
    intptr_t v10 = sub_2CFA0(a1);
    int v9 = FDPS_AT(u8, v10 + 2);
    int v7 = 0;
    for (int i = 0; i < 8; ++i)
        if ((FDPS_AT(u8, v10 + 2 * i + 10) & 0x80) == 0) ++v7;
    int v6;
    for (;;) {
        sub_2F080(a4, 151, a3 + 15192, 320, 151, 149);
        sub_24E70(a1, *a5, a3 + 15192, 320);
        v6 = sub_170B0(0, a3, v9, 0);
        if (v6 == 72) { sub_2A1C0(0); if (*a5 != 0) --*a5; else *a5 = v7 - 1; continue; }
        if (v6 == 80) { sub_2A1C0(0); if (v7 - 1 == *a5) *a5 = 0; else ++*a5; continue; }
        if (v6 == 28 || v6 == 57) {
            if (a2 == 0) return 1;
            if (*(u8 *)(resu(FDPS_AT(u32, 0x63FE0)) + 23 * FDPS_AT(u8, v10 + 2 * *a5 + 11) + 13) != 0)
                return 1;
            continue;
        }
        if (v6 == 1 || v6 == 83) break;
    }
    return -1;
}

/* sub_170B0: animated menu cursor loop; returns the key pressed. */
int sub_170B0(int a1, intptr_t a2, int a3, char a4) {
    (void)a1;
    u32 v5[15];
    memcpy(v5, FDPS_PTR(void, 0x14808), sizeof v5);
    int v6 = -1, v11 = 170, v13;
    if (a4 != 0 && rand() % 200 == 0) v6 = 0;
    for (;;) {
        v13 = sub_178E0();
        if (v13 <= 127) break;
        if (FDPS_AT(i32, 0x69D64) == FDPS_AT(i32, 0x63FC0)) continue;
        sub_15BD0();
        u8 *v12 = (u8 *)malloc(86400);
        u8 *v7 = (u8 *)calloc(64000, 1);
        if (FDPS_AT(u8, 0x60070) != 0)
            sub_2F080(656644, 320, (intptr_t)v12 + 8664, 360, 312, 192);
        else sub_2BCF0((intptr_t)v12);
        sub_2F080((intptr_t)v12 + 8664, 360, (intptr_t)v7 + 1284, 320, 312, 192);
        free(v12);
        int v10 = FDPS_AT(i32, 0x63FC0) % 16 >> 2;
        if (v10 == 3) v10 = 1;
        u8 *v8 = (u8 *)malloc(576);
        sub_2D930((intptr_t)FDPS_AT(u32, 0x643E0), 3, (intptr_t)v8, 24, 0, 0, 0, 0);
        if (v10 < 0) v10 = 0;
        if (FDPS_AT(u8, 0x60070) != 0) a3 = FDPS_AT(i32, 0x63FB0);
        intptr_t pool = resu(FDPS_AT(u32, 0x60138));
        intptr_t v9 = pool + *(u32 *)(pool + 48 * a3 + 4 * v10);
        if (v6 == -1) sub_5664B(v9, (intptr_t)v8, 24, 24, 24, 0, 0);
        sub_2F080((intptr_t)v8, 24, a2 + 3361, 320, 24, 24);
        sub_2F080(a2 + 15, 320, (intptr_t)v7 + 15, 320, 291, 200);
        if (v6 == -1 || v6 >= 15) {
            if (v6 == -1 || v6 >= 25) {
                if (v6 == -1 || v6 >= 35) {
                    if (v6 == -1 || v6 >= 45) {
                        if (v6 != -1) {
                            if (v11 <= 10) v6 = -1;
                            else {
                                sub_5664B(pool + *(u32 *)(pool + 48 * a3 + 4 * v10 + 24),
                                          (intptr_t)v7 + 320 * v11 + 161, 24, 24, 320, 0, 0);
                                v11 -= 4;
                            }
                        }
                    } else {
                        sub_5664B(pool + *(u32 *)(pool + 48 * a3 + 4 * v10 + 12),
                                  (intptr_t)v7 + 54561, 24, 24, 320, 0, 0);
                        ++v6;
                    }
                } else {
                    sub_5664B(pool + *(u32 *)(pool + 48 * a3 + 4 * v10 + 36),
                              (intptr_t)v7 + 54561, 24, 24, 320, 0, 0);
                    ++v6;
                }
            } else {
                sub_5664B(v9, (intptr_t)v7 + 54561, 24, 24, 320, 0, 8);
                ++v6;
            }
        } else {
            sub_5664B(v9, (intptr_t)v7 + 320 * v5[v6++] + 161, 24, 24, 320, 0, 8);
        }
        if (FDPS_AT(u8, 0x60070) != 0)
            sub_2F080((intptr_t)v7 + 1284, 320, 656644, 320, 312, 192);
        else memmove(FDPS_PTR(void, 0xA0000), v7, 64000);
        free(v7); free(v8);
        FDPS_AT(i32, 0x63FC0) = FDPS_AT(i32, 0x69D64);
    }
    return v13;
}

/* sub_13040: AI target selection — score reachable tiles with sub_132B0 */
int sub_13040(int a1, int a2) {
    FDPS_AT(i32, 0x63F8C) = 0;
    u8 *v6 = FDPS_PTR(u8, sub_2CFA0(a1));
    int v18 = *v6, v19 = v6[1];
    u8 *v7 = (u8 *)malloc(400);
    int v16 = sub_25210(a1);
    if (v16 == 0) { free(v7); return 0; }
    for (int i = 0; i < v16; ++i) {
        int v9 = v6[2 * i + 11];
        u8 *v4 = (u8 *)res_p((u32)sub_18B30(v9));
        u8 v22 = 0, v23 = v4[16];
        if (v23 > 0x0F) { v23 = 1; v22 = 1; }
        if (v4[13] == 0) continue;
        sub_11E50(v18, v19, 0, v23, v22, 0);
        int v10 = sub_11DA0((intptr_t)v7);
        sub_10B20();
        for (int j = 0; j < v10; ++j) {
            int v12 = v7[2 * j], v13 = v7[2 * j + 1];
            int v14 = (a2 != 0) ? v4[17] : (v4[17] == 0);
            v23 = v4[16];
            int v15 = (v23 <= 15)
                ? sub_11E50(v12, v13, (intptr_t)v7, v4[18], 0, v14)
                : sub_13670(v12, v13, (intptr_t)v7, v18, v19, v23 - 16, v14);
            sub_10B20();
            if (v15 != 0) {
                int v8 = sub_132B0(v9, v15, (int)(intptr_t)v7);
                if (v8 > FDPS_AT(i32, 0x63F8C)) {
                    FDPS_AT(i32, 0x63F8C) = v8;
                    FDPS_AT(i32, 0x63F98) = v12;
                    FDPS_AT(i32, 0x63F94) = v13;
                    FDPS_AT(i32, 0x63F7C) = i;
                }
            }
        }
    }
    free(v7);
    return 0;
}

/* sub_162F0: draw full unit status panel into scratch a2 */
int sub_162F0(int a1, intptr_t a2) {
    if (FDPS_AT(u8, 0x60070) != 0) FDPS_AT(i32, 0x63FB0) = a1;
    u8 *v6 = FDPS_PTR(u8, sub_2CFA0(a1));
    int v7 = *(i16 *)(v6+64), v8 = *(i16 *)(v6+66);
    int v9 = *(i16 *)(v6+68), v10 = *(i16 *)(v6+70);
    int v11 = v6[33];
    int v13 = *(i16 *)(v6+72), v14 = *(i16 *)(v6+74);
    int v16 = *(i16 *)(v6+76), v15 = *(i16 *)(v6+78);
    int v18 = *(i16 *)(v6+62), v17 = v6[59];
    int v20 = v6[8], v19 = v6[7];
    int v21 = v6[32], v22 = v6[31];
    int v12 = v6[60]; if (v12 == 255) v12 = 1000;
    intptr_t pool = resu(FDPS_AT(u32, 0x60138));
    int spr = (FDPS_AT(u8,0x60070) != 0)
        ? *(u32 *)(pool + 48 * a1)
        : *(u32 *)(pool + 48 * v6[2]);
    sub_5664B(pool + spr, a2 + 3361, 24, 24, 320, 0, 0);
    if (v7 != v8) FDPS_AT(i32, 0x6000C) = 3;
    sub_17520(a2 + 39128, 320, v7, 4, 0);
    FDPS_AT(i32, 0x6000C) = 0;
    sub_17520(a2 + 39157, 320, v8, 4, 0);
    if (v9 != v10) FDPS_AT(i32, 0x6000C) = 3;
    sub_17520(a2 + 45208, 320, v9, 4, 0);
    FDPS_AT(i32, 0x6000C) = 0;
    sub_17520(a2 + 45237, 320, v10, 4, 0);
    sub_17520(a2 + 49662, 320, v11, 2, 0);
    sub_17520(a2 + 52536, 320, v12, 3, 0);
    sub_17520(a2 + 49718, 320, v17, 2, 0);
    sub_17730(a2 + 37782, 320, 1, v8 > 0 ? (v8 + 117 * v7 - 1) / v8 : 0);
    sub_17730(a2 + 43862, 320, 2, v10 > 0 ? (v10 + 117 * v9 - 1) / v10 : 0);
    FDPS_AT(i32, 0x6000C) = v6[36] != 0;
    sub_17520(a2 + 58296, 320, v16, 3, 0);
    sub_17520(a2 + 55416, 320, v15, 3, 0);
    sub_17520(a2 + 52592, 320, v18, 3, 0);
    FDPS_AT(i32, 0x6000C) = v6[34] != 0;
    sub_17520(a2 + 55472, 320, v13, 3, 0);
    FDPS_AT(i32, 0x6000C) = v6[35] != 0;
    sub_17520(a2 + 58352, 320, v14, 3, 0);
    FDPS_AT(i32, 0x6000C) = 0;
    sub_177C0(a2 + 1299, 320, v19);
    sub_1FF30(FDPS_AT(i32, 0x643D0), v20 + 1, a2 + 1801, 320, 208, 0, 109);
    sub_1FF30(FDPS_AT(i32, 0x643D0), v21 + 161, a2 + 7552, 320, 208, 0, 109);
    return sub_1FF30(FDPS_AT(i32, 0x643D0), v22 + 151, a2 + 7623, 320, 208, 0, 109);
}

/* sub_13920: AI spell/target score by skill id */
int sub_13920(int a1, int a2, int a3) {
    int v15 = 0;
    intptr_t v5 = resu(FDPS_AT(u32, 0x63FF0)) + 7 * a1;
    int v14 = *(i16 *)v5;
    if ((a1 >= 14 && a1 <= 16) || a1 == 33) {
        for (int i = 0; i < a2; ++i) {
            intptr_t v6 = sub_2CFA0(FDPS_AT(u8, i + a3));
            int v18 = FDPS_AT(u16, v6+64), v19 = FDPS_AT(u16, v6+66);
            int v16 = (v19/3 <= v18) ? ((v19/2 <= v18) ? 0 : 3) : 8;
            if ((FDPS_AT(u8, v6+52) & 1) != 0) v16 *= 2;
            v15 += v16;
        }
    } else switch (a1) {
        case 17:
            for (int j = 0; j < a2; ++j) {
                int unit = FDPS_AT(u8, j + a3);
                if (sub_27810(unit, 0) && FDPS_AT(u8, sub_2CFA0(unit) + 39) == 0) v15 += 6;
            }
            break;
        case 18: return sub_13C20(a2, a3, 37, 10);
        case 19: return sub_13C20(a2, a3, 38, 10);
        case 20:
            sub_13C20(a2, a3, 34, 4); sub_13C20(a2, a3, 35, 4);
            return sub_13C20(a2, a3, 36, 4);
        case 24:
            for (int k = 0; k < a2; ++k) {
                u8 *v8 = FDPS_PTR(u8, sub_2CFA0(FDPS_AT(u8, k + a3)));
                if (v8[37] || v8[38] || v8[39]) v15 += 6;
            }
            break;
        default:
            for (int m = 0; m < a2; ++m) {
                int unit = FDPS_AT(u8, m + a3);
                if ((a1 != 11 && a1 != 10) || !sub_12550(unit)) {
                    intptr_t v9 = sub_2CFA0(unit);
                    int v17 = FDPS_AT(i16, v9+64) >= v14 ? 8 : 24;
                    if (FDPS_AT(u8, v9+8) == 0) v17 = (int)(v17 * 1.5);
                    v15 += v17;
                }
            }
            break;
    }
    return v15;
}

/* sub_12230: AI target selection with attack-type scoring */
int sub_12230(int a1, int a2) {
    u8 *v9 = FDPS_PTR(u8, sub_2CFA0(a1));
    int v28 = FDPS_AT(i16, sub_2CFA0(a1) + 72), v29 = FDPS_AT(i16, sub_2CFA0(a1) + 74);
    FDPS_AT(i32, 0x63F78) = 0;
    int v15 = sub_25110(a1, 0);
    if (v15 == -1) return 0;
    int v11 = sub_251D0(a1, v15);
    intptr_t v6 = resu(FDPS_AT(u32, 0x63FE0)) + 23 * v11;
    int v16 = *(u8 *)(v6 + 11), v17 = *(u8 *)(v6 + 12);
    int v12 = v9[59], v13 = *v9, v14 = v9[1];
    intptr_t v3 = resu(FDPS_AT(u32, 0x63FF0)) + 7 * (v9[32] + 1);
    u8 *v4 = (u8 *)malloc(100);
    u8 *v5 = (u8 *)malloc(6400);
    sub_10B90(a2);
    sub_10DE0((u8 *)v3, v13, v14, v12);
    sub_118F0(a1, a2);
    int v10 = sub_11DA0((intptr_t)v5);
    sub_10B20();
    u8 *v7 = (u8 *)malloc(100);
    int v23 = 0;
    for (int i = 0; i < v10; ++i) {
        int v19 = v5[2*i], v20 = v5[2*i+1];
        int v21 = sub_11E50(v19, v20, (intptr_t)v7, v17, v16, a2 == 0);
        sub_10B20();
        for (int j = 0; j < v21; ++j) {
            int v25 = v7[j];
            intptr_t v8 = sub_2CFA0(v25);
            int v27 = FDPS_AT(i16, v8+72);
            int v24 = v28 - FDPS_AT(i16, v8+74);
            int v26 = (v24 <= 2) ? 0 : 8;
            if (FDPS_AT(i16, v8+64) < v24) { v24 *= 2; v26 = 18; }
            if (sub_125C0(v25, v19, v20) == 1) v24 += v29 - v27;
            if (FDPS_AT(u8, v8+8) == 0) v24 = 3 * v24 / 2;
            if (v26 > FDPS_AT(i32, 0x63F78) || (v26 == FDPS_AT(i32, 0x63F78) && v24 > v23)) {
                v23 = v24;
                FDPS_AT(i32, 0x63F80) = v19; FDPS_AT(i32, 0x63F84) = v20;
                FDPS_AT(i32, 0x63F74) = v25; FDPS_AT(i32, 0x63F78) = v26;
            }
        }
    }
    free(v7); free(v4); free(v5);
    return 0;
}

/* sub_1CAD0: draw a framed status bar with optional blend mode */
int sub_1CAD0(int a1, int a2, int a3, int a4, int a5, int a6) {
    intptr_t v7 = 258 * a3 + resu(FDPS_AT(u32, 0x643A4));
    if (a4 < 0) a4 = 0;
    if (a5 == 1) {
        sub_300F0(v7, 43, a1, a2, a1, a2, 2, 6, 0x653F0, 0x643F0, a6);
        if (a4 > 0) sub_300F0(v7+2, 43, a1+2, a2, a1+2, a2, a4, 6, 0x653F0, 0x643F0, a6);
        sub_300F0(a4 + resu(FDPS_AT(u32, 0x643A4)) + 2, 43, a4+a1+2, a2, a4+a1+2, a2,
                  41-a4, 6, 0x653F0, 0x643F0, a6);
        return sub_300F0(v7+41, 43, a1+41, a2, a1+41, a2, 2, 6, 0x653F0, 0x643F0, a6);
    } else if (a5 != 0) {
        sub_2FEB0(v7, 43, a1, a2, 2, 6, 0x653F0, 0x643F0, a5, a6);
        if (a4 > 0) sub_2FEB0(v7+2, 43, a1+2, a2, a4, 6, 0x653F0, 0x643F0, a5, a6);
        sub_2FEB0(a4 + resu(FDPS_AT(u32, 0x643A4)) + 2, 43, a4+a1+2, a2, 41-a4, 6,
                  0x653F0, 0x643F0, a5, a6);
        return sub_2FEB0(v7+41, 43, a1+41, a2, 2, 6, 0x653F0, 0x643F0, a5, a6);
    }
    sub_2F120(v7, 43, a1, a2, 2, 6);
    if (a4 > 0) sub_2F120(v7+2, 43, a1+2, a2, a4, 6);
    sub_2F120(a4 + resu(FDPS_AT(u32, 0x643A4)) + 2, 43, a4+a1+2, a2, 41-a4, 6);
    return sub_2F120(v7+41, 43, a1+41, a2, 2, 6);
}

/* sub_26FA0: poison/status animation on unit list */
void sub_26FA0(int a1, intptr_t a2, int a3) {
    sub_26DD0(a1, a2, "POSION.SAF");
    sub_1F8E0(a1, a2, 255);
    for (int i = 0; i < a1; ++i) {
        int unit = *(u8 *)(a2 + i);
        int v4 = sub_27040(unit, a3);
        sub_1F4E0(v4, 39, unit);
    }
    sub_1F310();
}

/* sub_168D0: slide-out menu animation then clear screen */
char sub_168D0(intptr_t a1, intptr_t a2) {
    sub_2A1C0(0);
    u8 *v3 = (u8 *)malloc(86400);
    if (FDPS_AT(u8, 0x60070) != 0) {
        sub_2F080(resu(FDPS_AT(u32, 0x63FB4)) + 1284, 320, (intptr_t)v3+8664, 360, 312, 192);
        memmove((void *)(intptr_t)a2, FDPS_PTR(void, FDPS_AT(u32, 0x63FB4)), 64000);
    } else {
        sub_2BCF0((intptr_t)v3);
        memset((void *)(intptr_t)a2, 0, 64000);
        sub_2F080((intptr_t)v3+8664, 360, (intptr_t)a2+1284, 320, 312, 192);
    }
    for (int i = 5; i >= 0; --i) sub_16E70(a2, a1, i);
    if (FDPS_AT(u8, 0x60070) != 0)
        memmove(FDPS_PTR(void, 0xA0000), FDPS_PTR(void, FDPS_AT(u32, 0x63FB4)), 64000);
    else {
        sub_2BC40();
        memset(FDPS_PTR(void, 0xA0000), 0, 1280);
        memset(FDPS_PTR(void, 0xAFA00), 0, 1280);
        for (int j = 0; j < 320; ++j) {
            memset(FDPS_PTR(void, 0xA0000 + 320*j), 0, 4);
            memset(FDPS_PTR(void, 0xA0000 + 320*j + 316), 0, 4);
        }
    }
    free(v3);
    FDPS_AT(u8, 0x60159) = FDPS_AT(u8, 0x63FB8);
    return (char)FDPS_AT(u8, 0x63FB8);
}

/* sub_285E0: MAG11.SAF magic effect with 31-step fade */
int sub_285E0(void) {
    intptr_t v8 = sub_2A110("MISC.VFS", "MAG11.SAF");
    u32 v6[3] = { 0x653F0, 0, 0x643F0 };
    u32 v2[6] = {0};
    v2[0] = (u32)(uintptr_t)fdps_malloc32(86400);
    v2[1] = 368; v2[2] = 248; v2[3] = 24; v2[4] = 24; v2[5] = (u32)v8;
    u32 v7[3] = {0, 0, (u32)v8};
    sub_14540((intptr_t *)v7, 1);
    u8 *v10 = (u8 *)malloc(64000);
    memmove(v10, FDPS_PTR(void, 0xA0000), 64000);
    int v12 = 0;
    for (int i = 31; i > 0; --i) {
        v6[1] = (u32)(i / 2);
        sub_2F080((intptr_t)v10, 320, (intptr_t)v2[0]+8664, 368, 320, 200);
        sub_14140(v2, 0);
        sub_14540((intptr_t *)v7, 0);
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        sub_2F080((intptr_t)v2[0]+8664, 368, 655360, 320, 320, 200);
        while (v12 == FDPS_AT(i32, 0x69D64)) ;
        v12 = FDPS_AT(i32, 0x69D64);
    }
    free(v10);
    int v11 = 0;
    while (v11 == 0) {
        memset((void *)v2[0], 0, 86400);
        sub_14140(v2, 0);
        v11 = sub_14540((intptr_t *)v7, 0);
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        sub_2F080((intptr_t)v2[0]+8664, 368, 655360, 320, 320, 200);
        while (v12 == FDPS_AT(i32, 0x69D64)) ;
        v12 = FDPS_AT(i32, 0x69D64);
    }
    free((void *)v8); free((void *)v2[0]);
    sub_22F10((u8 *)PTR_LOAD(0x643CC), 0, 255, 63, 63, 63);
    memset(FDPS_PTR(void, 0xA0000), 0, 64000);
    int result = 0;
    for (int i = 5; i >= 0; --i) {
        sub_22F10((u8 *)PTR_LOAD(0x643CC), 0, 255, 10*i, 10*i, 10*i);
        sub_2BC40(); result = i;
    }
    return result;
}

/* sub_10760: respawn special enemies at nearest valid tile */
int sub_10760(void) {
    int result = 0;
    for (int i = 0; i < FDPS_AT(i32, 0x60150); ++i) {
        result = i;
        intptr_t v14 = sub_2CFA0(i);
        u8 spr = FDPS_AT(u8, v14 + 7);
        if ((spr == 85 || spr == 106) && sub_109B0(i) != 0) {
            sub_10B20(); sub_10B90(0); sub_10B90(1);
            int v4 = FDPS_AT(i16, FDPS_AT(u32, 0x60144));
            int v5 = FDPS_AT(i16, FDPS_AT(u32, 0x60144) + 2);
            int v8 = (spr == 85) ? 5 : 15, v9 = (spr == 85) ? 12 : 13;
            int v12 = 255; char v10 = 0, v11 = 0;
            for (int j = 0; j < v5; ++j) for (int k = 0; k < v4; ++k) {
                if ((FDPS_AT(u8, FDPS_AT(u32, 0x60144) + 2*(k+v4*j)+4) & 0x40) == 0) {
                    int v1 = abs(k - v8);
                    if (v1 + abs(j - v9) <= v12) {
                        sub_2B790(k, j);
                        if ((u8)FDPS_AT(u8, 0x69D09) < 5) {
                            v12 = abs(j - v9) + v1; v10 = (char)k; v11 = (char)j;
                        }
                    }
                }
            }
            FDPS_AT(u8, v14) = (u8)v10; FDPS_AT(u8, v14+1) = (u8)v11;
            sub_2D7E0(i);
            for (int m = 64; m >= 0; --m) {
                sub_22F10((u8 *)PTR_LOAD(0x643CC), 0, 255, m, m, m);
                j___delay(4);
            }
            u8 v15[4] = {(u8)i,0,0,0};
            sub_26DD0(1, (intptr_t)v15, "POISON.SAF");
            FDPS_AT(u8, v14+5) = 0;
            FDPS_AT(i16, v14+64) = FDPS_AT(i16, v14+66);
            sub_10B20();
        }
    }
    return result;
}

/* sub_194C0: 9-frame sliding panel transition with two status panels */
int sub_194C0(int a1, int a2, int a3, int *a4, int *a5, int a6) {
    u32 v7[3] = {(u32)(uintptr_t)fdps_malloc32(86400), 368, 248};
    int v16 = 0, v17 = sub_2CFA0(a1);
    int v15 = (FDPS_AT(u8, v17+6) != 0) ? 15 : -15;
    for (int i = 8; i >= 0; --i) {
        memset((void *)v7[0], 0, 86400);
        int v10 = a6, v11 = 0, v8 = 24, v9 = 20*i + 24;
        sub_14140(v7, 0);
        if (a3 == 0) {
            sub_14540((intptr_t *)a5, 0);
            v9 = 24; v10 = a5[2]; v11 = *a5;
            sub_14140(v7, 0);
            sub_192F0((int)v7[0], 368, a2);
        }
        sub_14540((intptr_t *)a4, 0);
        v10 = a4[2]; v11 = *a4; v8 = v15*i + 24;
        sub_14140(v7, 0);
        sub_192F0((int)v7[0], 368, a1);
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        sub_2F080((intptr_t)v7[0]+8856, 368, 655360, 320, 320, 200);
        while (v16 == FDPS_AT(i32, 0x69D64)) ;
        v16 = FDPS_AT(i32, 0x69D64);
    }
    free((void *)v7[0]);
    return 0;
}

/* sub_13420: AI target selection by spell id (companion of sub_13040) */
int sub_13420(int a1, int a2) {
    FDPS_AT(i32, 0x63F88) = 0;
    intptr_t v7 = resu(FDPS_AT(u32, 0x63FF0));
    u8 *v8 = FDPS_PTR(u8, sub_2CFA0(a1));
    int v11 = *v8, v12 = v8[1];
    int v20 = FDPS_AT(i16, sub_2CFA0(a1) + 68);
    u8 v4[20] = {0};
    int v9 = sub_27810(a1, (intptr_t)v4);
    if (v9 == 0 || v8[39] != 0) return 0;
    u8 *v5 = (u8 *)malloc(400);
    int v21 = 0;
    for (int i = 0; i < v9; ++i) {
        u8 *v6 = (u8 *)res_p((u32)sub_18BC0(v4[i]));
        if (v6[5] <= v20) {
            sub_10DE0((u8 *)v7, v11, v12, v6[3]);
            int v13 = sub_11DA0((intptr_t)v5);
            sub_10B20();
            for (int j = 0; j < v13; ++j) {
                int v15 = v5[2*j], v16 = v5[2*j+1];
                int v17 = (a2 != 0) ? v6[6] : (v6[6] == 0);
                int v18 = sub_11E50(v15, v16, (intptr_t)v5, v6[4], 0, v17);
                sub_10B20();
                if (v18 != 0) {
                    int v19 = sub_13920(v4[i], v18, (int)(intptr_t)v5);
                    if (v19 > FDPS_AT(i32, 0x63F88) ||
                        (v19 == FDPS_AT(i32, 0x63F88) && *(i16 *)(intptr_t)v6 > v21)) {
                        FDPS_AT(i32, 0x63F88) = v19;
                        FDPS_AT(i32, 0x63F9C) = v15; FDPS_AT(i32, 0x63FA0) = v16;
                        FDPS_AT(i32, 0x63F90) = v4[i];
                        v21 = *(i16 *)(intptr_t)v6;
                    }
                }
            }
        }
    }
    free(v5);
    return 0;
}

/* sub_1EF10: melee battle animation between two units */
int sub_1EF10(int a1, int a2) {
    u32 v3[6] = {0}, v8[2] = {0}, v9[2] = {0};
    int v14 = 0;
    sub_1D5A0(v8, a2);
    if (sub_137E0(a1, a2) == 1) sub_1D5A0(v9, a1); else v9[0] = 0xFFFFFFFF;
    u8 *v10 = FDPS_PTR(u8, sub_2CFA0(a1));
    int v15 = FDPS_AT(i16, sub_2CFA0(a1) + 64), v16 = FDPS_AT(i16, sub_2CFA0(a1) + 66);
    int v19 = (FDPS_AT(u8, sub_2CFA0(a1) + 6) != 0) ? 1 : 2;
    u8 *u2 = FDPS_PTR(u8, sub_2CFA0(a2));
    int v17 = FDPS_AT(i16, sub_2CFA0(a2) + 64), v18 = FDPS_AT(i16, sub_2CFA0(a2) + 66);
    int v20 = (FDPS_AT(u8, sub_2CFA0(a2) + 6) != 0) ? 1 : 2;
    v3[3] = 24 * *u2 - FDPS_AT(i32, 0x69CE4);
    v3[4] = 24 * u2[1] - FDPS_AT(i32, 0x69CE0) - 6;
    v3[0] = (u32)(uintptr_t)fdps_malloc32(86400);
    v3[1] = 360; v3[2] = 240;
    int v21 = 0;
    intptr_t saf = sub_39A60((intptr_t)FDPS_AT(u32, 0x643BC), (intptr_t)"EASYANI.SAF", (u32 *)&v21);
    v21 = sub_144D0(saf);
    int v11 = (int)v9[0] + v3[0] + 360 * ((int)v9[1] + 24) + 24;
    int v12 = (int)v8[0] + v3[0] + 360 * ((int)v8[1] + 24) + 24;
    for (int i = 0; i < v21; ++i) {
        sub_2BCF0((intptr_t)v3[0]);
        if ((int)v9[0] != -1)
            sub_1CAD0(v11, 360, v19, v16 > 0 ? (v16 + 41 * v15 - 1) / v16 : 0, 0, 15);
        sub_1CAD0(v12, 360, v20, v18 > 0 ? (v18 + 41 * v17 - 1) / v18 : 0, 0, 15);
        sub_14140(v3, 1);
        while ((fdps_platform_inp(986) & 8) == 0) ;
        while ((fdps_platform_inp(986) & 8) != 0) ;
        sub_2F080((intptr_t)v3[0] + 8664, 360, 656644, 320, 312, 192);
        while (v14 == FDPS_AT(i32, 0x69D64)) ;
        v14 = FDPS_AT(i32, 0x69D64);
    }
    free((void *)v3[0]);
    return 0;
}

/* sub_1CD90: 3-phase status-bar battle animation */
int *sub_1CD90(int a1, int a2) {
    sub_1D5A0(&FDPS_AT(u32, 0x64014), a2);
    if (sub_137E0(a1, a2) == 1) sub_1D5A0(&FDPS_AT(u32, 0x6401C), a1);
    else FDPS_AT(u32, 0x6401C) = 0xFFFFFFFF;
    intptr_t v6 = sub_2CFA0(a1), v7 = sub_2CFA0(a2);
    int v11 = (FDPS_AT(u8, v6+6) != 0) ? 1 : 2;
    int v12 = (FDPS_AT(u8, v7+6) != 0) ? 1 : 2;
    int v13 = FDPS_AT(i16, v6+64), v14 = FDPS_AT(i16, v6+66);
    int v15 = FDPS_AT(i16, v7+64), v16 = FDPS_AT(i16, v7+66);
    u8 *v3 = (u8 *)malloc(86400);
    intptr_t v4 = FDPS_AT(i32, 0x6401C) + (intptr_t)v3 + 360 * (FDPS_AT(i32, 0x64020) + 24) + 24;
    intptr_t v5 = FDPS_AT(i32, 0x64014) + (intptr_t)v3 + 360 * (FDPS_AT(i32, 0x64018) + 24) + 24;
    int v8 = 0;
    for (int phase = 0; phase < 3; ++phase) {
        int a5 = (phase == 0) ? 1 : ((phase == 1) ? 26 : 0);
        int dir = (phase == 0) ? 0 : 6 * phase;
        int lim = (phase == 2) ? 1 : 16;
        for (int i = 0; i < lim; i += (phase == 2 ? 1 : 6)) {
            sub_2BCF0((intptr_t)v3);
            if ((int)FDPS_AT(u32, 0x6401C) != -1)
                sub_1CAD0(v4, 360, v11, v14 > 0 ? (v14 + 41*v13 - 1)/v14 : 0, a5, (phase==2)?0:(i+dir));
            sub_1CAD0(v5, 360, v12, v16 > 0 ? (v16 + 41*v15 - 1)/v16 : 0, a5, (phase==2)?0:(i+dir));
            while ((fdps_platform_inp(986) & 8) == 0) ;
            while ((fdps_platform_inp(986) & 8) != 0) ;
            sub_2F080((intptr_t)v3+8664, 360, 656644, 320, 312, 192);
            while (v8 == FDPS_AT(i32, 0x69D64)) ;
            v8 = FDPS_AT(i32, 0x69D64);
        }
    }
    free(v3);
    return &FDPS_AT(i32, 0x64014);
}

/* sub_1C4F0: compute damage from attacker a1 to target a2 */
int sub_1C4F0(int a1, int a2) {
    FDPS_AT(u8, 0x64010) = 1;
    u8 *v19 = FDPS_PTR(u8, sub_2CFA0(a1));
    u8 *v20 = FDPS_PTR(u8, sub_2CFA0(a2));
    int v12 = FDPS_AT(i16, sub_2CFA0(a1)+72), v13 = FDPS_AT(i16, sub_2CFA0(a2)+74);
    int v15 = FDPS_AT(i16, sub_2CFA0(a2)+64), v16 = FDPS_AT(i16, sub_2CFA0(a2)+66);
    int v17 = FDPS_AT(i16, sub_2CFA0(a1)+76), v18 = FDPS_AT(i16, sub_2CFA0(a2)+78);
    u8 *v27 = (u8 *)(resu(FDPS_AT(u32, 0x63FF0)) + 7 * (v19[32] + 1) + 8);
    u8 v28 = v19[33], v29 = v20[33];
    int v24 = sub_251D0(a1, sub_25110(a1, 0));
    intptr_t v21 = resu(FDPS_AT(u32, 0x63FE0)) + 23 * v24;
    int v25 = *(u8 *)(v21+9), v26 = *(u8 *)(v21+10);
    if (!sub_12550(a1)) {
        sub_2B790(*v19, v19[1]);
        v12 += v12 * FDPS_AT(i32, 0x60040 + 4 * FDPS_AT(u8, 0x69D09)) / 100;
    }
    if (!sub_12550(a2)) {
        sub_2B790(*v20, v20[1]);
        v13 += v13 * FDPS_AT(i32, 0x60058 + 4 * FDPS_AT(u8, 0x69D09)) / 100;
    }
    int v3 = *v27, v23 = v3, v14 = 0;
    u8 *pal = (u8 *)PTR_LOAD(0x643CC);
    switch (v25) {
        case 3: v3 = v26; v23 += v26; break;
        case 4: case 1: {
            int r = rand() % 100;
            if (r < v26 && v20[32] != 25) {
                if (v25 == 4) v20[37] = rand()%4+2; else v20[38] = rand()%2+2;
                for (int k=0;k<2;++k) {
                    sub_22F10(pal,0,255,-64,64,-64); j___delay(20);
                    sub_22F10(pal,0,255,0,0,0); j___delay(40);
                }
            }
            break;
        }
    }
    int r8 = rand(), v10 = r8 % 100;
    if (v10 < v17 - v18) {
        FDPS_AT(u8, 0x64010) = 0;
        if (rand() % 100 < v23) {
            for (int k=0;k<2;++k) {
                sub_22F10(pal,0,255,63,63,63); j___delay(20);
                sub_22F10(pal,0,255,0,0,0); j___delay(40);
            }
            v13 /= 2;
        }
        v14 = 9 * (v12 - v13) / 10;
        if (v14 < 0) v14 = 0;
        if (v14 / 9 != 0) v14 += rand() % (v14 / 9);
        v15 -= v14; if (v15 < 0) v15 = 0;
    }
    FDPS_AT(i16, sub_2CFA0(a2)+64) = (i16)v15;
    if (v19[6] == 2 && v20[7] >= 0x3C) {
        intptr_t v22 = resu(FDPS_AT(u32, 0x63FD8)) + 24 * (v20[7] - 60);
        if (v19[7] > 0x0A) v28 += 30;
        if (v28 != 0) {
            FDPS_AT(i32, 0x69CEC) = (int)(*(u8 *)(v22+9) * (u32)v29 / v28);
            if (v15 != 0 && v16 != 0) FDPS_AT(i32, 0x69CEC) = v14 * FDPS_AT(i32, 0x69CEC) / v16;
        }
    }
    return v15;
}

/* sub_25990: unit skill/inventory menu */
int sub_25990(int a1, int a2, int *a3) {
    sub_2A1C0(0);
    intptr_t v6 = (intptr_t)sub_16830();
    u8 *v8 = (u8 *)malloc(64000);
    memmove(v8, FDPS_PTR(void, 0xA0000), 64000);
    u8 *v7 = (u8 *)malloc(22499);
    sub_2F080((intptr_t)v6 + 15192, 320, (intptr_t)v7, 151, 151, 149);
    sub_162F0(a1, v6);
    sub_24E70(a1, 0, (intptr_t)v6 + 15192, 320);
    for (int i = 0; i < 9; ++i) sub_16E70((intptr_t)v8, v6, i);
    int v5 = sub_25AF0(a1, a2, v6, (intptr_t)v7, (u32 *)a3);
    /* cleanup must animate from the status buffer v6 to the saved screen v8
     * (original: sub_168D0(a1: v6, a2: v8)); passing the unit index a1 here
     * made sub_16E70 read 64KB from a bogus address. */
    sub_168D0(v6, (intptr_t)v8);
    free((void *)v6); free(v7); free(v8);
    return v5;
}

/* sub_1C370: repeat a physical attack until HP reaches zero (2 tries max) */
int sub_1C370(int a1, int a2, u32 *a3) {
    int v9 = 1;
    intptr_t v5 = sub_2CFA0(a2);
    int v12 = (FDPS_AT(u8, v5+6) != 0) ? 1 : 2;
    intptr_t v6 = resu(FDPS_AT(u32, 0x63FE0)) + 23 * sub_251D0(a1, sub_25110(a1, 0));
    int v10 = *(u8 *)(v6+9);
    if (rand() % 100 < 3) v9 = 2;
    if (v10 == 2) v9 = 2;
    int v11 = 0;
    do {
        if (--v9 == -1) break;
        int v7 = FDPS_AT(i16, v5+66);
        if (v7 == 0) break;
        int v8 = (v7 + 41 * FDPS_AT(i16, v5+64) - 1) / v7;
        sub_1EF10(a1, a2);
        v11 = sub_1C4F0(a1, a2);
        while (v8 >= (v7 + 41 * v11 - 1) / v7) {
            sub_1CAD0((intptr_t)a3[0] + 320 * (a3[1] + 4) + 0xA0000 + 4, 320, v12, v8, 0, 0);
            j___delay(8);
            --v8;
        }
    } while (v11 != 0);
    return v11;
}

/* sub_290D0: VGA palette port strobe (platform layer) */
int sub_290D0(int a1) {
    int result = 0;
    for (int i = 0; i < 4; ++i) {
        fdps_platform_outp(968, 0);
        fdps_platform_outp(969, 0x3F);
        fdps_platform_outp(969, 0);
        fdps_platform_outp(969, 0);
        sub_2BC40();
        fdps_platform_outp(968, 0);
        fdps_platform_outp(969, 0);
        fdps_platform_outp(969, 0);
        fdps_platform_outp(969, 0);
        sub_2BC40();
        result = i;
    }
    return result;
}

/* sub_142D0: AIL sound effect dispatch — platform no-op (audio disabled) */
void sub_142D0(int a1, int a2) {
    if (FDPS_AT(u8, 0x69D71) == 0 || FDPS_AT(u8, 0x69D70) == 0) return;
    (void)a1; (void)a2;  /* AIL driver calls omitted (platform layer) */
}

/* sub_3C0BF: CD/audio state setup; original tail JUMPOUTs into 0x3BE2A
 * (platform layer). Body before the tail call is exact. */
void sub_3C0BF(void) {
    i16 v1[13] = {0};
    u8 v2[5] = {0};
    v1[0] = 26;
    *(u8 *)(v1 + 1) = 3;
    *(u32 *)(v1 + 11) = 0;
    v1[10] = 0;
    v1[7] = (i16)FDPS_AT(i32, 0x69DA8);
    v1[9] = 5;
    v2[0] = 6;
    memcpy((void *)(intptr_t)FDPS_AT(u32, 0x69DE8), v1, 26);
    memcpy((void *)(intptr_t)FDPS_AT(u32, 0x69DA4), v2, 5);
    sub_3B8ED();
    memcpy(v1, (void *)(intptr_t)FDPS_AT(u32, 0x69DE8), sizeof v1);
    memcpy(v2, (void *)(intptr_t)FDPS_AT(u32, 0x69DA4), sizeof v2);
    FDPS_AT(i32, 0x69E1C) = *(u32 *)(v2 + 1);
    /* tail call into 0x3BE2A omitted: audio/CD platform path */
}

/* sub_11460: path/gesture finder; a6=2 finds nearest matching unit,
 * otherwise walks a terrain-cost gradient from (a4,a5) to (a1,a2). */
int sub_11460(int a1, int a2, u8 *a3, int a4, int a5, char a6) {
    u8 v7[104] = {0};
    intptr_t map = FDPS_AT(u32, 0x60144);
    int v9 = FDPS_AT(i16, map), v10 = FDPS_AT(i16, map+2);
    intptr_t v18 = map + 4;
    if (a6 == 2) {
        int v8 = 255, v20 = 0;
        for (int i = 0; i < FDPS_AT(i32, 0x60150); ++i) {
            u8 *v17 = FDPS_PTR(u8, sub_2CFA0(i));
            if (((a4 == 0) && v17[6] != 0) || ((a4 != 0) && v17[6] == 0)) {
                if ((FDPS_AT(u8, sub_2CFA0(i)+5) & 1) == 0) {
                    intptr_t v19 = 2 * v9 * v17[1] + 2 * *v17 + v18;
                    int v13 = FDPS_AT(u8, v19+1);
                    if (v13 < v8) { v8 = v13; v20 = i; }
                }
            }
        }
        if (v8 == 255) return -1;
        u8 *v17 = FDPS_PTR(u8, sub_2CFA0(v20));
        *a3 = *v17; a3[1] = v17[1];
        return v8;
    }
    int v8 = 0, v20 = 0;
    int v13 = FDPS_AT(u8, 2 * a4 + 2 * v9 * a5 + v18 + 1);
    if (v13 == 255) return -1;
    do {
        intptr_t v19 = 2 * a4 + v18 + 2 * v9 * a5 + 1;
        int v15 = v13, v14;
        char v22 = 4;
        if (a6 != 0 && a6 != 1) {
            v22 = 4;
            if (a5 != 0) { v14 = FDPS_AT(u8, v19 - 2*v9); if (v14 < v15) { v15=v14; v22=0; } }
            if (v9-1 > a4) { v14 = FDPS_AT(u8, v19+2); if (v14<v15) { v15=v14; v22=1; } }
            if (v10-1 > a5) { v14 = FDPS_AT(u8, v19+2*v9); if (v14<v15) { v15=v14; v22=2; } }
            if (a4 != 0) { v14 = FDPS_AT(u8, v19-2); if (v14<v15) v22=3; }
        } else {
            v22 = 4;
            if (a5 != 0) { v14 = FDPS_AT(u8, v19-2*v9); if (v14<v15) { v15=v14; v22=0; } }
            if (v9-1 > a4) { v14 = FDPS_AT(u8, v19+2); if (v14<=v15 && (v14<v15 || (v22!=4 && v8!=0 && v7[v8+3]!=1))) { v15=v14; v22=1; } }
            if (v10-1 > a5) { v14 = FDPS_AT(u8, v19+2*v9); if (v14<=v15 && (v14<v15 || (v22!=4 && v8!=0 && v7[v8+3]!=2))) { v15=v14; v22=2; } }
            if (a4 != 0) { v14 = FDPS_AT(u8, v19-2); if (v14<=v15 && (v14<v15 || (v22!=4 && v8!=0 && v7[v8+3]!=3))) v22=3; }
        }
        if (v22 == 2) ++a5;
        else if (v22 == 3) --a4;
        else if (v22 != 0) { if (v22 == 1) ++a4; }
        else --a5;
        if (a4 == a1 && a5 == a2) v20 = 1;
        if (v22 != 4) v7[v8++ + 4] = v22;
        v13 = FDPS_AT(u8, 2 * a4 + 2 * v9 * a5 + v18 + 1);
    } while (v20 == 0);
    for (int i = 0; i < v8; ++i) a3[v8 - 1 - i] = v7[i + 4];
    return v8;
}

/* sub_3C458: CD state query after sub_3C0BF setup */
int sub_3C458(void) {
    /* PLATFORM-PATCH: CD/music status. The original sub_3C0BF reads the
     * 0x69DE8/0x69DA4 command buffers, which are only initialised by the DOS
     * CD driver. On the host there is no CD audio, so report no new status
     * instead of touching uninitialised command pointers. */
    return 0;
}

/* sub_119E0: navigate a unit a3 toward tile (a1,a2) with terrain pathing */
int sub_119E0(int a1, int a2, int a3, int a4) {
    u8 *v10 = FDPS_PTR(u8, sub_2CFA0(a3));
    int v11 = v10[59], v15 = *v10, v16 = v10[1];
    intptr_t v8 = resu(FDPS_AT(u32, 0x63FF0)) + 7 * (v10[32] + 1);
    u8 *v9 = (u8 *)malloc(100), *v19 = (u8 *)malloc(2048);
    sub_10B90(a4);
    sub_10DE0((u8 *)v8, v15, v16, v11);
    if (sub_11460(v15, v16, v9, a1, a2, 0) == -1) {
        sub_10B20();
        sub_10DE0((u8 *)v8, v15, v16, 100);
        int v12 = sub_11460(v15, v16, v9, a1, a2, 1);
        if (v12 != -1) {
            sub_10B20(); sub_10B90(a4);
            sub_10DE0((u8 *)v8, v15, v16, v11);
            int v20=v15, v22=v16, v24=a1, v26=a2;
            for (int i = 0; i < v12; ++i) {
                int v28 = v9[i];
                if (v28 != 0) { if (v28==1) --v20; else if (v28==2) --v22; else ++v20; }
                else ++v22;
                sub_2B790(v20, v22);
                if (FDPS_AT(u8, 0x69D0C) != 255) { v24=v20; v26=v22; }
            }
            a1=v24; a2=v26;
        }
    }
    sub_10B20(); sub_10B90(a4);
    sub_10DE0((u8 *)v8, v15, v16, v11);
    sub_118F0(a3, a4);
    int v13 = sub_11DA0((intptr_t)v19);
    int v25=a1, v27=a2, v29=255, v33=255;
    for (int j = 0; j < v13; ++j) {
        int v21=v19[2*j], v23=v19[2*j+1];
        int v4=abs(v21-a1);
        int v30=abs(v23-a2)+v4;
        int v5=abs(v21-a1), v6=abs(v23-a2);
        int v32=abs(v5-v6);
        if (v30<v29 || (v30==v29 && v32<v33)) { v25=v21; v27=v23; v29=v30; v33=v32; }
    }
    sub_10B20(); sub_10B90(a4);
    sub_10DE0((u8 *)v8, v15, v16, v11);
    int v14 = sub_11460(v15, v16, v9, v25, v27, 0);
    sub_10B20();
    int v31 = (v14 != 0) ? (sub_2D060(a3, (intptr_t)v9, v14), 1) : 0;
    free(v9); free(v19);
    return v31;
}

/* sub_19F60: physical attack damage resolution (a1 attacker, a2 target, a3 out) */
int sub_19F60(int a1, int a2, u32 *a3) {
    a3[0]=1; a3[1]=0; a3[2]=0; a3[3]=0; a3[4]=0; a3[5]=0;
    u8 *v17 = FDPS_PTR(u8, sub_2CFA0(a1));
    u8 *v18 = FDPS_PTR(u8, sub_2CFA0(a2));
    intptr_t skill = resu(FDPS_AT(u32, 0x63FF0)) + 7 * (v17[32] + 1);
    int v29 = *(u8 *)(skill+8);
    int v19 = FDPS_AT(i16, sub_2CFA0(a1)+72), v20 = FDPS_AT(i16, sub_2CFA0(a2)+74);
    int v22 = FDPS_AT(i16, sub_2CFA0(a2)+64), v23 = FDPS_AT(i16, sub_2CFA0(a2)+66);
    int v24 = FDPS_AT(i16, sub_2CFA0(a1)+76), v25 = FDPS_AT(i16, sub_2CFA0(a2)+78);
    u8 v33=v17[33], v32=v18[33];
    intptr_t v27 = resu(FDPS_AT(u32, 0x63FE0)) + 23 * sub_251D0(a1, sub_25110(a1,0));
    int v31 = *(u8 *)(v27+9), v26 = *(u8 *)(v27+10);
    if (!sub_12550(a1)) { sub_2B790(*v17, v17[1]); v19 += v19 * FDPS_AT(i32, 0x60040+4*FDPS_AT(u8,0x69D09))/100; }
    if (!sub_12550(a2)) { sub_2B790(*v18, v18[1]); v20 += v20 * FDPS_AT(i32, 0x60058+4*FDPS_AT(u8,0x69D09))/100; }
    switch (v31) {
        case 3: v29 += v26; break;
        case 4: if (rand()%100 < v26 && sub_29050(a2)==0) v18[37] = rand()%4+2; break;
        case 1: if (rand()%100 < v26 && sub_29050(a2)==0) v18[38] = rand()%2+2; break;
    }
    int v21 = 0;
    if (rand()%100 < v24 - v25) {
        a3[0]=0;
        if (rand()%100 < v29) { v20 /= 2; a3[1]=1; }
        v21 = 9*(v19-v20)/10; if (v21<0) v21=0;
        if (v21/9 != 0) v21 += rand()%(v21/9);
        v22 -= v21; if (v22<0) v22=0;
    }
    if (v17[6]==2 && v18[6]==0) {
        intptr_t v28 = resu(FDPS_AT(u32, 0x63FD8)) + 24 * (v18[7]-60);
        if (v17[7] > 0x0A) v33 += 30;
        if (v33 != 0) {
            FDPS_AT(i32, 0x69CEC) = (int)(*(u8 *)(v28+9)*(u32)v32/v33);
            if (v22 != 0 && v23 != 0) FDPS_AT(i32, 0x69CEC) = v21 * FDPS_AT(i32, 0x69CEC) / v23;
        }
    }
    a3[5] = (u32)v21;
    return v21;
}

/* sub_126B0: find a reachable tile and move unit a1 there */
int sub_126B0(int a1, int a2) {
    u8 *v3 = FDPS_PTR(u8, sub_2CFA0(a1));
    int v6 = *v3, v7 = v3[1];
    intptr_t v4 = resu(FDPS_AT(u32, 0x63FF0)) + 7 * v3[32];
    sub_10DE0((u8 *)v4, v6, v7, 100);
    u8 v11[2] = {0,0};
    if (sub_11460(v6, v7, v11, 0, 0, 2) == -1) { sub_10B20(); return 0; }
    sub_10B20();
    if (v11[0] != v6 || v11[1] != v7) {
        FDPS_AT(i32, 0x69CD0) = 0;
        sub_2D7E0(a1);
        if (sub_119E0(v11[0], v11[1], a1, a2) != 0) return 1;
        FDPS_AT(i32, 0x69CD0) = 1;
    }
    return 0;
}

/* sub_127C0: move unit a1 toward nearest ally/enemy of opposite a2 flag */
int sub_127C0(int a1, int a2) {
    u8 *v14 = FDPS_PTR(u8, sub_2CFA0(a1));
    int v5 = *v14, v6 = v14[1];
    int v7 = 0xFFFF, v11 = -1, v12 = 0, v13 = 0;
    for (int i = 0; i < FDPS_AT(i32, 0x60150); ++i) {
        u8 *v15 = FDPS_PTR(u8, sub_2CFA0(i));
        if (((a2==0 && v15[6]!=0) || (a2!=0 && v15[6]==0)) &&
            (FDPS_AT(u8, sub_2CFA0(i)+5) & 1) == 0) {
            int v9 = *v15, v10 = v15[1];
            int v8 = abs(v6 - v10) + abs(v5 - v9);
            if (v8 < v7) { v11 = v9; v12 = v10; v7 = v8; }
        }
    }
    if (v11 == -1) return 0;
    if (v11 != v5 || v12 != v6) {
        FDPS_AT(i32, 0x69CD0) = 0;
        sub_2D7E0(a1);
        if (sub_119E0(v11, v12, a1, a2) != 0) v13 = 1;
        FDPS_AT(i32, 0x69CD0) = 1;
    }
    return v13;
}

/* sub_45CC0: generate a 256-entry sound envelope table in EffectCtx a1 */
int *sub_45CC0(int a1) {
    int v1 = FDPS_AT(i32, a1+64);
    if (v1 > 127) FDPS_AT(i32, a1+64) = 127;
    else if (v1 < 0) FDPS_AT(i32, a1+64) = 0;
    int v2 = FDPS_AT(i32, a1+68);
    if (v2 > 127) FDPS_AT(i32, a1+68) = 127;
    else if (v2 < 0) FDPS_AT(i32, a1+68) = 0;
    int v3 = FDPS_AT(i32, a1+64), v4 = FDPS_AT(i32, a1+68);
    int v26 = v3 ? (v3 + 1) : 0;
    int v25 = v26 << 8;
    int *result = (int *)(intptr_t)(a1 + 72);
    int v5 = FDPS_AT(i32, FDPS_AT(i32, a1) + 24);
    u8 *env = FDPS_PTR(u8, 0x61018);
    if (v5 == 2 || v5 == 3) {
        int v8 = env[127 - v4], v9 = env[v4];
        if (FDPS_AT(u8, a1+56) & 1) {
            int v10=0, v11=0;
            do { *result++ = (v8 * (v11>>7))>>7; v10+=256; v11+=v25; } while (v10 < 0x8000);
            int v12=-32768, v13=-32768*v26;
            do { *result++ = (v8 * (v13>>7))>>7; v12+=256; v13+=v25; } while (v12 < 0);
        } else {
            int v14=-32768, v15=-32768*v26;
            do { *result++ = (v8 * (v15>>7))>>7; v14+=256; v15+=v25; } while (v14 < 0x8000);
        }
    } else {
        if (FDPS_AT(u8, a1+56) & 1) {
            int v16=0, v17=0;
            do { *result++ = v17>>7; v16+=256; v17+=v25; } while (v16 < 0x8000);
            int v19=-32768, v20=-32768*v26;
            do { *result++ = v20>>7; v19+=256; v20+=v25; } while (v19 < 0);
        } else {
            int v22=-32768, v23=-32768*v26;
            do { *result++ = v23>>7; v22+=256; v23+=v25; } while (v22 < 0x8000);
        }
    }
    return result;
}

/* sub_288C0: spell/effect dispatcher (a2 = spell id, a3/a4 = targets) */
int sub_288C0(int a1, int a2, int a3, u8 *a4) {
    u32 v12[8] = {0};
    v12[5] = 3947579;
    v12[6] = FDPS_AT(u32, 0x27638 + 4);
    v12[7] = FDPS_AT(u32, 0x27638 + 8);
    FDPS_AT(i32, 0x69CD0) = 0;
    sub_290D0(a2);
    intptr_t v11 = resu(FDPS_AT(u32, 0x63FF0)) + 7 * a2;
    intptr_t v10 = sub_2CFA0(a1);
    FDPS_AT(i16, v10+68) -= *(u8 *)(v11+5);
    snprintf((char *)v12, sizeof v12, "Emg%02d.saf", (a2 == 11) ? 10 : a2);
    if (a2 == 11) sub_285E0();
    else if (a2 == 33) {
        intptr_t v21 = sub_2A110("MISC.VFS", "EMG331.SAF");
        sub_22290(v21); free((void *)v21);
    }
    int v13 = 0;
    if (a2 == 10 || a2 == 11) {
        v13 = (int)sub_2A110("MISC.VFS", "EARQUW.WAV");
        sub_30790((u8 *)v13, 1, -1, -1);
        int v19 = FDPS_AT(i32, 0x69CE4), v4 = FDPS_AT(i32, 0x69CE0), v20 = v4;
        for (int i = 0; i < 25; ++i) {
            int v5 = rand();
            int v17 = v5%4 - 2, v18 = (v5/4)%4 - 2;
            FDPS_AT(i32, 0x69CE4) = v17 + v19;
            FDPS_AT(i32, 0x69CE0) = v18 + v20;
            sub_2BC40();
            v4 = i;
        }
        FDPS_AT(i32, 0x69CE4) = v19; FDPS_AT(i32, 0x69CE0) = v20;
    }
    int v6 = sub_26DD0(a3, (intptr_t)a4, (const char *)v12);
    if ((a2 >= 14 && a2 <= 16) || a2 == 33) {
        for (int i = 0; i < a3; ++i) {
            int v9 = a4[i];
            intptr_t v8 = resu(FDPS_AT(u32, 0x63FF0)) + 7 * a2;
            int v15 = sub_27040(v9, *(i16 *)v8);
            sub_1F4E0(v15, 39, v9);
        }
    } else switch (a2) {
        case 21: {
            sub_2D550(24 * FDPS_AT(i32, 0x6437C), 24 * FDPS_AT(i32, 0x64380));
            u8 *v21 = FDPS_PTR(u8, sub_2CFA0(*a4));
            *v21 = (u8)FDPS_AT(i32, 0x6437C); v21[1] = (u8)FDPS_AT(i32, 0x64380);
            v6 = sub_26DD0(a3, (intptr_t)a4, (const char *)v12);
            break;
        }
        case 22:
            for (int i = 0; i < a3; ++i)
                FDPS_AT(u8, sub_2CFA0(a4[i])+5) &= ~0x80;
            break;
        case 24:
            for (int i = 0; i < a3; ++i) {
                intptr_t v21 = sub_2CFA0(a4[i]);
                if (FDPS_AT(u8, v21+37) || FDPS_AT(u8, v21+38) || FDPS_AT(u8, v21+39))
                    sub_1F7A0(a4[i]);
                memset(FDPS_PTR(void, v21+37), 0, 3);
            }
            break;
        case 17:
            sub_1F8E0(a3, (intptr_t)a4, 43); sub_1F8E0(a3, (intptr_t)a4, 43);
            for (int i = 0; i < a3; ++i)
                if (sub_28F40(17, a4[i]) == 0) sub_1F660(a4[i]);
            break;
        case 18: case 19:
            for (int i = 0; i < a3; ++i)
                if (sub_28F40(a2, a4[i]) == 0) sub_1F660(a4[i]);
            break;
        case 20:
            for (int j = 0; j < 3; ++j) {
                for (int i = 0; i < a3; ++i) {
                    if (sub_28F40(j, a4[i]) != 0) {
                        sub_1FBD0(a4[i], (int)(intptr_t)&v12[j+5]);
                        sub_24D40(a4[i]);
                    }
                }
                sub_1F310();
            }
            break;
        default:
            for (int i = 0; i < a3; ++i) {
                int v15 = sub_282F0(a1, a4[i], a2);
                if (v15 != 0) {
                    sub_1F4E0(v15, 0, a4[i]);
                    if (a2 == 13) sub_28EB0(a4[i]);
                } else sub_1F660(a4[i]);
            }
            break;
    }
    sub_1F310();
    FDPS_AT(i32, 0x69CD0) = 1;
    if (v13 != 0) free((void *)v13);
    return v6;
}

/* sub_196B0: multi-round battle animation (a1/a2 units, a3/a4/a5 SAF cursors) */
int sub_196B0(int a1, int a2, int a3, int *a4, int *a5, int a6, int a7) {
    u32 v20[6], v19_tbl[6];
    memcpy(v20, FDPS_PTR(void, 0x18C50), sizeof v20);
    memcpy(v19_tbl, FDPS_PTR(void, 0x18C68), sizeof v19_tbl);
    u32 v11[3] = {(u32)(uintptr_t)fdps_malloc32(86400), 368, 248};
    int v27=1, v28=0, v38=0, v26=0, v21=0, v22=0, v39=1, v40=0;
    int v36 = sub_144D0((intptr_t)a3);
    for (int i = 0; i < v36; ++i) {
        intptr_t v43 = sub_140E0((intptr_t)a3, i);
        if (*(u8 *)(v43+5) != 0) ++v28;
    }
    if (v28 == 0) v28 = 1;
    intptr_t v24 = sub_2CFA0(a1), v25 = sub_2CFA0(a2);
    intptr_t v45 = resu(FDPS_AT(u32, 0x63FE0)) + 23 * sub_251D0(a1, sub_25110(a1,0));
    int v42 = *(u8 *)(v45+9);
    int r = rand();
    if (r%100 < 3) v27 = 2;
    if (v42 == 2) v27 = 2;
    if (rand()%100 < 3) v27 = 2;
    while (--v27 != -1) {
        int v29=0, v30=0, v32=FDPS_AT(i16, v25+64);
        u32 v18[6] = {0};
        sub_19F60(a1, a2, v18);
        sub_14540((intptr_t *)&v21, 1);
        intptr_t v43 = sub_140E0((intptr_t)a3, 0);
        v40 = *(u8 *)(v43+4);
        if (v40 != 0) {
            while (v21 < v40) {
                memset((void *)v11[0], 0, 86400);
                sub_14140(v11, 0);
                sub_14140(v11, 1);
                sub_192F0((int)v11[0], 368, a1);
                while ((fdps_platform_inp(986)&8)==0) ;
                while ((fdps_platform_inp(986)&8)!=0) ;
                sub_2F080((intptr_t)v11[0]+8856, 368, 655360, 320, 320, 200);
                while (v38 == FDPS_AT(i32, 0x69D64)) ;
                v38 = FDPS_AT(i32, 0x69D64);
                sub_14540((intptr_t *)&v21, 0);
            }
            int v35 = (FDPS_AT(u8, v24+6) != 0) ? 1 : -1;
            sub_1A350(a6, a7, a5, v11, v35);
            int v44=a6; a6=a7; a7=v44;
        }
        do {
            if (v22 == 0) {
                v43 = sub_140E0((intptr_t)a3, v21);
                int v31 = -1; v39 = 1;
                if (*(u8 *)(v43+5) != 0) {
                    ++v29;
                    v26 = v32 - (int)v18[5]*v29/v28;
                    if (v26 < 0) v26 = 0;
                    FDPS_AT(i16, v25+64) = (i16)v26;
                    if (v18[0] != 0) { v39=0; sub_2A1C0(0); }
                    else { v30=5; v31=1; }
                }
            }
            int v33 = (v40 != 0) ? 0 : (int)v19_tbl[v30];
            memset((void *)v11[0], 0, 86400);
            sub_14140(v11, 0);
            int v37 = (FDPS_AT(u8, v24+6) != 0) ? -1 : 1;
            sub_14540((intptr_t *)a5, 0);
            sub_14140(v11, 0);
            sub_14140(v11, v39);
            if (v40 == 0) sub_192F0((int)v11[0], 368, a1);
            sub_192F0((int)v11[0], 368, a2);
            while ((fdps_platform_inp(986)&8)==0) ;
            while ((fdps_platform_inp(986)&8)!=0) ;
            sub_2F080((intptr_t)v11[0]+8856, 368, 655360, 320, 320, 200);
            while (v38 == FDPS_AT(i32, 0x69D64)) ;
            v38 = FDPS_AT(i32, 0x69D64);
            if (v18[1] != 0 && *(u8 *)(v43+5) != 0 && v22 == 0) {
                fdps_platform_outp(968,0); fdps_platform_outp(969,63);
                fdps_platform_outp(969,63); fdps_platform_outp(969,63);
                j___delay(50);
                fdps_platform_outp(968,0); fdps_platform_outp(969,0);
                fdps_platform_outp(969,0); fdps_platform_outp(969,0);
            }
            if (v30 != 0) --v30;
        } while (sub_14540((intptr_t *)&v21, 0) == 0);
        if (v26 == 0) v27 = 0;
        if (v27 != 0 && v40 != 0) {
            sub_1A350(a6, a7, a4, v11, -1);
            int v44=a6; a6=a7; a7=v44;
        }
    }
    for (int i = 0; i < 12; ++i) {
        memset((void *)v11[0], 0, 86400);
        sub_14140(v11, 0);
        sub_14540((intptr_t *)a5, 0);
        sub_14140(v11, 0);
        sub_192F0((int)v11[0], 368, a2);
        if (v40 == 0) {
            sub_14540((intptr_t *)a4, 0);
            sub_14140(v11, 0);
            sub_192F0((int)v11[0], 368, a1);
        }
        while ((fdps_platform_inp(986)&8)==0) ;
        while ((fdps_platform_inp(986)&8)!=0) ;
        sub_2F080((intptr_t)v11[0]+8856, 368, 655360, 320, 320, 200);
        while (v38 == FDPS_AT(i32, 0x69D64)) ;
        v38 = FDPS_AT(i32, 0x69D64);
    }
    free((void *)v11[0]);
    return v26;
}

/* sub_26270: skill effect switch (a2 = skill-slot, a3/a4 = targets) */
int sub_26270(int a1, int a2, int a3, u8 *a4) {
    u8 v18[100] = {0};
    FDPS_AT(i32, 0x64378) = 0;
    int v19 = FDPS_AT(u8, sub_2CFA0(a1) + 2 * a2 + 11);
    intptr_t v24 = resu(FDPS_AT(u32, 0x63FE0)) + 23 * v19;
    int v20 = *(i16 *)(v24+14);
    char v33 = *(char *)(v24+13);
    switch (v33) {
        case 1: case 7:
            sub_26DD0(a3, (intptr_t)a4, "EMG00.SAF"); sub_26200(a3, (intptr_t)a4, v20);
            if (v33==1) sub_25C90(a1,a2); break;
        case 2: case 8:
            sub_26DD0(a3, (intptr_t)a4, "EMG05.SAF"); sub_26200(a3, (intptr_t)a4, v20);
            if (v33==2) sub_25C90(a1,a2); break;
        case 3: case 9:
            sub_26DD0(a3, (intptr_t)a4, "EMG08.SAF"); sub_26200(a3, (intptr_t)a4, v20);
            if (v33==3) sub_25C90(a1,a2); break;
        case 4: case 10: {
            intptr_t v28 = sub_2A110("MISC.VFS", "EARQUW.WAV");
            sub_30790((u8 *)v28, 1, -1, -1);
            int v30 = FDPS_AT(i32, 0x69CE4), v25 = FDPS_AT(i32, 0x69CE0);
            for (int i = 0; i < 25; ++i) {
                int v4 = rand();
                int v32 = v4%4-2, v31 = (v4/4)%4-2;
                FDPS_AT(i32, 0x69CE4) = v32+v30; FDPS_AT(i32, 0x69CE0) = v31+v25;
                sub_2BC40();
            }
            FDPS_AT(i32, 0x69CE4) = v30; FDPS_AT(i32, 0x69CE0) = v25;
            sub_26200(a3, (intptr_t)a4, v20);
            if (v33==4) sub_25C90(a1,a2);
            break;
        }
        case 20: case 15: case 16: case 17: case 18: case 19: {
            sub_26DD0(a3, (intptr_t)a4, "CURE.SAF");
            intptr_t v26 = sub_2CFA0(*a4);
            int field = (v33==20)?59:((v33==15)?66:((v33==16)?70:((v33==17)?55:((v33==18)?57:62))));
            int amount = (v33==20)?1:((v33>=15 && v33<=16)?15:7);
            if (v33 >= 15 && v33 <= 16) FDPS_AT(i16, v26+field) += 15;
            else if (v33 >= 17) FDPS_AT(i16, v26+field) += 7;
            else ++FDPS_AT(u8, v26+59);
            sub_1F4E0(amount, 13, *a4);
            sub_25C90(a1,a2);
            if (v33 >= 17) sub_24D40(*a4);
            sub_1F310();
            break;
        }
        case 11: case 32:
            sub_26FA0(a3, (intptr_t)a4, v20);
            if (v33==11) sub_25C90(a1,a2);
            break;
        case 22: case 24: {
            intptr_t v27 = sub_2CFA0(*a4);
            int flag = (v33==22)?37:38;
            if (FDPS_AT(u8, v27+flag)) sub_1F7A0(*a4);
            FDPS_AT(u8, v27+flag) = 0;
            sub_26DD0(a3, (intptr_t)a4, "CURE.SAF");
            sub_1F8E0(a3, (intptr_t)a4, 255);
            sub_25C90(a1,a2); sub_1F310();
            break;
        }
        case 12:
            sub_26DD0(a3, (intptr_t)a4, "CUREMP.SAF");
            sub_1F8E0(a3, (intptr_t)a4, 255);
            for (int i = 0; i < a3; ++i) {
                intptr_t v26 = sub_2CFA0(a4[i]);
                if (FDPS_AT(i16, v26+70) != 0) {
                    int v21 = sub_27570(a4[i], v20);
                    sub_1F4E0(v21, 13, a4[i]);
                } else sub_1F660(a4[i]);
            }
            sub_25C90(a1,a2); sub_1F310();
            break;
    }
    if (v33 == 30) {
        for (int i = 0; i < a3; ++i) {
            int v21 = sub_28430(a4[i], v20);
            sub_1F4E0(v21, 0, a4[i]);
        }
        sub_1F310();
    }
    if (v33 == 33 || v33 == 34) {
        intptr_t v29 = sub_2CFA0(*a4);
        sub_20580(FDPS_AT(u8, v29+7));
        int v14;
        if (FDPS_AT(u8, v29+7) == 9) {
            sub_1FF30(FDPS_AT(i32, 0x643D0), (v33==33)?542:543, 697418, 320, 208, 0, 109);
            if (v33==33) {
                FDPS_AT(i16, v29+55) += 30; FDPS_AT(i16, v29+57) += 30;
                ++FDPS_AT(u8, v29+59); sub_28280(*a4, 29);
            } else FDPS_AT(i16, v29+66) += 100;
            sub_25C90(a1,a2); v14 = sub_24D40(*a4);
        } else v14 = sub_1FF30(FDPS_AT(i32, 0x643D0), 541, 697418, 320, 208, 0, 109);
        sub_207F0(v14);
    }
    if (v33 == 35) {
        intptr_t v29 = sub_2CFA0(*a4);
        sub_20580(FDPS_AT(u8, v29+8));
        int v16;
        if (FDPS_AT(u8, v29+8) == 8) {
            if (sub_34290(*a4, 163) == -1)
                v16 = sub_1FF30(FDPS_AT(i32, 0x643D0), 544, 697418, 320, 208, 0, 109);
            else {
                sub_1FF30(FDPS_AT(i32, 0x643D0), 545, 697418, 320, 208, 0, 109);
                sub_25C90(*a4, a2);
                int i = sub_34290(*a4, 163);
                sub_25C90(*a4, i);
                v16 = sub_25CF0(*a4, 190);
            }
        } else v16 = sub_1FF30(FDPS_AT(i32, 0x643D0), 541, 697418, 320, 208, 0, 109);
        sub_207F0(v16);
    }
    FDPS_AT(i32, 0x69CEC) = 0;
    int v22 = sub_26150((intptr_t)v18);
    sub_1D690();
    sub_1D960(a1, v22, v18);
    return 0;
}

/* sub_18D50: initialise a battle scene (palettes, SAF animations, backdrops) */
int sub_18D50(int a1, int a2) {
    FILE *f = fopen("FMer1.tmp", "rb");
    if (f) { fread(FDPS_PTR(void, 0x653F0), 1, 18432, f); fclose(f); }
    f = fopen("FMer2.tmp", "rb");
    if (f) { fread(FDPS_PTR(void, 0x643F0), 1, 4096, f); fclose(f); }
    FDPS_AT(u32, 0x64004) = (u32)sub_2A110("MISC.VFS", "FigBar.cel");
    FDPS_AT(u32, 0x64000) = (u32)(uintptr_t)fdps_malloc32(2500);
    for (int i = 0; i < 4; ++i)
        sub_2D930(FDPS_AT(u32, 0x64004), i+4, FDPS_AT(u32, 0x64000), 125, 0, 5*i, 0, 0);
    u8 *v18 = FDPS_PTR(u8, sub_2CFA0(a1)), *v19 = FDPS_PTR(u8, sub_2CFA0(a2));
    int v15 = v18[7], v14 = v19[7];
    char name[32];
    snprintf(name, sizeof name, "Stand%03d.saf", v14);
    intptr_t v12 = sub_2A110("Fight.vfs", name);
    intptr_t v6a[6] = {0};
    sub_14540(v6a, 1);
    snprintf(name, sizeof name, "Stand%03d.saf", v15);
    intptr_t v11 = sub_2A110("Fight.vfs", name);
    intptr_t v4a[6] = {0};
    sub_14540(v4a, 1);
    snprintf(name, sizeof name, "Act%03d.saf", v15);
    intptr_t v13 = sub_2A110("FigAct.vfs", name);
    int v20 = sub_140E0(v13, 0);
    int v16 = *(u8 *)(v20+4);
    intptr_t v9 = 0;
    if (sub_137E0(a1, a2) == 1) {
        snprintf(name, sizeof name, "Act%03d.saf", v14);
        v9 = sub_2A110("FigAct.vfs", name);
    }
    while ((fdps_platform_inp(986) & 8) == 0) ;
    sub_2B790(*v19, v19[1]);
    if (FDPS_AT(u8, 0x69D0B) != 0) --FDPS_AT(u8, 0x69D0B);
    snprintf(name, sizeof name, "Back%02d.saf", (u8)FDPS_AT(u8, 0x69D0B));
    intptr_t v8 = sub_2A110("BackGrnd.vfs", name);
    intptr_t v10 = 0;
    if (v16 != 0) {
        v10 = v8;
        sub_2B790(*v18, v18[1]);
        if (FDPS_AT(u8, 0x69D0B) != 0) --FDPS_AT(u8, 0x69D0B);
        snprintf(name, sizeof name, "Back%02d.saf", (u8)FDPS_AT(u8, 0x69D0B));
        v8 = sub_2A110("BackGrnd.vfs", name);
    }
    sub_22F10((u8 *)PTR_LOAD(0x643E4), 0, 255, 0, 0, 0);
    sub_194C0(a1, a2, v16, (int *)v4a, (int *)v6a, (int)v8);
    if (sub_196B0(a1, a2, v13, (int *)v4a, (int *)v6a, (int)v8, (int)v10) != 0 &&
        sub_137E0(a1, a2) == 1)
        sub_196B0(a2, a1, v9, (int *)v6a, (int *)v4a, (int)v8, (int)v8);
    free((void *)v8); free((void *)v12); free((void *)v11); free((void *)v13);
    if (v9) free((void *)v9);
    if (v10) free((void *)v10);
    free((void *)FDPS_AT(u32, 0x64004)); free((void *)FDPS_AT(u32, 0x64000));
    memset(FDPS_PTR(void, 0xA0000), 0, 64000);
    sub_22F10((u8 *)PTR_LOAD(0x643CC), 0, 255, 0, 0, 0);
    f = fopen("Mer1.tmp", "rb");
    if (f) { fread(FDPS_PTR(void, 0x653F0), 1, 18432, f); fclose(f); }
    f = fopen("Mer2.tmp", "rb");
    if (f) { fread(FDPS_PTR(void, 0x643F0), 1, 4096, f); fclose(f); return 0; }
    return -1;
}

/* sub_27150: AI chooses a skill target and casts it via sub_26270 */
int sub_27150(int a1, int a2) {
    u8 v4[32] = {0};
    int v3 = FDPS_AT(i32, 0x63F7C);
    intptr_t v7 = sub_2CFA0(a1);
    int v10 = FDPS_AT(u8, v7 + 2*v3 + 11);
    intptr_t v5 = resu(FDPS_AT(u32, 0x63FE0)) + 23 * v10;
    int v9 = (a2 != 0) ? *(u8 *)(v5+17) : (*(u8 *)(v5+17) == 0);
    sub_2D7E0(a1);
    u8 v13 = *(u8 *)(v5+16);
    int v8;
    if (v13 <= 0x0F)
        v8 = sub_11E50(FDPS_AT(i32, 0x63F98), FDPS_AT(i32, 0x63F94), (intptr_t)v4, *(u8 *)(v5+18), 0, v9);
    else
        v8 = sub_13670(FDPS_AT(i32, 0x63F98), FDPS_AT(i32, 0x63F94), (intptr_t)v4, FDPS_AT(u8, v7), FDPS_AT(u8, v7+1), v13-16, v9);
    sub_10B20();
    j___delay(200);
    FDPS_AT(i32, 0x69CD0) = *(u8 *)(v5+18) + 2;
    if (v13 >= 0x10) {
        sub_1C2B0(a1, v4[0]);
        j___delay(200);
        for (int i = 64; i >= 0; --i) {
            sub_22F10((u8 *)PTR_LOAD(0x643CC), 0, 255, i, i, i);
            j___delay(4);
        }
        v13 -= 16;
        FDPS_AT(i32, 0x69CD0) = 6;
        intptr_t map = resu(FDPS_AT(u32, 0x69CB0));
        int v11 = *(i16 *)map, v12 = *(i16 *)(map+2);
        FDPS_AT(i32, 0x63F98) = (FDPS_AT(i32, 0x63F98) - FDPS_AT(i32, 0x69CD4)/24)*v13 + FDPS_AT(i32, 0x69CD4)/24;
        FDPS_AT(i32, 0x63F94) = v13*(FDPS_AT(i32, 0x63F94) - FDPS_AT(i32, 0x69CCC)/24) + FDPS_AT(i32, 0x69CCC)/24;
        if (FDPS_AT(i32, 0x63F98) < v11) { if (FDPS_AT(i32, 0x63F98)<0) FDPS_AT(i32,0x63F98)=0; }
        else FDPS_AT(i32, 0x63F98) = v11-1;
        if (FDPS_AT(i32, 0x63F94) < v12) { if (FDPS_AT(i32, 0x63F94)<0) FDPS_AT(i32,0x63F94)=0; }
        else FDPS_AT(i32, 0x63F94) = v12-1;
        FDPS_AT(i32, 0x6015C) = 20;
        sub_2D550(24*FDPS_AT(i32,0x63F98), 24*FDPS_AT(i32,0x63F94));
        FDPS_AT(i32, 0x69CD0) = 0;
        for (int i = 1; i < 9; ++i) sub_2BC40();
        sub_10B20();
        sub_2D7E0(v4[0]);
    } else sub_2D550(24*FDPS_AT(i32,0x63F98), 24*FDPS_AT(i32,0x63F94));
    sub_26270(a1, FDPS_AT(i32, 0x63F7C), v8, v4);
    FDPS_AT(i32, 0x69CEC) = 0;
    return 0;
}

/* sub_1A4A0: magical attack animation (451 lines verbatim). */
int sub_1A4A0(int a1, int a2, int a3, u8 *a4) {
    u32 v17[6], v18[6], v8[40], v9[40] = {0};
    memcpy(v17, FDPS_PTR(void, 0x18C80), sizeof v17);
    memcpy(v18, FDPS_PTR(void, 0x18C98), sizeof v18);
    memcpy(v8, FDPS_PTR(void, 0x18CB0), sizeof v8);
    if ((a2 >= 14 && a2 <= 22) || a2==10 || a2==11 || a2==24 || a2==33)
        return sub_288C0(a1, a2, a3, a4);
    FILE *f = fopen("FMer1.tmp", "rb");
    if (f) { fread(FDPS_PTR(void, 0x653F0), 1, 18432, f); fclose(f); }
    f = fopen("FMer2.tmp", "rb");
    if (f) { fread(FDPS_PTR(void, 0x643F0), 1, 4096, f); fclose(f); }
    FDPS_AT(u32, 0x64004) = (u32)sub_2A110("MISC.VFS", "FigBar.cel");
    FDPS_AT(u32, 0x64000) = (u32)(uintptr_t)fdps_malloc32(2500);
    for (int i = 0; i < 4; ++i)
        sub_2D930(FDPS_AT(u32,0x64004), i+4, FDPS_AT(u32,0x64000), 125, 0, 5*i, 0, 0);
    u8 *v37 = FDPS_PTR(u8, sub_2CFA0(a1));
    int v58 = v37[7];
    int v50 = (v37[6] != 0) ? 1 : -1;
    const char *prefix = (v37[6] != 0) ? "M" : "E";
    char name[32];
    snprintf(name, sizeof name, "%sB%02d.saf", prefix, a2);
    intptr_t v53 = sub_2A110("MISC.VFS", name);
    snprintf(name, sizeof name, "%sL%02d.saf", prefix, a2);
    intptr_t v55 = sub_2A110("MISC.VFS", name);
    snprintf(name, sizeof name, "%sE%02d.saf", prefix, a2);
    intptr_t v56 = sub_2A110("MISC.VFS", name);
    intptr_t v59 = 0;
    intptr_t v21 = 0;
    intptr_t v20a[3] = {0};
    if ((a2>=26&&a2<=31)||(a2>=33&&a2<=36)||(a2>=38&&a2<=39)||a2==13) {
        snprintf(name, sizeof name, "%sS%02d.saf", prefix, a2);
        v59 = sub_2A110("MISC.VFS", name); v21 = v59;
        sub_14540(v20a, 1);
    }
    snprintf(name, sizeof name, "Stand%03d.saf", v58);
    intptr_t v35 = sub_2A110("Fight.vfs", name);
    intptr_t v22a[3] = {0};
    sub_14540(v22a, 1);
    snprintf(name, sizeof name, "Magic%03d.saf", v58);
    intptr_t v34 = sub_2A110("Fight.vfs", name);
    intptr_t v26a[3] = {0};
    sub_14540(v26a, 1);
    sub_2B790(*v37, v37[1]);
    if (FDPS_AT(u8, 0x69D0B) != 0) --FDPS_AT(u8, 0x69D0B);
    snprintf(name, sizeof name, "Back%02d.saf", (u8)FDPS_AT(u8,0x69D0B));
    intptr_t v52 = sub_2A110("BackGrnd.vfs", name);
    for (int i = 0; i < a3; ++i) {
        intptr_t v38 = sub_2CFA0(a4[i]);
        snprintf(name, sizeof name, "Stand%03d.saf", FDPS_AT(u8, v38+7));
        v9[i] = (u32)sub_2A110("Fight.vfs", name);
    }
    u32 v25 = v9[0];
    intptr_t v24a[3] = {0};
    sub_14540(v24a, 1);
    sub_22F10((u8 *)PTR_LOAD(0x643E4), 0, 255, 0, 0, 0);
    sub_194C0(a1, *a4, 0, (int *)v22a, (int *)v24a, (int)v52);
    int v51 = *(u8 *)(sub_140E0(v55,0)+4);
    int v39 = *(u8 *)(sub_140E0(v34,0)+4);
    u32 v10[3] = {(u32)(uintptr_t)fdps_malloc32(86400), 368, 248};
    int v40=0, v43=0, v47=0, v11=24, v12=24, v41=0;
    u32 v13=0, v14=0;
    while (v26a[0] != (u32)v39) {
        memset((void *)v10[0],0,86400); v14=0; v13=(u32)v52; sub_14140(v10,0);
        v13=v25; v14=v24a[0]; sub_14140(v10,0);
        v13=(u32)v34; v14=v26a[0]; sub_14140(v10,1);
        sub_14540(v24a,0); sub_14540(v26a,2);
        sub_192F0((int)v10[0],368,a1); sub_192F0((int)v10[0],368,*a4);
        while ((fdps_platform_inp(986)&8)==0) ; while ((fdps_platform_inp(986)&8)!=0) ;
        sub_2F080((intptr_t)v10[0]+8856,368,655360,320,320,200);
        while (v40==FDPS_AT(i32,0x69D64)) ; v40=FDPS_AT(i32,0x69D64);
    }
    u32 v29=(u32)v53; intptr_t v28a[3]={0}; sub_14540(v28a,1);
    v41=0;
    while (v41==0) {
        memset((void *)v10[0],0,86400); v14=0; v13=(u32)v52; sub_14140(v10,0);
        v13=v25; v14=v24a[0]; sub_14140(v10,0);
        v13=(u32)v34; v14=v26a[0]; sub_14140(v10,1);
        v13=v29; v14=v28a[0]; sub_14140(v10,1);
        sub_14540(v24a,0); sub_14540(v26a,2); v41=sub_14540(v28a,0);
        sub_192F0((int)v10[0],368,a1); sub_192F0((int)v10[0],368,*a4);
        while ((fdps_platform_inp(986)&8)==0) ; while ((fdps_platform_inp(986)&8)!=0) ;
        sub_2F080((intptr_t)v10[0]+8856,368,655360,320,320,200);
        while (v40==FDPS_AT(i32,0x69D64)) ; v40=FDPS_AT(i32,0x69D64);
    }
    sub_28590(a1,a2);
    int v42=sub_144D0(v55);
    for (int i=0;i<v42;++i) if (*(u8 *)(sub_140E0(v55,i)+5)!=0) ++v43;
    if (v43==0) { printf("ERROR: No Hit Point !!!\n"); exit(1); }
    v29=(u32)v55; sub_14540(v28a,1);
    for (int i=0;i<a3;++i) {
        int j=0, v45=-1;
        intptr_t v57=sub_2CFA0(a4[i]);
        int v48=FDPS_AT(i16,v57+64);
        int v62=(sub_282F0(a1,a4[i],a2)==0);
        int v49=FDPS_AT(i16,v57+64);
        FDPS_AT(i16,v57+64)=(i16)v48;
        if (a2==13 && !v62) sub_28EB0(a4[i]);
        while (j<v43) {
            v47=(v47+1)%8;
            if (v28a[1]==0) {
                if (*(u8 *)(sub_140E0(v55,v28a[0])+5)!=0) {
                    ++j;
                    if (!v62) { v45=5; FDPS_AT(i16,v57+64)=(i16)(v48-j*(v48-v49)/v43); }
                }
            }
            memset((void *)v10[0],0,86400); v14=0; v13=(u32)v52; sub_14140(v10,0);
            if (v59!=0) {
                v13=(u32)v21; v14=v20a[0]; sub_14140(v10,0); sub_14540(v20a,0);
            }
            if (v45==-1) { v11=24; v12=24; }
            else { v11=24-v50*(int)v17[v45]; v12=24-v50*(int)v18[v45]; }
            v11=24; v12=24;
            v13=v25; v14=v24a[0]; int v16=v62?0:3; sub_14140(v10,0);
            v13=(u32)v34; v14=v26a[0]; sub_14140(v10,1);
            v13=v29; v14=v28a[0]; sub_14140(v10,1);
            sub_192F0((int)v10[0],368,a1); sub_192F0((int)v10[0],368,a4[i]);
            sub_14540(v24a,0); sub_14540(v26a,2);
            if (sub_14540(v28a,0)!=0) v28a[0]=v51;
            while ((fdps_platform_inp(986)&8)==0) ; while ((fdps_platform_inp(986)&8)!=0) ;
            sub_2F080((intptr_t)v10[0]+8856,368,655360,320,320,200);
            while (v40==FDPS_AT(i32,0x69D64)) ; v40=FDPS_AT(i32,0x69D64);
            if (v45!=-1) --v45;
        }
        if (a3-1 != i) {
            u32 v33=v25, v31=v24a[0], v32=v24a[1];
            v25=v9[i+1]; sub_14540(v24a,1);
            for (int j=15;j>=0;--j) {
                memset((void *)v10[0],0,86400); v11=24; v14=0; v13=(u32)v52;
                sub_192F0((int)v10[0],368,a1); sub_192F0((int)v10[0],368,*a4);
                sub_14140(v10,0);
                if (v59!=0) { v13=(u32)v21; v14=v20a[0]; sub_14140(v10,0); sub_14540(v20a,0); }
                v13=v33; v14=v31; sub_14140(v10,0);
                v11=24-v50*14*j; v13=v25; v14=v24a[0]; sub_14140(v10,0);
                v11=24; v13=v29; v14=v28a[0]; sub_14140(v10,1);
                v13=(u32)v34; v14=v26a[0]; sub_14140(v10,1);
                sub_14540(v24a,0); sub_14540(v26a,2);
                if (sub_14540(v28a,0)!=0) v28a[0]=v51;
                sub_192F0((int)v10[0],368,a1); sub_192F0((int)v10[0],368,a4[i]);
                while ((fdps_platform_inp(986)&8)==0) ; while ((fdps_platform_inp(986)&8)!=0) ;
                sub_2F080((intptr_t)v10[0]+8856,368,655360,320,320,200);
                while (v40==FDPS_AT(i32,0x69D64)) ; v40=FDPS_AT(i32,0x69D64);
            }
        }
    }
    for (int pass=0;pass<2;++pass) {
        if (pass==1) { v29=(u32)v56; sub_14540(v28a,1); }
        v41=0;
        while (v41==0) {
            memset((void *)v10[0],0,86400); v14=0; v13=(u32)v52; sub_14140(v10,0);
            if (pass==0 && v59!=0) { v13=(u32)v21; v14=v20a[0]; sub_14140(v10,0); sub_14540(v20a,0); }
            if (pass==0) {
                v13=v25; v14=v24a[0]; sub_14140(v10,0);
                v13=(u32)v34; v14=v26a[0]; sub_14140(v10,1);
            }
            v13=v29; v14=v28a[0]; sub_14140(v10,1);
            sub_14540(v24a,0); sub_14540(v26a,2); v41=sub_14540(v28a,0);
            sub_192F0((int)v10[0],368,a1); sub_192F0((int)v10[0],368,a4[a3-1]);
            while ((fdps_platform_inp(986)&8)==0) ; while ((fdps_platform_inp(986)&8)!=0) ;
            sub_2F080((intptr_t)v10[0]+8856,368,655360,320,320,200);
            while (v40==FDPS_AT(i32,0x69D64)) ; v40=FDPS_AT(i32,0x69D64);
        }
    }
    free((void *)v52); free((void *)v35);
    free((void *)FDPS_AT(u32,0x64004)); free((void *)FDPS_AT(u32,0x64000));
    free((void *)v34); free((void *)v10[0]); free((void *)v53); free((void *)v55); free((void *)v56);
    if (v59) free((void *)v59);
    for (int i=0;i<a3;++i) free((void *)v9[i]);
    memset(FDPS_PTR(void,0xA0000),0,64000);
    sub_22F10((u8 *)PTR_LOAD(0x643CC),0,255,0,0,0);
    f=fopen("Mer1.tmp","rb"); if(f){fread(FDPS_PTR(void,0x653F0),1,18432,f);fclose(f);}
    f=fopen("Mer2.tmp","rb"); if(f){fread(FDPS_PTR(void,0x643F0),1,4096,f);fclose(f);return 0;}
    return -1;
}

/* sub_13C90: execute the best spell selected by sub_13420 */
int sub_13C90(int a1, int a2) {
    u8 v4[32] = {0}, v5[12] = {0};
    intptr_t v8 = resu(FDPS_AT(u32, 0x63FF0)) + 7 * FDPS_AT(i32, 0x63F90);
    int v9 = (a2 != 0) ? *(u8 *)(v8+6) : (*(u8 *)(v8+6) == 0);
    if (FDPS_AT(i32, 0x63F88) < 6) return 0;
    sub_2D7E0(a1);
    int v6 = sub_11E50(FDPS_AT(i32,0x63F9C), FDPS_AT(i32,0x63FA0), (intptr_t)v4, *(u8 *)(v8+4), 0, v9);
    sub_10B20();
    FDPS_AT(i32, 0x69CD0) = *(u8 *)(v8+4) + 2;
    sub_2D550(24*FDPS_AT(i32,0x63F9C), 24*FDPS_AT(i32,0x63FA0));
    j___delay(200);
    FDPS_AT(i32, 0x69CD0) = 0;
    sub_2BC40();
    if (FDPS_AT(u8, 0x60010) == 1) sub_1A4A0(a1, FDPS_AT(i32,0x63F90), v6, v4);
    else sub_288C0(a1, FDPS_AT(i32,0x63F90), v6, v4);
    int v7 = sub_274B0((int)(intptr_t)v5);
    sub_1D690();
    sub_1D960(FDPS_AT(i32,0x63F74), v7, v5);
    FDPS_AT(i32, 0x69CEC) = 0;
    FDPS_AT(i32, 0x69CD0) = 0;
    return 1;
}

/* sub_12E50: AI physical-attack decision step */
int sub_12E50(int a1, int a2) {
    FDPS_AT(i32, 0x69CD0) = 0;
    sub_2D7E0(a1);
    sub_119E0(FDPS_AT(i32,0x63F80), FDPS_AT(i32,0x63F84), a1, a2);
    FDPS_AT(i32, 0x69CD0) = 1;
    sub_2D7E0(FDPS_AT(i32,0x63F74));
    sub_1C2B0(a1, FDPS_AT(i32,0x63F74));
    j___delay(100);
    FDPS_AT(i32, 0x69CEC) = 0;
    if (FDPS_AT(u8, 0x60010) != 0) {
        sub_18D50(a1, FDPS_AT(i32,0x63F74));
    } else {
        FDPS_AT(i32, 0x69CD0) = 0;
        sub_2BC40();
        FDPS_AT(i32, 0x69CD0) = 1;
        if (sub_137E0(a1, FDPS_AT(i32,0x63F74)) == 1)
            sub_1C2B0(FDPS_AT(i32,0x63F74), a1);
        int *v5 = sub_1CD90(a1, FDPS_AT(i32,0x63F74));
        int v3 = (sub_1C370(a1, FDPS_AT(i32,0x63F74), (u32 *)v5) != 0);
        if (v3 && sub_137E0(a1, FDPS_AT(i32,0x63F74)) == 1) {
            sub_1C2B0(a1, FDPS_AT(i32,0x63F74));
            sub_1C2B0(FDPS_AT(i32,0x63F74), a1);
            sub_1C370(FDPS_AT(i32,0x63F74), a1, (u32 *)(v5 + 8));
        }
    }
    u8 v4[32] = {0};
    int v6 = sub_26150((intptr_t)v4);
    sub_1D690();
    sub_1D960(FDPS_AT(i32,0x63F74), v6, v4);
    FDPS_AT(i32, 0x69CEC) = 15 * FDPS_AT(i32, 0x69CEC) / 10;
    sub_1DD00(FDPS_AT(i32,0x63F74));
    return 1;
}

/* sub_12C10: choose AI action from the 3 candidate scores */
int sub_12C10(int a1, int a2) {
    sub_12230(a1, a2); sub_13420(a1, a2); sub_13040(a1, a2);
    intptr_t v5 = sub_2CFA0(a1);
    intptr_t v6 = sub_2CFA0(FDPS_AT(i32,0x63F74));
    int v3 = FDPS_AT(u8, v5+52) & 0x40;
    int v4 = FDPS_AT(i16, v5+72) - FDPS_AT(i16, v6+74);
    int s78 = FDPS_AT(i32,0x63F78), s88 = FDPS_AT(i32,0x63F88), s8c = FDPS_AT(i32,0x63F8C);
    if (s78 >= 6 || s88 >= 6 || s8c >= 6) {
        intptr_t v7 = resu(FDPS_AT(u32, 0x63FF0)) + 7 * FDPS_AT(i32, 0x63F90);
        /* original goto chain: physical wins ties unless ranged flag/range fits */
        if (s78 > s88 && s78 > s8c) { sub_12E50(a1,a2); FDPS_AT(i32,0x69CD0)=0; return 1; }
        if (s78 != s88 || s88 <= s8c) {
            if (s78 != s8c || s8c <= s88) {
                if (s88 <= s78 || s88 < s8c) {
                    if (s8c <= s78 || s8c <= s88) { /* LABEL_33 */ }
                    else { sub_27150(a1,a2); }
                } else sub_13C90(a1,a2);
            } else if (v3 == 0) sub_27150(a1,a2);
            else sub_12E50(a1,a2);
        } else {
            if (FDPS_AT(i32,0x63F90) >= 18) {
                if (v3 != 0) sub_12E50(a1,a2);
                else sub_13C90(a1,a2);
            } else if (v4 > *(i16 *)v7) sub_12E50(a1,a2);
            else sub_13C90(a1,a2);
        }
        FDPS_AT(i32, 0x69CD0) = 0;
        return 1;
    }
    return 0;
}

/* sub_10010: unit AI state machine dispatch by ai-mode (unit+52 & 0xF) */
int sub_10010(int a1, int a2) {
    u8 *v3 = FDPS_PTR(u8, sub_2CFA0(a1));
    int result = FDPS_AT(u8, sub_2CFA0(a1)+5) & 1;
    if (result != 0) return result;  /* visible flag: skip AI */
    int v12 = v3[52] & 0xF;
    intptr_t v11 = v3[53], v13 = v3[54], v9 = v3[61];
    switch (v12) {
        case 0:
            if (!sub_12C10(a1,a2) && !sub_126B0(a1,a2) && !sub_127C0(a1,a2)) sub_120D0(a1);
            break;
        case 1:
            if (!sub_12C10(a1,a2) && !sub_126B0(a1,a2)) sub_120D0(a1);
            break;
        case 2:
            if (!sub_12C10(a1,a2) && !sub_12230(a1,a2)) sub_120D0(a1);
            break;
        case 3: {
            if (!sub_12C10(a1,a2)) {
                intptr_t v10 = 0;
                int v14 = sub_2D9B0((int)v11, &v10);
                if (v14 == -1) {
                    if (!sub_126B0(a1,a2) && !sub_127C0(a1,a2)) sub_120D0(a1);
                } else {
                    u8 *v4 = FDPS_PTR(u8, sub_2CFA0(v14));
                    sub_2D7E0(a1);
                    if (!sub_119E0(*v4, v4[1], a1, a2)) sub_120D0(a1);
                    FDPS_AT(i32, 0x69CD0) = 0;
                }
            }
            break;
        }
        case 4:
            FDPS_AT(i32, 0x69CD0) = 0;
            sub_2D7E0(a1);
            if (!sub_119E0((int)v11, (int)v13, a1, a2)) sub_120D0(a1);
            break;
        case 5: {
            if (!sub_12C10(a1,a2)) {
                FDPS_AT(i32, 0x69CD0) = 0;
                sub_2D7E0(a1);
                u8 v16 = 0, v17 = 0;
                if (FDPS_AT(u8, 0x640D8 + v9) != 0 || sub_13E10(v9, &v16) != 0) {
                    if (!sub_126B0(a1,a2) && !sub_127C0(a1,a2)) sub_120D0(a1);
                } else {
                    if (!sub_119E0(v16, FDPS_AT(u8, 0x640D8 + v9) ? 0 : v17, a1, a2)) sub_120D0(a1);
                    intptr_t v5 = sub_2CFA0(a1);
                    v17 = FDPS_AT(u8, FDPS_PTR(u8, FDPS_AT(u32,0x60144) + 3*v9 + 85));
                    if (FDPS_AT(u8, v5) == v16 && FDPS_AT(u8, v5+1) == v17) {
                        int nv11 = *(u8 *)(res_p(FDPS_AT(u32,0x6013C)) + 3*v9 + 83);
                        int nv13 = *(i16 *)(res_p(FDPS_AT(u32,0x6013C)) + 3*v9 + 84);
                        if (nv11 < 2) {
                            FDPS_AT(u8, v5+49) = (u8)nv11;
                            FDPS_AT(i16, v5+50) = (i16)nv13;
                            if (nv11 == 0) sub_25CF0(a1, nv13);
                        }
                        FDPS_AT(u8, 0x640D8 + v9) = 1;
                        sub_2E6A0();
                        FDPS_AT(u8, v5+52) = 7;
                        sub_2A1C0(0);  /* CHESS.WAV */
                    }
                }
            }
            break;
        }
        case 7: {
            FDPS_AT(i32, 0x69CD0) = 0;
            sub_2D7E0(a1);
            if (!sub_119E0((int)v11, (int)v13, a1, a2)) sub_120D0(a1);
            u8 *v6 = FDPS_PTR(u8, sub_2CFA0(a1));
            if (*v6 == v11 && v6[1] == v13) {
                u8 v15[4] = {(u8)a1,0,0,0};
                if (v6[7] >= 0x24 && v6[7] <= 0x27) sub_26DD0(1, (intptr_t)v15, "POISON.SAF");
                FDPS_AT(u8, sub_2CFA0(a1)+5) = 1;
            }
            break;
        }
        case 8:
            return result;
        case 9: {
            intptr_t v10 = 0;
            int v14 = sub_2D9B0((int)v11, &v10);
            if (v14 == -1) {
                if (!sub_12C10(a1,a2) && !sub_126B0(a1,a2) && !sub_127C0(a1,a2)) sub_120D0(a1);
            } else {
                u8 *v7 = FDPS_PTR(u8, sub_2CFA0(v14));
                sub_2D7E0(a1);
                if (!sub_119E0(*v7, v7[1], a1, a2) && !sub_12C10(a1,a2) &&
                    !sub_126B0(a1,a2) && !sub_127C0(a1,a2)) sub_120D0(a1);
            }
            break;
        }
        case 10:
            sub_13040(a1,a2);
            if (FDPS_AT(i32,0x63F8C) >= 6) sub_27150(a1,a2);
            sub_12230(a1,a2);
            if (FDPS_AT(i32,0x63F78) < 6) {
                if (!sub_126B0(a1,a2)) sub_120D0(a1);
                break;
            }
            sub_12E50(a1,a2);
            break;
        case 11:
            if (v3[7] >= 0x3C && v3[7] <= 0x3E) sub_10760();
            sub_13420(a1,a2);
            if (FDPS_AT(i32,0x63F88) >= 6) sub_13C90(a1,a2);
            sub_12230(a1,a2);
            if (FDPS_AT(i32,0x63F78) < 6) {
                if (!sub_126B0(a1,a2)) sub_120D0(a1);
                break;
            }
            sub_12E50(a1,a2);
            break;
        default: break;
    }
    u8 *v8 = FDPS_PTR(u8, sub_2CFA0(a1));
    sub_2DDC0(*v8, v8[1], 1);
    FDPS_AT(u8, 80*a1 + FDPS_AT(u32,0x69CD8) + 5) |= 0x80;
    return sub_2BC40();
}
