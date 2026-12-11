// fprintf  @0x44EF3-0x44F18
// Hex-Rays decompilation, verbatim.
int fprintf(int a1, int a2, ...)
{
  char **v3; // [esp+0h] [ebp-8h] BYREF
  va_list va; // [esp+14h] [ebp+Ch] BYREF

  va_start(va, a2);
  va_copy(v3, va);
  return _fprtf(a1, a2, a3: &v3);
}
