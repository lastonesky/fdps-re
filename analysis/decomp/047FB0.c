// sub_47FB0  @0x47FB0-0x480C9
// Hex-Rays decompilation, verbatim.
unsigned int __cdecl sub_47FB0(int a1, int a2)
{
  int v3; // esi
  unsigned int v4; // edi
  unsigned int result; // eax
  unsigned int v6; // ebp
  unsigned int v7; // ebx

  v3 = a2;
  v4 = 0;
  do
  {
    a1 += v4;
    if ( strncmp(a1, a2: aForm, a3: 4) != 0 && strncmp(a1, a2: &aTurcat[3], a3: 4) != 0 )
      return 0;
    v4 = ((*(_DWORD *)(a1 + 4) & 0xFF00) << 8)
       + ((unsigned __int8)*(_DWORD *)(a1 + 4) << 24)
       + ((*(_DWORD *)(a1 + 4) & 0xFF0000u) >> 8)
       + ((*(_DWORD *)(a1 + 4) & 0xFF000000) >> 24)
       + 8;
  }
  while ( strncmp(a1: a1 + 8, a2: &aPutxmid[3], a3: 4) != 0 );
  result = strncmp(a1, a2: aForm, a3: 4);
  if ( result != 0 )
  {
    v6 = a1 + v4;
    v7 = a1 + 12;
    if ( v7 >= v6 )
      return 0;
    while ( strncmp(a1: v7 + 8, a2: &aPutxmid[3], a3: 4) != 0 || --v3 != -1 )
    {
      v7 += ((*(_DWORD *)(v7 + 4) & 0xFF0000u) >> 8)
          + ((*(_DWORD *)(v7 + 4) & 0xFF00) << 8)
          + ((unsigned __int8)*(_DWORD *)(v7 + 4) << 24)
          + ((*(_DWORD *)(v7 + 4) & 0xFF000000) >> 24)
          + 8;
      if ( v7 >= v6 )
        return 0;
    }
    return v7;
  }
  else if ( a2 == 0 )
  {
    return a1;
  }
  return result;
}
