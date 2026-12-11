// sub_5146C  @0x5146C-0x51640
// Hex-Rays decompilation, verbatim.
int __fastcall sub_5146C(int a1, int a2, int ebx0, int a4)
{
  int v5; // esi
  _BOOL1 v6; // zf
  unsigned __int16 v7; // bx
  int v8; // ecx
  signed __int64 v9; // rax
  _BOOL1 v10; // cf
  __int16 v11; // bx
  int v12; // esi
  __int64 v13; // rax
  unsigned __int64 v14; // rax
  __int32 v15; // edx
  __int64 v16; // rax
  unsigned __int64 v17; // rax
  __int64 v18; // rax
  __int64 v19; // rax
  __int32 v20; // edx
  unsigned __int64 v21; // rax
  int v22; // eax
  int v23; // edx
  unsigned int v24; // ecx
  int (*v25)(); // esi
  int v26; // eax
  __int16 v27; // t0
  __int32 v29; // [esp-2Ch] [ebp-38h] BYREF
  __int32 v30; // [esp-28h] [ebp-34h] BYREF
  __int32 v31; // [esp-24h] [ebp-30h] BYREF
  __int32 v32; // [esp-20h] [ebp-2Ch] BYREF
  __int32 v33; // [esp-1Ch] [ebp-28h] BYREF
  int (*v34)(); // [esp-18h] [ebp-24h] BYREF
  int v35; // [esp-14h] [ebp-20h]
  int v36; // [esp-10h] [ebp-1Ch]
  int v37; // [esp-8h] [ebp-14h]
  unsigned __int64 a3; // 0:ebx.4,4:esi.4

  v37 = a4;
  v5 = 0;
  LOWORD(a4) = *(_WORD *)(a1 + 8);
  *(_BYTE *)(a1 + 9) &= ~0x80u;
  v6 = *(_WORD *)(a1 + 8) == 0;
  if ( *(_WORD *)(a1 + 8) == 0 )
    v6 = *(_QWORD *)a1 == 0;
  if ( v6 )
  {
    v8 = 0;
  }
  else
  {
    if ( (a4 & 0x8000u) != 0 )
    {
      v5 = -1;
      sub_500FA(a1, a2, a3: a1, a4, a5: 0, a6: 0x80000000, a7: 49151);
      *(_BYTE *)(a1 + 9) ^= 0x80u;
    }
    v7 = *(_WORD *)(a1 + 8) + 4;
    v8 = 0;
    v9 = *(_QWORD *)a1;
    while ( v7 >= 0x3FFFu )
    {
      v10 = __CFADD__(v9, v9);
      v9 *= 2LL;
      v8 += v10 + v8;
      --v7;
    }
    if ( v9 != 0 )
    {
      while ( v9 >= 0 )
      {
        v9 *= 2LL;
        --v7;
      }
      v11 = v7 - 4;
    }
    else
    {
      v11 = 0;
    }
    *(_QWORD *)a1 = v9;
    *(_WORD *)(a1 + 8) = v11;
  }
  v36 = v5;
  v35 = v8;
  LOWORD(v5) = *(_WORD *)(a1 + 8);
  v12 = v5 << 16;
  LOWORD(v12) = *(_WORD *)(a1 + 8);
  LODWORD(v13) = sub_5052E(a1: *(_QWORD *)a1, a2: *(_DWORD *)(a1 + 4), a3: *(_DWORD *)a1, a4: v12);
  v33 = HIDWORD(v13);
  v34 = (int (*)())v13;
  v32 = v12;
  LODWORD(a3) = 468852620;
  HIDWORD(a3) = (unsigned __int16)v12 | 0x40030000;
  LODWORD(v14) = _InterlockedExchange((volatile __int32 *)&v34, sub_5012A(a1: v13, a2: -1501390215, a3));
  HIDWORD(v14) = _InterlockedExchange(&v33, v15);
  HIDWORD(a3) = (unsigned __int16)_InterlockedExchange(&v32, SHIDWORD(a3)) | 0x3FFA0000;
  LODWORD(v16) = sub_5052E(a1: v14, a2: 0xEC96F0D6, a3: 0x9D7BFDBu, a4: SHIDWORD(a3));
  LODWORD(a3) = -449388153;
  HIDWORD(a3) = WORD2(a3) | 0x40010000;
  LODWORD(v17) = sub_5012A(a1: v16, a2: -422247142, a3);
  HIWORD(a3) = __ROL4__(HIDWORD(a3), 16) >> 16;
  WORD2(a3) = *(_WORD *)(a1 + 8);
  HIDWORD(a3) = __ROL4__(HIDWORD(a3), 16);
  LODWORD(v18) = sub_5052E(a1: v17, a2: *(_DWORD *)(a1 + 4), a3: *(_DWORD *)a1, a4: SHIDWORD(a3));
  v30 = HIDWORD(v18);
  v31 = v18;
  v29 = HIDWORD(a3);
  HIWORD(a3) = __ROL4__(HIDWORD(a3) ^ 0x8000, 16) >> 16;
  WORD2(a3) = v32;
  HIDWORD(a3) = __ROL4__(HIDWORD(a3), 16);
  LODWORD(a3) = v34;
  LODWORD(v19) = _InterlockedExchange(&v31, sub_5012A(a1: v18, a2: v33, a3));
  HIDWORD(v19) = _InterlockedExchange(&v30, v20);
  HIWORD(a3) = __ROL4__(_InterlockedExchange(&v29, SHIDWORD(a3)), 16) >> 16;
  WORD2(a3) = v32;
  HIDWORD(a3) = __ROL4__(HIDWORD(a3), 16);
  LODWORD(a3) = v34;
  LODWORD(v21) = sub_5012A(a1: v19, a2: v33, a3);
  HIWORD(a3) = __ROL4__(HIDWORD(a3), 16) >> 16;
  WORD2(a3) = v29;
  HIDWORD(a3) = __ROL4__(HIDWORD(a3), 16);
  LODWORD(a3) = v31;
  v22 = sub_50359(a1: v21, a2: v30, a3, a4: &v32);
  *(_DWORD *)a1 = v22;
  *(_DWORD *)(a1 + 4) = v23;
  *(_WORD *)(a1 + 8) = WORD2(a3);
  v24 = v35;
  v25 = sub_51444;
  while ( v24 != 0 )
  {
    v10 = v24 & 1;
    v24 >>= 1;
    if ( v10 )
    {
      v35 = v24;
      v34 = v25;
      LOWORD(v22) = *(_WORD *)(a1 + 8);
      v26 = v22 << 16;
      LOWORD(v26) = *((_WORD *)v25 + 4);
      v27 = v26;
      v22 = sub_5052E(a1: *(_QWORD *)v25, a2: *(_DWORD *)(a1 + 4), a3: *(_DWORD *)a1, a4: v26);
      *(_DWORD *)a1 = v22;
      *(_DWORD *)(a1 + 4) = v23;
      *(_WORD *)(a1 + 8) = v27;
      v25 = v34;
      v24 = v35;
    }
    v25 = (int (*)())((char *)v25 + 10);
  }
  *(_WORD *)(a1 + 8) += v36;
  return sub_500FA(a1, a2: v23, a3: a1, a4: 0, a5: 0, a6: 0x80000000, a7: 49151);
}
