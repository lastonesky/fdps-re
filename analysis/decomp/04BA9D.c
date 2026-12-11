// _dosretax  @0x4BA9D-0x4BABA
// Hex-Rays decompilation, verbatim.
int __cdecl dosretax(int a1, int a2)
{
  if ( a2 != 0 )
    return _set_errno_dos(a1);
  else
    return a1;
}
