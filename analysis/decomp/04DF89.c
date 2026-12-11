// __fatal_runtime_error  @0x4DF89-0x4DFB7
// Hex-Rays decompilation, verbatim.
int __cdecl _fatal_runtime_error(int a1)
{
  int result; // eax

  result = _EnterWVIDEO(a1, a2: __DS__);
  if ( result == 0 )
    _exit_with_msg();
  return result;
}
