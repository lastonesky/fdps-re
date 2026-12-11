// _localtime  @0x45999-0x459EF
// Hex-Rays decompilation, verbatim.
struct tm *localtime(const time_t *timer)
{
  time_t v1; // esi
  struct tm *v3; // [esp+10h] [ebp+8h]

  tzset();
  v1 = *timer;
  _brktime(a1: 25567, a2: *timer, a3: dword_614A4, a4: v3);
  if ( _isindst(a1: v3) != 0 )
    _brktime(a1: 25567, a2: v1, a3: dword_614A4 - dword_614A8, a4: v3);
  return v3;
}
