// sprintf  @0x42AB1-0x42AE4
// Hex-Rays decompilation, verbatim.
int sprintf(int a1, const char *a2, ...)
{
  int result; // eax
  char **v3; // [esp+0h] [ebp-8h] BYREF
  va_list va; // [esp+14h] [ebp+Ch] BYREF

  va_start(va, a2);
  va_copy(v3, va);
  result = _prtf(a1, a2, a3: &v3, a4: mem_putc);
  *(_BYTE *)(a1 + result) = 0;
  return result;
}
