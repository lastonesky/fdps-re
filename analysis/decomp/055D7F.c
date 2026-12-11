// __cenvarg  @0x55D7F-0x55EDE
// Hex-Rays decompilation, verbatim.
int __cdecl _cenvarg(const char **a1, int a2, int *a3, _DWORD *a4, _DWORD *a5, _DWORD *a6, int a7)
{
  int v7; // esi
  const char **i; // edi
  unsigned int v9; // eax
  int v10; // esi
  unsigned int v11; // esi
  int v12; // eax
  _BYTE *v13; // eax
  _DWORD *j; // edi
  _BYTE *v16; // eax
  unsigned int v17; // edi
  const char **k; // ebx
  unsigned int v19; // eax
  __int64 v20; // [esp-8h] [ebp-Ch]
  int v21; // [esp+0h] [ebp-4h]

  if ( a2 == 0 )
    a2 = dword_61454;
  v7 = 0;
  if ( a2 != 0 )
  {
    for ( i = (const char **)a2; *i != nullptr; ++i )
    {
      v9 = strlen(a1: *i);
      v7 += v9 + 1;
    }
  }
  v10 = v7 + 1;
  if ( a7 != 0 )
    v10 += strlen(a1: *a1) + 3;
  v11 = v10 + 15;
  v12 = dword_613C4;
  dword_613C4 = 16;
  v21 = v12;
  v13 = (_BYTE *)nmalloc(a1: v11);
  if ( v13 != nullptr || (v13 = (_BYTE *)malloc(a1: v11)) != nullptr )
  {
    dword_613C4 = v21;
    *a3 = (int)v13;
    *a5 = 0;
    *a4 = v13;
    if ( a2 != 0 )
    {
      for ( j = (_DWORD *)a2; *j != 0; ++j )
      {
        HIDWORD(v20) = *j;
        LODWORD(v20) = v13;
        v13 = (_BYTE *)(stpcpy(a1: v20) + 1);
      }
    }
    *v13 = 0;
    v16 = v13 + 1;
    if ( a7 != 0 )
      strcpy(a1: v16 + 2, a2: (char *)*a1);
    v17 = 0;
    if ( *a1 != nullptr )
    {
      for ( k = a1 + 1; *k != nullptr; ++k )
      {
        if ( v17 != 0 )
          ++v17;
        v19 = strlen(a1: *k);
        v17 += v19;
      }
    }
    if ( v17 <= 0x7E )
    {
      *a6 = 144;
      return v11 >> 4;
    }
    else
    {
      _set_errno(a1: 2);
      _set_doserrno();
      free(a1: *a3);
      return -1;
    }
  }
  else
  {
    _set_errno(a1: 5);
    _set_doserrno();
    dword_613C4 = v21;
    return -1;
  }
}
