// spawnl  @0x56272-0x56293
// Hex-Rays decompilation, verbatim.
int spawnl(unsigned int a1, const char *a2, ...)
{
  va_list va; // [esp+10h] [ebp+Ch] BYREF

  va_start(va, a2);
  return spawnve(a1: dword_61454, a2: a1, a3: a2, a4: (int)va, a5: dword_61454);
}
