// spawnvpe  @0x54B37-0x54C96
// Hex-Rays decompilation, verbatim.
int __cdecl spawnvpe(int a1, int a2, int a3, int a4)
{
  const char *v4; // ebx
  const char *v6; // edi
  _BYTE *v7; // eax
  char v8; // [esp-1h] [ebp-2Fh]
  _BYTE v9[144]; // [esp+0h] [ebp-2Eh] BYREF
  unsigned int v10; // [esp+90h] [ebp+62h]
  unsigned int v11; // [esp+94h] [ebp+66h]
  int v12; // [esp+98h] [ebp+6Ah]
  int v13; // [esp+9Ch] [ebp+6Eh]

  v13 = spawnve(a1, a2, a3, a4);
  if ( v13 == -1 && *(_DWORD *)sub_545F7() == 1 && *(_BYTE *)a2 != 92 && *(_BYTE *)a2 != 0 && *(_BYTE *)(a2 + 1) != 58 )
  {
    v4 = (const char *)getenv(a1: aPath);
    if ( v4 == nullptr )
      return -1;
    v11 = strlen(a1: (const char *)a2) + 1;
    v10 = 144 - v11;
    while ( *v4 != 0 )
    {
      v6 = (const char *)strchr(a1: v4, a2: 59);
      if ( v6 == nullptr )
        v6 = &v4[strlen(a1: v4)];
      v12 = v6 - v4;
      if ( v6 - v4 > v10 )
      {
        _set_errno(a1: 2);
        v8 = 0;
        _set_doserrno();
        return -1;
      }
      memcpy(a1: v9, a2: v4, a3: v6 - v4);
      v7 = &v9[v12];
      if ( v9[v12 - 1] != 92 )
        *v7++ = 92;
      memcpy(a1: v7, (const void *)a2, a3: v11);
      v13 = spawnve(a1, a2: v9, a3, a4);
      if ( v13 != -1 || *(_DWORD *)sub_545F7() != 1 || *v6 != 59 )
        return v13;
      v4 = v6 + 1;
    }
  }
  return v13;
}
