// rand  @0x42A68-0x42A8A
// Hex-Rays decompilation, verbatim.
_DWORD *rand()
{
  _DWORD *result; // eax
  unsigned int v1; // edx

  result = initrandnext();
  if ( result != nullptr )
  {
    v1 = 1103515245 * *result + 12345;
    *result = v1;
    return (_DWORD *)(HIWORD(v1) & 0x7FFF);
  }
  return result;
}
