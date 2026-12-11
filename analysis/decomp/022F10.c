// sub_22F10  @0x22F10-0x23017
// Hex-Rays decompilation, verbatim.
int __cdecl sub_22F10(unsigned __int8 *a1, int a2, int a3, int a4, int a5, int a6)
{
  int result; // eax
  int v8; // [esp+4h] [ebp-4h]
  int v9; // [esp+4h] [ebp-4h]
  int v10; // [esp+4h] [ebp-4h]

  while ( 1 )
  {
    result = a2;
    if ( a2 > a3 )
      break;
    outp(a1: 968, a2);
    v8 = *a1 + a4;
    if ( v8 <= 63 )
    {
      if ( v8 < 0 )
        LOBYTE(v8) = 0;
      outp(a1: 969, a2: v8);
    }
    else
    {
      outp(a1: 969, a2: 63);
    }
    v9 = a1[1] + a5;
    if ( v9 <= 63 )
    {
      if ( v9 < 0 )
        LOBYTE(v9) = 0;
      outp(a1: 969, a2: v9);
    }
    else
    {
      outp(a1: 969, a2: 63);
    }
    v10 = a1[2] + a6;
    if ( v10 <= 63 )
    {
      if ( v10 < 0 )
        LOBYTE(v10) = 0;
      outp(a1: 969, a2: v10);
    }
    else
    {
      outp(a1: 969, a2: 63);
    }
    a1 += 3;
    ++a2;
  }
  return result;
}
