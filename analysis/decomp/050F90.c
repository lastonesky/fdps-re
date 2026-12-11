// sub_50F90  @0x50F90-0x51161
// Hex-Rays decompilation, verbatim.
int __usercall sub_50F90@<eax>(int *a1@<eax>, _BYTE *a2@<ebp>)
{
  __int64 v3; // rax
  _BOOL1 v4; // cc
  int v5; // esi
  int v6; // edx
  unsigned __int64 v7; // rax
  int v8; // edx
  __int64 v9; // kr38_8
  unsigned __int64 v10; // rax
  unsigned __int64 v11; // rax
  int v12; // esi
  unsigned __int64 v13; // rax
  int v14; // esi
  __int64 v15; // rax
  int v16; // esi
  int result; // eax
  int v18; // edx
  signed int v19; // ecx
  unsigned int v20; // esi
  __int64 v21; // rax
  int v22; // edx
  int v23; // esi
  __int64 v24; // rax
  unsigned int v25; // [esp+4h] [ebp-20h]
  unsigned int v26; // [esp+4h] [ebp-20h]
  __int16 v27; // [esp+4h] [ebp-20h]
  unsigned int v28; // [esp+8h] [ebp-1Ch]
  unsigned int v29; // [esp+8h] [ebp-1Ch]
  int v30; // [esp+8h] [ebp-1Ch]
  int v31; // [esp+8h] [ebp-1Ch]
  int v32; // [esp+Ch] [ebp-18h]
  int v33; // [esp+Ch] [ebp-18h]
  int v34; // [esp+Ch] [ebp-18h]
  unsigned __int64 a3; // 0:kr08_8.8
  signed __int64 v36; // 0:kr10_8.8
  signed __int64 v37; // 0:kr18_8.8
  unsigned __int64 v38; // 0:kr20_8.8
  unsigned __int64 v39; // 0:kr28_8.8
  unsigned __int64 v40; // 0:kr30_8.8

  v32 = *((unsigned __int16 *)a1 + 4) - 16382;
  *((_WORD *)a1 + 4) = 16382;
  LODWORD(v3) = sub_5012A(a1: *(_QWORD *)a1, a2: 0x80000000, a3: 0xBFFE3FFE00000000LL);
  v4 = *((_WORD *)a1 + 4) <= 0x3FFEu;
  if ( *((_WORD *)a1 + 4) == 16382 )
    v4 = *(_QWORD *)a1 <= 0xB504F333F9DE6484LL;
  if ( v4 )
  {
    *(_QWORD *)a1 = v3;
    *((_WORD *)a1 + 4) = 16382;
    --v32;
  }
  else
  {
    LODWORD(v3) = sub_5012A(a1: v3, a2: 0x80000000, a3: 0xBFFE3FFE00000000LL);
  }
  v25 = HIDWORD(v3);
  v28 = v3;
  LODWORD(a3) = 0;
  HIDWORD(a3) = (unsigned __int16)(*((_WORD *)a1 + 4) - 1) | 0x3FFE0000;
  v5 = HIDWORD(a3) << 16;
  LOWORD(v5) = 16382;
  LODWORD(v36) = sub_5012A(a1: *(_QWORD *)a1, a2: 0x80000000, a3);
  HIDWORD(v36) = v5;
  LODWORD(v7) = sub_50359(a1: __PAIR64__(v25, v28), a2: v6, a3: v36, a4: a2);
  v26 = HIDWORD(v7);
  v29 = v7;
  v5 <<= 16;
  LOWORD(v5) = 16382;
  *a1 = sub_5052E(a1: v7, a2: HIDWORD(v7), a3: v7, a4: v5);
  a1[1] = v8;
  *((_WORD *)a1 + 4) = 16382;
  v9 = ((__int64 (*)(void))sub_5172C)();
  LOWORD(v5) = *((_WORD *)a1 + 4);
  v10 = sub_5172C(a1: *a1, a2: a1[1], a3: 2, a4: &word_50EEE);
  HIWORD(v5) = __ROL4__(v5, 16) >> 16;
  LOWORD(v5) = 16382;
  LODWORD(v37) = v9;
  HIDWORD(v37) = __ROL4__(v5, 16);
  LODWORD(v11) = sub_50359(a1: v10, a2: SHIDWORD(v9), a3: v37, a4: a2);
  HIWORD(v5) = __ROL4__(HIDWORD(v37), 16) >> 16;
  LOWORD(v5) = *((_WORD *)a1 + 4);
  v12 = __ROL4__(v5, 16);
  LODWORD(v13) = sub_5052E(a1: v11, a2: a1[1], a3: *a1, a4: v12);
  HIWORD(v12) = __ROL4__(v12, 16) >> 16;
  LOWORD(v12) = 16382;
  v14 = __ROL4__(v12, 16);
  LODWORD(v15) = sub_5052E(a1: v13, a2: v26, a3: v29, a4: v14);
  HIWORD(v14) = __ROL4__(v14, 16) >> 16;
  LOWORD(v14) = 16382;
  v16 = __ROL4__(v14, 16);
  LODWORD(v39) = v29;
  HIDWORD(v39) = v16;
  result = sub_5012A(a1: v15, a2: v26, a3: v39);
  v19 = v32;
  if ( v32 != 0 )
  {
    v33 = result;
    v30 = v18;
    v27 = v16;
    sub_506EE(a1: v19, a2: (int)a1);
    v20 = *((unsigned __int16 *)a1 + 4) | 0xBFF20000;
    LODWORD(v21) = sub_5052E(a1: *(_QWORD *)a1, a2: 0xDE8082E3, a3: 0x865435Cu, a4: v20);
    HIWORD(v20) = __ROL4__(v20, 16) >> 16;
    LOWORD(v20) = v27;
    LODWORD(v38) = v33;
    HIDWORD(v38) = __ROL4__(v20, 16);
    v34 = sub_5012A(a1: v21, a2: v30, a3: v38);
    v31 = v22;
    v23 = *((unsigned __int16 *)a1 + 4) | 0x3FFE0000;
    LODWORD(v24) = sub_5052E(a1: *(_QWORD *)a1, a2: 0xB1800000, a3: 0, a4: v23);
    HIWORD(v23) = __ROL4__(v23, 16) >> 16;
    LOWORD(v23) = WORD2(v38);
    v16 = __ROL4__(v23, 16);
    LODWORD(v40) = v34;
    HIDWORD(v40) = v16;
    result = sub_5012A(a1: v24, a2: v31, a3: v40);
  }
  *a1 = result;
  a1[1] = v18;
  *((_WORD *)a1 + 4) = v16;
  return result;
}
