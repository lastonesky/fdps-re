// getenv  @0x44F18-0x44F73
// Hex-Rays decompilation, verbatim.
int __cdecl getenv(const char *a1)
{
  int *v1; // ebx
  unsigned int v2; // kr04_4
  unsigned int v3; // edi
  int v5; // esi

  v1 = (int *)dword_61454;
  if ( dword_61454 != 0 && a1 != nullptr )
  {
    v2 = strlen(a1) + 1;
    v3 = v2 - 1;
    while ( 1 )
    {
      v5 = *v1;
      if ( *v1 == 0 )
        break;
      if ( strnicmp(a1: v5, a2: a1, a3: v3) == 0 && *(_BYTE *)(v3 + v5) == 61 )
        return v5 + v2;
      ++v1;
    }
  }
  return 0;
}
