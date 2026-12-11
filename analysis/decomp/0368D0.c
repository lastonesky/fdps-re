// sub_368D0  @0x368D0-0x36920
// Hex-Rays decompilation, verbatim.
int __cdecl sub_368D0(int a1, int a2, char a3)
{
  int result; // eax
  int v5; // [esp+4h] [ebp-4h]

  while ( 1 )
  {
    result = a1;
    if ( a1 > a2 )
      break;
    v5 = sub_2CFA0(a1);
    *(_BYTE *)(v5 + 52) = *(_BYTE *)(v5 + 52) & 0xF0 | a3;
    ++a1;
  }
  return result;
}
