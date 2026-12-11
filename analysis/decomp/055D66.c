// stpcpy  @0x55D66-0x55D7F
// Hex-Rays decompilation, verbatim.
int __cdecl stpcpy(__int64 a1)
{
  char v2; // bl

  while ( 1 )
  {
    v2 = *(_BYTE *)HIDWORD(a1);
    *(_BYTE *)a1 = *(_BYTE *)HIDWORD(a1);
    if ( v2 == 0 )
      break;
    LODWORD(a1) = a1 + 1;
    ++HIDWORD(a1);
  }
  return a1;
}
