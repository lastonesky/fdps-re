// sub_51228  @0x51228-0x5141F
// Hex-Rays decompilation, verbatim.
int __usercall sub_51228@<eax>(int a1@<eax>, int a2@<esi>)
{
  int v2; // eax
  int v3; // edx
  int v4; // ecx
  char v5; // al
  int v6; // edi
  int v7; // esi
  __int16 v8; // ax
  int v9; // ecx
  __int16 v10; // ax
  int v11; // eax
  int v12; // edx
  unsigned __int64 v13; // rax
  unsigned __int64 v14; // kr00_8
  __int16 v16; // [esp-4h] [ebp-1Ch]
  int v18; // [esp+0h] [ebp-18h]
  __int16 v20; // [esp+4h] [ebp-14h]
  __int64 v21; // [esp+Ch] [ebp-Ch]
  __int16 v22; // [esp+14h] [ebp-4h]
  _DWORD savedregs[5]; // [esp+18h] [ebp+0h] BYREF

  LOWORD(v7) = *(_WORD *)(a1 + 8);
  v2 = sub_50DCB(a1: *(_QWORD *)a1, a2: 0xC90FDAA2, a3: 0x2168C235u, a4: 16382, a5: v7);
  v4 = a1;
  *(_DWORD *)a1 = v2;
  *(_DWORD *)(a1 + 4) = v3;
  *(_WORD *)(a1 + 8) = v7;
  v5 = -2;
  v6 = a1;
  HIWORD(v7) = HIWORD(a2);
  if ( *(char *)(a1 + 9) < 0 )
  {
    v3 = (unsigned __int64)sub_500FA(a1, a2: v3, a3: a1, a4: a1, a5: 560513589, a6: -921707870, a7: 16382) >> 32;
    v5 = -3;
  }
  HIBYTE(v8) = a2;
  LOBYTE(v8) = ((a2 & 2) + v5) & 7;
  v20 = v8;
  if ( (v8 & 1) != 0 )
  {
    sub_500FA(a1: v6, a2: v3, a3: v6, a4: v4, a5: 560513589, a6: -921707870, a7: 49150);
    *(_BYTE *)(v6 + 9) ^= 0x80u;
  }
  v9 = (unsigned __int16)(*(_WORD *)(v6 + 8) - 16382);
  if ( (__int16)v9 >= -32 )
  {
    if ( (v9 & 0x8000u) == 0 )
      LOWORD(v9) = 0;
    LOWORD(v9) = -(__int16)v9;
    if ( (__int16)v9 > 8 )
      LOWORD(v9) = 8;
    LOWORD(v9) = word_51216[v9];
    v18 = v9;
    HIBYTE(v10) = HIBYTE(v20);
    LOBYTE(v10) = (v20 + 1) & 2;
    if ( (_BYTE)v10 != 0 || HIBYTE(v20) == 1 )
    {
      v16 = v10;
      LOWORD(v7) = *(_WORD *)(v6 + 8);
      v7 <<= 16;
      LOWORD(v7) = *(_WORD *)(v6 + 8);
      v11 = sub_5052E(a1: *(_QWORD *)v6, a2: *(_DWORD *)(v6 + 4), a3: *(_DWORD *)v6, a4: v7);
      v21 = sub_5172C(a1: v11, a2: v12, a3: 8 - v18, a4: (char *)dword_511BC + 10 * v18);
      v22 = v7;
      v10 = v16;
    }
    if ( (_BYTE)v10 == 0 || HIBYTE(v10) == 1 )
      sub_5177E(a1: v6, a2: &word_51162[5 * v18], a3: 8 - v18, a4: 10 * v18);
  }
  else
  {
    v21 = 0x8000000000000000LL;
    v22 = 0x3FFF;
  }
  if ( (((_BYTE)v20 + 1) & 2) != 0 )
  {
    v13 = v21;
    LOWORD(v7) = v22;
  }
  else
  {
    v13 = *(_QWORD *)v6;
    LOWORD(v7) = *(_WORD *)(v6 + 8);
  }
  if ( (v20 & 4) != 0 )
    LOWORD(v7) = v7 ^ 0x8000;
  if ( HIBYTE(v20) == 1 )
  {
    HIWORD(v7) = __ROL4__(v7, 16) >> 16;
    if ( (((_BYTE)v20 + 3) & 2) != 0 )
    {
      v14 = v21;
      LOWORD(v7) = v22;
    }
    else
    {
      LOWORD(v7) = *(_WORD *)(v6 + 8);
      v14 = *(_QWORD *)v6;
    }
    if ( (((_BYTE)v20 + 2) & 4) != 0 )
      v7 ^= 0x8000u;
    v7 = __ROL4__(v7, 16);
    if ( v14 != 0 || (v7 & 0x7FFF0000) != 0 )
    {
      LODWORD(v13) = sub_50359(a1: v13, a2: SHIDWORD(v14), a3: __SPAIR64__(v7, v14), a4: savedregs);
    }
    else
    {
      v13 = 0x8000000000000000LL;
      LOWORD(v7) = v7 | 0x7FFF;
    }
  }
  *(_QWORD *)v6 = v13;
  *(_WORD *)(v6 + 8) = v7;
  return v13;
}
