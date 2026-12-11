// sub_1EA50  @0x1EA50-0x1EAC7
// Hex-Rays decompilation, verbatim.
unsigned int __cdecl sub_1EA50(_DWORD *a1)
{
  unsigned int result; // eax
  _BYTE v2[8]; // [esp+0h] [ebp-Ch] BYREF
  unsigned int i; // [esp+8h] [ebp-4h]

  sprintf(a1: v2, a2: "%d", dword_69CE8);
  for ( i = 0; ; ++i )
  {
    result = strlen(a1: v2);
    if ( result <= i )
      break;
    a1[6] = (unsigned __int8)v2[i] - 47;
    sub_14140(a1, a2: 0);
    a1[3] += 28;
  }
  return result;
}
