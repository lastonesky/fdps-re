// sub_56B39  @0x56B39-0x56B9A
// Hex-Rays decompilation, verbatim.
char __usercall sub_56B39@<al>(int a1@<ecx>, char *a2@<esi>)
{
  __int16 v2; // bx
  char result; // al
  char v4; // cl
  _BOOL1 v5; // cf

  v2 = word_70024;
  do
  {
    while ( 1 )
    {
      while ( 1 )
      {
        result = *a2++;
        v4 = 2 * result;
        if ( result < 0 )
          break;
        v5 = __CFSHL__(v4, 1);
        LOBYTE(a1) = 4 * result;
        if ( v5 )
        {
          LOBYTE(a1) = ((unsigned __int8)a1 >> 2) + 1;
          ++a2;
          v2 = v2 - a1 - a1;
          if ( v2 == 0 )
            return result;
        }
        else
        {
          LOBYTE(a1) = ((unsigned __int8)a1 >> 2) + 1;
          v2 -= a1;
          ++a2;
          if ( v2 == 0 )
            return result;
        }
      }
      v5 = __CFSHL__(v4, 1);
      LOBYTE(a1) = 4 * result;
      if ( v5 )
        break;
      LOBYTE(a1) = ((unsigned __int8)a1 >> 2) + 1;
      v2 -= a1;
      a2 += a1;
      if ( v2 == 0 )
        return result;
    }
    LOBYTE(a1) = ((unsigned __int8)a1 >> 2) + 1;
    v2 -= a1;
  }
  while ( v2 != 0 );
  return result;
}
