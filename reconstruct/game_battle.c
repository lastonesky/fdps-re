/* RECONSTRUCTED (exact, including original memory layout)
 * source: ../analysis/decomp/02B790.c (sub_2B790 @0x2B790-0x2B86B)
 *         ../analysis/decomp/010DE0.c (sub_10DE0 @0x10DE0-0x1145B)
 *         ../analysis/decomp/02CFA0.c (sub_2CFA0 @0x2CFA0-0x2CFC5)
 *         ../analysis/decomp/0109B0.c (sub_109B0 @0x109B0-0x109E5)
 *
 * The original two-byte grid cells ([flags,dist]), the 400-entry x/y queue
 * banks and the 0x69D0x terrain globals are preserved verbatim. The old
 * host/fdps_battle.c used a rewritten FIFO plus a direct attr[] cost and is
 * NOT equivalent (the original reads cost_table[byte_69D09] via a1). */

#include "fdps_orig.h"

i16 sub_2B790(int a1, int a2) {
    /* mpl/attr/grid2 hold real resource pointers (sub_2A110 -> malloc32);
     * grid (0x60144) holds a LINEAR slot into the emulated image. */
    u8 *mpl   = (u8 *)(intptr_t)FDPS_AT(u32, A_MPL_PTR);
    u8 *attr  = (u8 *)(intptr_t)FDPS_AT(u32, A_ATTR_PTR);
    u8 *grid  = FDPS_PTR(u8, FDPS_AT(u32, A_GRID));
    u8 *grid2 = (u8 *)(intptr_t)FDPS_AT(u32, A_GRID2);
    int v3 = *(i16 *)(mpl + 7);

    FDPS_AT(u16, A_TILE) = *(u16 *)(mpl + 2 * (a1 + v3 * a2) + 11);
    u16 tile = FDPS_AT(u16, A_TILE);
    FDPS_AT(u8, A_TERRAIN_COST)  = attr[4 * tile + 17 + 2];
    FDPS_AT(u8, A_TERRAIN_FLAG0) = attr[4 * tile + 17];
    FDPS_AT(u8, A_TERRAIN_FLAG1) = attr[4 * tile + 17 + 1];
    FDPS_AT(u8, A_TERRAIN_FLAG3) = attr[4 * tile + 17 + 3];
    FDPS_AT(u8, A_CELL_FLAG)     = grid[2 * (a1 + v3 * a2) + 5];
    i16 result = *(u8 *)(grid2 + a1 + *(i16 *)(grid2 + 7) * a2 + 16);
    FDPS_AT(u16, A_TERRAIN_RESULT) = (u8)result;
    return result;
}

int sub_2CFA0(int a1) {
    return 80 * a1 + (int)FDPS_AT(u32, A_MAN_DATA);
}

int sub_109B0(int a1) {
    return FDPS_PTR(u8, sub_2CFA0(a1))[5] & 1;
}

