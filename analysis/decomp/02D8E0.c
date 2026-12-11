// sub_2D8E0  @0x2D8E0-0x2D927
// Hex-Rays decompilation, verbatim.
int sub_2D8E0()
{
  int result; // eax
  int i; // [esp+0h] [ebp-8h]

  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= dword_60150 )
      break;
    *(_BYTE *)(80 * i + dword_69CD8 + 5) &= ~0x80u;
  }
  return result;
}
