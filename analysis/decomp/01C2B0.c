// sub_1C2B0  @0x1C2B0-0x1C369
// Hex-Rays decompilation, verbatim.
unsigned __int8 *__cdecl sub_1C2B0(int a1, int a2)
{
  unsigned __int8 *result; // eax
  unsigned __int8 *v3; // [esp+0h] [ebp-10h]
  unsigned __int8 *v4; // [esp+4h] [ebp-Ch]
  int v5; // [esp+8h] [ebp-8h]

  v3 = (unsigned __int8 *)sub_2CFA0(a1);
  v4 = (unsigned __int8 *)sub_2CFA0(a1: a2);
  v5 = abs(a1: *v3 - (unsigned int)*v4);
  if ( v5 <= (int)abs(a1: v3[1] - (unsigned int)v4[1]) )
  {
    result = v3;
    if ( v3[1] <= v4[1] )
      v3[3] = 0;
    else
      v3[3] = 2;
  }
  else
  {
    result = v3;
    if ( *v3 <= *v4 )
      v3[3] = 3;
    else
      v3[3] = 1;
  }
  return result;
}