int sub_10DE0(u8 *a1, int a2, int a3, int a4) {
    int result;
    int i, v6, v7, v8 = 0, v9 = 0, v10 = 0, v11 = 0;
    u8 *v12;
    intptr_t v13;
    int v14, v15, v16;
    u8 v17[4] = {0, 0, 0, 0};
    int v18, v19, v20;
    u8 v21 = 0;

    u8 *grid = FDPS_PTR(u8, FDPS_AT(u32, A_GRID));
    u8 *qx   = FDPS_PTR(u8, A_QX);
    u8 *qy   = FDPS_PTR(u8, A_QY);

    v14 = *(i16 *)grid;
    v15 = *(i16 *)(grid + 2);
    v16 = 2 * v14;
    v13 = (intptr_t)(grid + 4);
    *(u8 *)(grid + 4 + 2 * a2 + 2 * v14 * a3 + 1) = 0;
    qx[400 * v21] = (u8)a2;
    qy[400 * v21] = (u8)a3;
    *(u16 *)&v17[2 * v21] = 1;

    while (1) {
        result = 2 * v21;
        if (*(u16 *)&v17[result] == 0) break;
        v6 = v21;
        v7 = v21 ^ 1;
        *(u16 *)&v17[2 * v7] = 0;
        for (i = 0; *(i16 *)&v17[2 * v6] > i; ++i) {
            v12 = (u8 *)((intptr_t)v16 * (u8)qy[400 * v6 + i]
                         + 2 * (u8)qx[400 * v6 + i] + v13);
            v18 = v12[1];
            if (qy[400 * v6 + i] != 0) {
                v19 = v12[-2 * v14];
                v20 = v12[-v16 + 1];
                sub_2B790((u8)qx[400 * v6 + i], (u8)qy[400 * v6 + i] - 1);
                v8 = *(u8 *)(a1 + (u8)FDPS_AT(u8, A_TERRAIN_COST)) + v18;
                if (v8 <= a4 && (v19 & 0x40) == 0 && v8 < v20) {
                    if ((v19 & 0x80) != 0) v8 = (v8 & ~0xFF) | a4;
                    v12[-v16 + 1] = (u8)v8;
                    qx[400 * v7 + *(u16 *)&v17[2 * v7]] = qx[400 * v6 + i];
                    qy[400 * v7 + *(u16 *)&v17[2 * v7]] = (u8)(qy[400 * v6 + i] - 1);
                    *(u16 *)&v17[2 * v7] = *(u16 *)&v17[2 * v7] + 1;
                }
            }
            if ((u8)qx[400 * v6 + i] < v14 - 1) {
                v19 = v12[2];
                v20 = v12[3];
                sub_2B790((u8)qx[400 * v6 + i] + 1, (u8)qy[400 * v6 + i]);
                v9 = *(u8 *)(a1 + (u8)FDPS_AT(u8, A_TERRAIN_COST)) + v18;
                if (v9 <= a4 && (v19 & 0x40) == 0 && v9 < v20) {
                    if ((v19 & 0x80) != 0) v9 = (v9 & ~0xFF) | a4;
                    v12[3] = (u8)v9;
                    qx[400 * v7 + *(u16 *)&v17[2 * v7]] = (u8)(qx[400 * v6 + i] + 1);
                    qy[400 * v7 + *(u16 *)&v17[2 * v7]] = qy[400 * v6 + i];
                    *(u16 *)&v17[2 * v7] = *(u16 *)&v17[2 * v7] + 1;
                }
            }
            if ((u8)qy[400 * v6 + i] < v15 - 1) {
                v19 = v12[v16];
                v20 = v12[v16 + 1];
                sub_2B790((u8)qx[400 * v6 + i], (u8)qy[400 * v6 + i] + 1);
                v10 = *(u8 *)(a1 + (u8)FDPS_AT(u8, A_TERRAIN_COST)) + v18;
                if (v10 <= a4 && (v19 & 0x40) == 0 && v10 < v20) {
                    if ((v19 & 0x80) != 0) v10 = (v10 & ~0xFF) | a4;
                    v12[v16 + 1] = (u8)v10;
                    qx[400 * v7 + *(u16 *)&v17[2 * v7]] = qx[400 * v6 + i];
                    qy[400 * v7 + *(u16 *)&v17[2 * v7]] = (u8)(qy[400 * v6 + i] + 1);
                    *(u16 *)&v17[2 * v7] = *(u16 *)&v17[2 * v7] + 1;
                }
            }
            if (qx[400 * v6 + i] != 0) {
                v19 = *(v12 - 2);
                v20 = *(v12 - 1);
                sub_2B790((u8)qx[400 * v6 + i] - 1, (u8)qy[400 * v6 + i]);
                v11 = *(u8 *)(a1 + (u8)FDPS_AT(u8, A_TERRAIN_COST)) + v18;
                if (v11 <= a4 && (v19 & 0x40) == 0 && v11 < v20) {
                    if ((v19 & 0x80) != 0) v11 = (v11 & ~0xFF) | a4;
                    *(v12 - 1) = (u8)v11;
                    qx[400 * v7 + *(u16 *)&v17[2 * v7]] = (u8)(qx[400 * v6 + i] - 1);
                    qy[400 * v7 + *(u16 *)&v17[2 * v7]] = qy[400 * v6 + i];
                    *(u16 *)&v17[2 * v7] = *(u16 *)&v17[2 * v7] + 1;
                }
            }
        }
        v21 = (u8)v7;
    }
    return result;
}
