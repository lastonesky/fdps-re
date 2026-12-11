// sub_50C02  @0x50C02-0x50D65
// Hex-Rays decompilation, verbatim.
__int16 __usercall __spoils<> sub_50C02@<ax>(__int64 a1@<edx:eax>, int a2@<ecx>, _BYTE *ebp0@<ebp>, int a4@<esi>)
{
  int v4; // edi
  int v5; // edx
  unsigned __int16 v6; // ax
  _BOOL1 v7; // cc
  int v8; // edx
  __int64 v9; // rax
  unsigned __int64 v10; // rax
  int v11; // edx
  char v12; // cf
  int v13; // ecx
  int v15; // [esp-1Ch] [ebp-24h]
  int v16; // [esp-18h] [ebp-20h]
  int v17; // [esp-14h] [ebp-1Ch]
  int v18; // [esp-10h] [ebp-18h]
  int v19; // [esp-10h] [ebp-18h]
  signed __int64 a3; // 0:ebx.4,4:esi.4
  unsigned __int64 v21; // 0:ebx.4,4:esi.4

  v4 = a1;
  LOWORD(a2) = *(unsigned __int8 *)(a1 + 9);
  *(_BYTE *)(a1 + 9) = a2 & 0x7F;
  if ( *(_WORD *)(a1 + 8) == 0x3FFF && *(_DWORD *)(a1 + 4) == 0x80000000 && *(_DWORD *)a1 == 0 )
  {
    *(_DWORD *)a1 = 560513589;
    *(_DWORD *)(a1 + 4) = -921707870;
    LOBYTE(a1) = -2;
    BYTE1(a1) = a2 & 0x80 | 0x3F;
    *(_WORD *)(v4 + 8) = a1;
  }
  else
  {
    if ( *(__int16 *)(a1 + 8) >= 0x3FFF )
    {
      v18 = a2;
      LOWORD(a4) = *(_WORD *)(a1 + 8);
      LODWORD(a3) = *(_DWORD *)a1;
      HIDWORD(a3) = a4 << 16;
      WORD2(a3) = 0x3FFF;
      *(_DWORD *)a1 = sub_50359(a1: 0x8000000000000000LL, a2: *(_DWORD *)(a1 + 4), a3, a4: ebp0);
      *(_DWORD *)(v4 + 4) = v5;
      *(_WORD *)(v4 + 8) = 0x3FFF;
      a2 = v18;
      BYTE1(a2) = 2;
    }
    v6 = *(_WORD *)(v4 + 8);
    v7 = v6 <= 0x3FFDu;
    if ( v6 == 16381 )
      v7 = *(_QWORD *)v4 <= 0x8930A2F4F66AB09BLL;
    if ( !v7 )
    {
      v19 = a2;
      LODWORD(v21) = -1033546850;
      HIWORD(v21) = 0x3FFF;
      WORD2(v21) = *(_WORD *)(v4 + 8);
      v17 = sub_5012A(a1: *(_QWORD *)v4, a2: -575416510, a3: v21);
      v16 = v8;
      v15 = HIDWORD(v21);
      HIWORD(v21) = 0x3FFF;
      WORD2(v21) = *(_WORD *)(v4 + 8);
      LODWORD(v9) = sub_5052E(a1: *(_QWORD *)v4, a2: 0xDDB3D742, a3: 0xC265539E, a4: SHIDWORD(v21));
      LODWORD(v21) = 0;
      HIWORD(v21) = __ROL4__(HIDWORD(v21), 16) >> 16;
      WORD2(v21) = -16385;
      HIDWORD(v21) = __ROL4__(HIDWORD(v21), 16);
      LODWORD(v10) = sub_5012A(a1: v9, a2: 0x80000000, a3: v21);
      LODWORD(v21) = v15 << 16;
      LOWORD(v21) = WORD2(v21);
      HIDWORD(v21) = v21;
      LODWORD(v21) = v17;
      *(_DWORD *)v4 = sub_50359(a1: v10, a2: v16, a3: v21, a4: ebp0);
      *(_DWORD *)(v4 + 4) = v11;
      *(_WORD *)(v4 + 8) = WORD2(v21);
      a2 = v19;
      BYTE1(a2) = BYTE1(v19) | 1;
    }
    LOWORD(a1) = sub_5177E(a1: v4, a2: &word_50AF2, a3: 8, a4: a2);
    v12 = BYTE1(v13) & 1;
    BYTE1(v13) >>= 1;
    if ( v12 )
      a1 = sub_500FA(a1: v4, a2: SHIDWORD(a1), a3: v4, a4: v13, a5: 1805331491, a6: -2046127679, a7: 16382);
    v12 = BYTE1(v13) & 1;
    BYTE1(v13) >>= 1;
    if ( v12 )
    {
      LOWORD(a1) = sub_500FA(a1: v4, a2: SHIDWORD(a1), a3: v4, a4: v13, a5: 560513589, a6: -921707870, a7: 49151);
      *(_BYTE *)(v4 + 9) ^= 0x80u;
    }
    if ( (v13 & 0x80u) != 0 )
      *(_BYTE *)(v4 + 9) ^= 0x80u;
  }
  return a1;
}
