// sin  @0x429FD-0x42A10
// Hex-Rays decompilation, verbatim.
__int64 __cdecl sin(long double a1)
{
  __int64 result; // rax

  *(double *)&result = IF_SIN(result: a1);
  return result;
}
