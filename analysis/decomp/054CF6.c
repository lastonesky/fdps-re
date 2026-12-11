// __setenvp  @0x54CF6-0x54DD3
// Hex-Rays decompilation, verbatim.
void _setenvp()
{
  int v0; // esi
  int v1; // ebp
  int i; // eax
  unsigned int v3; // eax
  unsigned int v4; // edi
  _BYTE *v5; // ebx
  int v6; // eax
  int v7; // esi
  int v8; // ecx
  int v9; // eax
  char v10; // dl
  int v11; // edx

  if ( dword_61454 == 0 )
  {
    __FS__ = word_60455;
    v0 = 0;
    v1 = dword_60451;
    for ( i = dword_60451; *MK_FP(word_60455, i) != 0; ++i )
    {
      while ( *MK_FP(word_60455, i) != 0 )
        ++i;
      ++v0;
    }
    v3 = i - dword_60451;
    if ( v3 == 0 )
      v3 = 1;
    v4 = nmalloc(a1: v3);
    v5 = (_BYTE *)v4;
    if ( v4 != 0 )
    {
      v6 = nmalloc(a1: 4 * v0 + 4 + v0);
      if ( v6 != 0 )
      {
        dword_61454 = v6;
        v7 = 0;
        v8 = 0;
        v9 = v1;
        while ( *MK_FP(__FS__, v9) != 0 )
        {
          *(_DWORD *)(v8 + dword_61454) = v5;
          do
          {
            v10 = *MK_FP(__FS__, v9++);
            *v5++ = v10;
          }
          while ( v10 != 0 );
          v8 += 4;
          ++v7;
        }
        v11 = dword_61454;
        *(_DWORD *)(v8 + dword_61454) = 0;
        dword_61458 = v8 + 4 + v11;
        memset(a1: (int)v5, a2: dword_61458, a3: 0, a4: v7);
      }
      else
      {
        nfree(a1: v4);
      }
    }
  }
}
