// __set_errno  @0x4BB69-0x4BB75
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl _set_errno(int a1)
{
  _DWORD *result; // eax

  result = (_DWORD *)sub_545F7();
  *result = a1;
  return result;
}
