// sub_10B90  @0x10B90-0x10C26
// Hex-Rays decompilation, verbatim.
int __cdecl sub_10B90(int a1)
{
  int result; // eax
  int i; // [esp+0h] [ebp-10h]
  unsigned __int8 *v3; // [esp+Ch] [ebp-4h]

  v3 = (unsigned __int8 *)dword_69CD8;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= dword_60150 )
      break;
    if ( (v3[5] & 1) == 0 && (a1 == 0 && v3[6] != 0 || a1 != 0 && v3[6] == 0) )
      sub_10C30(a1: *v3, a2: v3[1]);
    v3 += 80;
  }
  return result;
}
