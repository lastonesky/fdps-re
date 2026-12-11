// fwrite  @0x427B1-0x429A0
// Hex-Rays decompilation, verbatim.
int __cdecl fwrite(unsigned __int8 *a1, unsigned int a2, int a3, int a4)
{
  char v5; // dl
  unsigned int v6; // ebp
  int v7; // eax
  int v8; // esi
  int v9; // edi
  char v10; // ch
  char v11; // ch
  int v12; // eax
  char v13; // cl
  int v14; // ebp
  char v15; // dh
  int v16; // [esp-8h] [ebp-24h]
  int v17; // [esp+0h] [ebp-1Ch]
  unsigned int v18; // [esp+4h] [ebp-18h]
  unsigned int v19; // [esp+8h] [ebp-14h]

  if ( (*(_BYTE *)(a4 + 12) & 2) != 0 )
  {
    if ( a2 * a3 != 0 )
    {
      if ( *(_DWORD *)(a4 + 8) == 0 )
        _ioalloc(a1: a4);
      v5 = *(_BYTE *)(a4 + 12) & 0xCF;
      v18 = 0;
      v17 = *(_DWORD *)(a4 + 12) & 0x30;
      *(_BYTE *)(a4 + 12) = v5;
      if ( (v5 & 0x40) != 0 )
      {
        v19 = a2 * a3;
        do
        {
          if ( *(_DWORD *)(a4 + 4) != 0 || v19 < *(_DWORD *)(a4 + 20) )
          {
            v6 = *(_DWORD *)(a4 + 20) - *(_DWORD *)(a4 + 4);
            if ( v6 > v19 )
              v6 = v19;
            qmemcpy(*(void **)a4, a1, v6);
            v8 = *(_DWORD *)(a4 + 4);
            v9 = *(_DWORD *)(a4 + 20);
            *(_DWORD *)a4 += v6;
            v10 = *(_BYTE *)(a4 + 13);
            *(_DWORD *)(a4 + 4) = v6 + v8;
            v11 = v10 | 0x10;
            v12 = *(_DWORD *)(a4 + 4);
            *(_BYTE *)(a4 + 13) = v11;
            if ( v12 == v9 || (v11 & 4) != 0 )
              _flush(a1: a4);
          }
          else
          {
            v6 = v19 & 0xFFFFFE00;
            if ( (v19 & 0xFFFFFE00) == 0 )
              v6 = v19;
            v7 = write(a1: *(_DWORD *)(a4 + 16), a2: a1, a3: v6);
            if ( v7 == -1 )
            {
              *(_BYTE *)(a4 + 12) |= 0x20u;
            }
            else if ( v7 != v6 )
            {
              _set_errno(a1: 12);
              *(_BYTE *)(a4 + 12) |= 0x20u;
            }
          }
          a1 += v6;
          v18 += v6;
          v19 -= v6;
        }
        while ( v19 != 0 && (*(_BYTE *)(a4 + 12) & 0x20) == 0 );
      }
      else
      {
        v13 = *(_BYTE *)(a4 + 13);
        v14 = 0;
        if ( (v13 & 4) != 0 )
        {
          *(_BYTE *)(a4 + 13) = v13 & 0xFA;
          v14 = 1;
          *(_BYTE *)(a4 + 13) = v13 & 0xFA | 1;
        }
        do
        {
          v16 = *a1++;
          fputc(a1: v16, a2: a4);
          if ( (*(_BYTE *)(a4 + 12) & 0x30) != 0 )
            break;
          ++v18;
        }
        while ( a2 * a3 != v18 );
        if ( v14 != 0 )
        {
          v15 = *(_BYTE *)(a4 + 13) & 0xFA;
          *(_BYTE *)(a4 + 13) = v15;
          *(_BYTE *)(a4 + 13) = v15 | 4;
          _flush(a1: a4);
        }
      }
      if ( (*(_BYTE *)(a4 + 12) & 0x20) != 0 )
        v18 = 0;
      *(_DWORD *)(a4 + 12) |= v17;
      return v18 / a2;
    }
    else
    {
      return 0;
    }
  }
  else
  {
    _set_errno(a1: 4);
    *(_BYTE *)(a4 + 12) |= 0x20u;
    return 0;
  }
}
