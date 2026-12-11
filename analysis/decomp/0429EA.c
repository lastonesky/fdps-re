// cos  @0x429EA-0x429FD
// Hex-Rays decompilation, verbatim.
__int64 __cdecl cos(long double a1)
{
  __int64 result; // rax

  *(double *)&result = IF_COS(result: a1);
  return result;
}
