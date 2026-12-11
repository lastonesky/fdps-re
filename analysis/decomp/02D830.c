// sub_2D830  @0x2D830-0x2D8DF
// Hex-Rays decompilation, verbatim.
int sub_2D830()
{
  unsigned __int8 *v1; // [esp+0h] [ebp-14h]
  int i; // [esp+Ch] [ebp-8h]

  v1 = (unsigned __int8 *)dword_69CD8;
  for ( i = 0; ; ++i )
  {
    if ( i >= dword_60150 )
      return -1;
    if ( dword_69CD4 / 24 == *v1 && dword_69CCC / 24 == v1[1] && sub_109B0(a1: i) == 0 )
      break;
    v1 += 80;
  }
  return i;
}
