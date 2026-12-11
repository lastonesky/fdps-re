// sub_2DE50  @0x2DE50-0x2DEE2
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2DE50(int a1)
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  for ( i = 0; i < 16; ++i )
  {
    if ( *(unsigned __int8 *)(dword_6013C + 3 * i + 3) == dword_69CE8
      && *(unsigned __int8 *)(dword_6013C + 3 * i + 5) == a1 )
    {
      funcs_12A33[*(unsigned __int8 *)(dword_6013C + 3 * i + 4)](a1: 0);
    }
    result = i;
  }
  return result;
}
