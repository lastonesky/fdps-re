// __HeapManager_expand  @0x4CD73-0x4CF1E
// Hex-Rays decompilation, verbatim.
int __usercall _HeapManager_expand@<eax>(
        _DWORD *i@<ebx>,
        __int16 a2,
        unsigned int a3,
        unsigned int a4,
        unsigned int *a5)
{
  unsigned int v5; // eax
  unsigned int v6; // edx
  unsigned int *v7; // edi
  unsigned int v9; // ecx
  unsigned int *v10; // edx
  unsigned int v11; // ecx
  int v12; // eax
  _DWORD *v13; // edi
  unsigned int v14; // edx
  unsigned int v15; // edi
  unsigned int *v16; // [esp+0h] [ebp-20h]
  char *v17; // [esp+0h] [ebp-20h]
  unsigned int v18; // [esp+4h] [ebp-1Ch]
  unsigned int v19; // [esp+8h] [ebp-18h]
  unsigned int v20; // [esp+Ch] [ebp-14h]

  v5 = a4 + 7;
  LOBYTE(v5) = (a4 + 7) & 0xFC;
  if ( v5 < a4 )
    v5 = 0xFFFFFFFF;
  if ( v5 < 0xC )
    v5 = 12;
  v16 = (unsigned int *)(a3 - 4);
  v6 = *(_DWORD *)(a3 - 4);
  LOBYTE(v6) = v6 & 0xFE;
  if ( v5 <= v6 )
  {
    v14 = v6 - v5;
    if ( v14 >= 0xC )
    {
      LOBYTE(v14) = v14 | 1;
      *v16 = v5 | 1;
      *(unsigned int *)((char *)v16 + v5) = v14;
      v17 = (char *)v16 + v5;
      if ( __DS__ == a2 )
      {
        for ( i = (_DWORD *)dword_60388; ; i = (_DWORD *)i[2] )
        {
          v15 = i[2];
          if ( v15 == 0 || (unsigned int)i <= a3 && a3 < v15 )
            break;
        }
      }
      ++i[6];
      nfree(a1: (unsigned int)(v17 + 4));
    }
    return 0;
  }
  else
  {
    v7 = (unsigned int *)((char *)v16 + v6);
    for ( *a5 = v5 - v6; ; *a5 -= v20 )
    {
      v20 = *v7;
      if ( *v7 == -1 )
        return 2;
      if ( (v20 & 1) != 0 )
        break;
      v19 = v7[2];
      v18 = v7[1];
      if ( __DS__ == a2 )
      {
        for ( i = (_DWORD *)dword_60388; ; i = (_DWORD *)i[2] )
        {
          v9 = i[2];
          if ( v9 == 0 || (unsigned int)i <= a3 && a3 < v9 )
            break;
        }
      }
      v10 = (unsigned int *)i[3];
      if ( v7 == v10 )
        i[3] = v10[1];
      v11 = *a5;
      if ( v20 >= *a5 && v20 - v11 >= 0xC )
      {
        v13 = (unsigned int *)((char *)v7 + v11);
        *v13 = v20 - v11;
        v13[1] = v18;
        v13[2] = v19;
        *(_DWORD *)(v18 + 8) = v13;
        *(_DWORD *)(v19 + 4) = v13;
        *v16 += *a5;
        byte_69EAC = 0;
        return 0;
      }
      *(_DWORD *)(v18 + 8) = v19;
      *(_DWORD *)(v19 + 4) = v18;
      *v16 += v20;
      v12 = i[7] - 1;
      byte_69EAC = 0;
      i[7] = v12;
      if ( v20 >= *a5 )
        return 0;
      v7 = (unsigned int *)((char *)v7 + v20);
    }
    return 1;
  }
}
