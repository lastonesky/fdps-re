// __doopen  @0x4229C-0x4239F
// Hex-Rays decompilation, verbatim.
int __cdecl _doopen(int a1, unsigned __int8 *a2, char a3, int a4)
{
  int v4; // eax
  int v5; // eax
  int v6; // eax
  char v8; // [esp+0h] [ebp-14h]

  *(_BYTE *)(a4 + 12) &= 0xFCu;
  *(_DWORD *)(a4 + 12) |= _open_flags(a1: a2);
  v8 = tolower(a1: *a2);
  if ( v8 == 114 )
  {
    v4 = 0;
    if ( (*(_BYTE *)(a4 + 12) & 2) != 0 )
      v4 = 2;
    if ( (*(_BYTE *)(a4 + 12) & 0x40) != 0 )
      BYTE1(v4) |= 2u;
    else
      BYTE1(v4) |= 1u;
    v5 = sopen(a1, a2: v4, a3, a4: 0);
  }
  else
  {
    v6 = ((*(_BYTE *)(a4 + 12) & 1) != 0) + 33;
    if ( v8 == 97 )
      LOBYTE(v6) = v6 | 0x10;
    else
      LOBYTE(v6) = v6 | 0x40;
    if ( (*(_BYTE *)(a4 + 12) & 0x40) != 0 )
      BYTE1(v6) = 2;
    else
      BYTE1(v6) = 1;
    v5 = sopen(a1, a2: v6, a3, a4: 128);
  }
  *(_DWORD *)(a4 + 16) = v5;
  if ( *(_DWORD *)(a4 + 16) == -1 )
  {
    _freefp(a1: a4);
    return 0;
  }
  else
  {
    *(_DWORD *)(a4 + 4) = 0;
    *(_DWORD *)(a4 + 8) = 0;
    *(_DWORD *)(a4 + 20) = 0;
    if ( v8 == 97 )
      fseek(a1: a4, a2: 0, a3: 2);
    _chktty(a1: a4);
    return a4;
  }
}
