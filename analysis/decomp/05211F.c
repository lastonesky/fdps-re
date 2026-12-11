// _gmtime  @0x5211F-0x52142
// Hex-Rays decompilation, verbatim.
struct tm *gmtime(const time_t *timer)
{
  unsigned int *v2; // [esp+8h] [ebp+8h]

  v2[8] = 0;
  return (struct tm *)_brktime(a1: 25567, a2: *timer, a3: 0, a4: v2);
}
