// tzset  @0x51CDB-0x51CF6
// Hex-Rays decompilation, verbatim.
int tzset()
{
  int result; // eax

  result = getenv(a1: aTz);
  if ( result != 0 )
    return _parse_tz(a1: result);
  return result;
}
