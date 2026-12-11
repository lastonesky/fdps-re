// __STOSB  @0x4C0F0-0x4C121
// Hex-Rays decompilation, verbatim.
int __fastcall _STOSB(int result, int a2, int a3, int a4)
{
  char v4; // [esp-4h] [ebp-4h]

  if ( a4 != 0 )
  {
    do
    {
      if ( (result & 3) == 0 )
        break;
      *(_BYTE *)result++ = a2;
      a2 = __ROR4__(a2, 8);
      --a4;
    }
    while ( a4 != 0 );
    result = _STOSD(a1: a4);
    if ( (v4 & 3) != 0 )
    {
      *(_BYTE *)result = a2;
      if ( (v4 & 3) != 1 )
      {
        *(_BYTE *)(result + 1) = BYTE1(a2);
        if ( (v4 & 3) != 2 )
          *(_BYTE *)(result + 2) = a2;
      }
    }
  }
  return result;
}
