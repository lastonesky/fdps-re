// sub_1D5A0  @0x1D5A0-0x1D683
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl sub_1D5A0(_DWORD *a1, int a2)
{
  unsigned __int8 *v2; // eax
  _DWORD *result; // eax

  v2 = (unsigned __int8 *)sub_2CFA0(a1: a2);
  *a1 = 24 * *v2 - dword_69CE4 + 4;
  a1[1] = 24 * v2[1] - dword_69CE0;
  if ( v2[3] >= 2u )
  {
    if ( a1[1] + 22 < 195 )
      a1[1] += 22;
    else
      a1[1] += 5;
    result = a1;
    if ( *a1 - 44 > 4 )
      *a1 -= 44;
    else
      *a1 += 28;
  }
  else
  {
    if ( a1[1] - 16 > 4 )
      a1[1] -= 16;
    else
      a1[1] += 5;
    result = a1;
    if ( *a1 + 69 < 315 )
      *a1 += 24;
    else
      *a1 -= 45;
  }
  return result;
}
