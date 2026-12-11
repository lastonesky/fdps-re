// printf  @0x42B5B-0x42B7E
// Hex-Rays decompilation, verbatim.
int printf(int a1, ...)
{
  char **v2; // [esp+0h] [ebp-4h] BYREF
  va_list va; // [esp+Ch] [ebp+8h] BYREF

  va_start(va, a1);
  va_copy(v2, va);
  return _fprtf(a1: &unk_6116A, a2: a1, a3: &v2);
}
