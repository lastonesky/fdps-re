// modf  @0x56294-0x562B4
// Hex-Rays decompilation, verbatim.
__int64 __cdecl modf(double a1, double *a2)
{
  __int64 result; // rax

  _CHP();
  *a2 = a1;
  *(double *)&result = a1 - a1;
  return result;
}
