// sub_1CAD0  @0x1CAD0-0x1CD8F
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1CAD0(int a1, int a2, int a3, int a4, int a5, int a6)
{
  int v7; // [esp+0h] [ebp-4h]

  v7 = 258 * a3 + dword_643A4;
  if ( a4 < 0 )
    a4 = 0;
  if ( a5 != 0 )
  {
    if ( a5 == 1 )
    {
      sub_300F0(a1: v7, a2: 43, a3: a1, a4: a2, a5: a1, a6: a2, a7: 2, a8: 6, a9: dword_653F0, a10: byte_643F0, a11: a6);
      if ( a4 > 0 )
        sub_300F0(
          a1: v7 + 2,
          a2: 43,
          a3: a1 + 2,
          a4: a2,
          a5: a1 + 2,
          a6: a2,
          a7: a4,
          a8: 6,
          a9: dword_653F0,
          a10: byte_643F0,
          a11: a6);
      sub_300F0(
        a1: a4 + dword_643A4 + 2,
        a2: 43,
        a3: a4 + a1 + 2,
        a4: a2,
        a5: a4 + a1 + 2,
        a6: a2,
        a7: 41 - a4,
        a8: 6,
        a9: dword_653F0,
        a10: byte_643F0,
        a11: a6);
      return sub_300F0(
               a1: v7 + 41,
               a2: 43,
               a3: a1 + 41,
               a4: a2,
               a5: a1 + 41,
               a6: a2,
               a7: 2,
               a8: 6,
               a9: dword_653F0,
               a10: byte_643F0,
               a11: a6);
    }
    else
    {
      sub_2FEB0(a1: v7, a2: 43, a3: a1, a4: a2, a5: 2, a6: 6, a7: dword_653F0, a8: byte_643F0, a9: a5, a10: a6);
      if ( a4 > 0 )
        sub_2FEB0(
          a1: v7 + 2,
          a2: 43,
          a3: a1 + 2,
          a4: a2,
          a5: a4,
          a6: 6,
          a7: dword_653F0,
          a8: byte_643F0,
          a9: a5,
          a10: a6);
      sub_2FEB0(
        a1: a4 + dword_643A4 + 2,
        a2: 43,
        a3: a4 + a1 + 2,
        a4: a2,
        a5: 41 - a4,
        a6: 6,
        a7: dword_653F0,
        a8: byte_643F0,
        a9: a5,
        a10: a6);
      return sub_2FEB0(
               a1: v7 + 41,
               a2: 43,
               a3: a1 + 41,
               a4: a2,
               a5: 2,
               a6: 6,
               a7: dword_653F0,
               a8: byte_643F0,
               a9: a5,
               a10: a6);
    }
  }
  else
  {
    sub_2F120(a1: v7, a2: 43, a3: a1, a4: a2, a5: 2, a6: 6);
    if ( a4 > 0 )
      sub_2F120(a1: v7 + 2, a2: 43, a3: a1 + 2, a4: a2, a5: a4, a6: 6);
    sub_2F120(a1: a4 + dword_643A4 + 2, a2: 43, a3: a4 + a1 + 2, a4: a2, a5: 41 - a4, a6: 6);
    return sub_2F120(a1: v7 + 41, a2: 43, a3: a1 + 41, a4: a2, a5: 2, a6: 6);
  }
}
