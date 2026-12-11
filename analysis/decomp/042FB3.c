// fscanf  @0x42FB3-0x42FD8
// Hex-Rays decompilation, verbatim.
int fscanf(int a1, const char *a2, ...)
{
  char **v3; // [esp+0h] [ebp-8h] BYREF
  va_list va; // [esp+14h] [ebp+Ch] BYREF

  va_start(va, a2);
  va_copy(v3, va);
  return vfscanf(a1, (int)a2, a3: (int)&v3);
}
