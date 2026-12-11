// sub_55C7F  @0x55C7F-0x55CD0
// Hex-Rays decompilation, verbatim.
int __usercall sub_55C7F@<eax>(__int64 a1@<edx:eax>, int a2@<edi>)
{
  unsigned int v2; // esi
  char v3; // cf
  int v4; // et2

  v2 = HIDWORD(a1) | a1;
  if ( a1 != 0 )
  {
    if ( (a1 & 0xFFF0000000000000LL) != 0 )
    {
      if ( (a1 & 0xFFE0000000000000LL) != 0 )
      {
        do
        {
          a2 += 0x100000;
          v3 = BYTE4(a1) & 1;
          HIDWORD(a1) >>= 1;
          v4 = v3 << 31;
          v3 = a1 & 1;
          LODWORD(a1) = ((unsigned int)a1 >> 1) | v4;
          v2 = (v2 >> 1) | (v3 << 31);
        }
        while ( (a1 & 0x7FE0000000000000LL) != 0 );
        LODWORD(a1) = a1 + __CFADD__(v2, v2);
      }
    }
    else
    {
      do
      {
        a2 -= 0x100000;
        a1 *= 2;
      }
      while ( (a1 & 0xFFF0000000000000LL) == 0 );
    }
  }
  return a1;
}
