// _ctime  @0x45B3F-0x45B68
// Hex-Rays decompilation, verbatim.
char *ctime(const time_t *timer)
{
  struct tm *v1; // eax

  v1 = localtime(timer);
  return asctime(timeptr: v1);
}
