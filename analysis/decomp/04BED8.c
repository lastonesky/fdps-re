// __flush  @0x4BED8-0x4BF9C
// Hex-Rays decompilation, verbatim.
int __cdecl _flush(int a1)
{
  char v1; // ah
  int v2; // esi
  char v3; // al
  int v4; // edi
  int v5; // eax
  char v6; // dh
  int v7; // eax
  int v8; // eax

  v1 = *(_BYTE *)(a1 + 13);
  v2 = 0;
  if ( (v1 & 0x10) != 0 )
  {
    v3 = *(_BYTE *)(a1 + 12);
    *(_BYTE *)(a1 + 13) = v1 & 0xEF;
    if ( (v3 & 2) != 0 )
    {
      v4 = *(_DWORD *)(a1 + 8);
      if ( v4 != 0 )
      {
        v5 = _qwrite(a1: *(_DWORD *)(a1 + 16), a2: v4, a3: *(_DWORD *)(a1 + 4));
        if ( v5 == -1 )
        {
          v2 = -1;
          *(_BYTE *)(a1 + 12) |= 0x20u;
        }
        else if ( v5 != *(_DWORD *)(a1 + 4) )
        {
          _set_errno(a1: 12);
          v2 = -1;
          *(_BYTE *)(a1 + 12) |= 0x20u;
        }
      }
    }
  }
  else if ( *(_DWORD *)(a1 + 8) != 0 )
  {
    v6 = *(_BYTE *)(a1 + 13);
    *(_BYTE *)(a1 + 12) &= ~0x10u;
    if ( (v6 & 0x20) == 0 )
    {
      v7 = *(_DWORD *)(a1 + 4);
      if ( v7 != 0 )
        v7 = lseek(_EAX: -v7, a2: *(_DWORD *)(a1 + 16), a3: -(__int16)v7, a4: 1);
      if ( v7 == -1 )
      {
        v2 = -1;
        *(_BYTE *)(a1 + 12) |= 0x20u;
      }
    }
  }
  v8 = *(_DWORD *)(a1 + 8);
  *(_DWORD *)(a1 + 4) = 0;
  *(_DWORD *)a1 = v8;
  return v2;
}
