// sub_2CFD0  @0x2CFD0-0x2D059
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2CFD0(int a1)
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]
  int j; // [esp+0h] [ebp-4h]

  byte_6014C = 1;
  for ( i = 0; i < dword_60150; ++i )
    sub_2CB30(a1: i, a2: a1);
  byte_6014C = 0;
  for ( j = 0; ; ++j )
  {
    result = j;
    if ( j >= dword_60150 )
      break;
    sub_2CB30(a1: j, a2: a1);
  }
  return result;
}
