// sub_2EFD0  @0x2EFD0-0x2F074
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2EFD0(char a1, int a2, int a3, int a4, int a5)
{
  int result; // eax
  int i; // [esp+0h] [ebp-4h]

  while ( (inp(a1: 986) & 8) == 0 )
    ;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= a5 )
      break;
    outp(a1: 968, a2: a1 + i);
    outp(a1: 969, a2: *(_BYTE *)(i + a2));
    outp(a1: 969, a2: *(_BYTE *)(i + a3));
    outp(a1: 969, a2: *(_BYTE *)(i + a4));
  }
  return result;
}
