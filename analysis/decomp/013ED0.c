// sub_13ED0  @0x13ED0-0x13FCA
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl sub_13ED0(_DWORD *a1)
{
  _DWORD *result; // eax
  int v2; // [esp+0h] [ebp-20h]
  int v3; // [esp+4h] [ebp-1Ch]
  int v4; // [esp+8h] [ebp-18h]
  int v5; // [esp+Ch] [ebp-14h]
  int v6; // [esp+18h] [ebp-8h]

  v6 = a1[5];
  v2 = *(unsigned __int16 *)(v6 + 7);
  v3 = *(unsigned __int16 *)(v6 + 9);
  v4 = a1[3];
  v5 = a1[4];
  result = a1;
  if ( *(unsigned __int16 *)(v6 + 32) > (int)a1[6] )
  {
    result = a1;
    if ( (int)a1[6] >= 0 && v4 > 0 )
    {
      result = (_DWORD *)(a1[1] - v2);
      if ( (int)result > v4 && v5 > 0 )
      {
        result = (_DWORD *)(a1[2] - v3);
        if ( (int)result > v5 )
          return (_DWORD *)sub_5664B(
                             a1: *(_DWORD *)(4 * a1[6] + *(_DWORD *)(v6 + 34) + v6) + v6,
                             a2: a1[1] * v5 + v4 + *a1,
                             a3: v2,
                             a4: v3,
                             a5: a1[1],
                             a6: a1[7],
                             a7: a1[8]);
      }
    }
  }
  return result;
}
