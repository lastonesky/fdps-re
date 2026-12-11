// sub_36860  @0x36860-0x368C5
// Hex-Rays decompilation, verbatim.
int __cdecl sub_36860(char a1)
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= dword_64114 )
      break;
    if ( sub_25210(a1: i) != 8 && (dword_69CF4 < 23 || i != 3) )
      sub_25CF0(a1: i, a2: a1);
  }
  return result;
}
