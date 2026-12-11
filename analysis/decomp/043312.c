// spawnlp  @0x43312-0x4332C
// Hex-Rays decompilation, verbatim.
int spawnlp(int a1, int a2, ...)
{
  va_list va; // [esp+10h] [ebp+Ch] BYREF

  va_start(va, a2);
  return spawnvp(a1, a2, a3: (char *)va);
}
