// sub_50B4C  @0x50B4C-0x50C02
// Hex-Rays decompilation, verbatim.
__int16 __fastcall sub_50B4C(int a1, int a2, int a3)
{
  int v3; // edx
  int v4; // ecx
  int v5; // edx

  if ( 2 * *(_WORD *)(a1 + 8) != 0 )
  {
    if ( 2 * *(_WORD *)(a2 + 8) != 0 )
    {
      v3 = (unsigned __int64)sub_5032F(a1, (_DWORD *)a2) >> 32;
      LOWORD(a1) = sub_50C02(a1: a3, a2: v3);
      LOBYTE(v5) = *(_BYTE *)(a3 + 9);
      if ( (v4 & 0x8000) != 0 )
      {
        if ( (char)v5 > 0 )
          LOWORD(a1) = sub_500FA(a1: a3, a2: v5, a3, a4: v4, a5: 560513589, a6: -921707870, a7: 49152);
      }
      else if ( (v5 & 0x80u) != 0 )
      {
        LOWORD(a1) = sub_500FA(a1: a3, a2: v5, a3, a4: v4, a5: 560513589, a6: -921707870, a7: 0x4000);
      }
    }
    else
    {
      LOWORD(a1) = *(_WORD *)(a1 + 8) & 0x8000 | 0x3FFF;
      *(_WORD *)(a3 + 8) = a1;
      *(_DWORD *)(a3 + 4) = -921707870;
      *(_DWORD *)a3 = 560513589;
    }
  }
  else if ( *(char *)(a2 + 9) >= 0 )
  {
    *(_WORD *)(a3 + 8) = 0;
    *(_DWORD *)(a3 + 4) = 0;
    *(_DWORD *)a3 = 0;
  }
  else
  {
    *(_WORD *)(a3 + 8) = 0x4000;
    *(_DWORD *)(a3 + 4) = -921707870;
    *(_DWORD *)a3 = 560513589;
  }
  return a1;
}
