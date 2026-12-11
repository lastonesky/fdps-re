// _nmalloc  @0x3D0F3-0x3D1E8
// Hex-Rays decompilation, verbatim.
int __cdecl nmalloc(unsigned int a1)
{
  unsigned int v2; // eax
  int v3; // ebp
  unsigned int v4; // eax
  int v5; // esi
  unsigned int v6; // [esp+0h] [ebp-24h]
  char v7; // [esp+4h] [ebp-20h]

  if ( a1 == 0 || a1 > 0xFFFFFFD4 )
    return 0;
  v7 = 0;
  v2 = a1 + 3;
  LOBYTE(v2) = (a1 + 3) & 0xFC;
  v3 = 0;
  v6 = v2;
  while ( 1 )
  {
    while ( 1 )
    {
      v4 = v6;
      if ( v6 < 0xC )
        v4 = 12;
      if ( v4 <= dword_60390 )
      {
        v5 = dword_60388;
        dword_60390 = 0;
      }
      else
      {
        v5 = dword_6038C;
        if ( dword_6038C == 0 )
        {
          dword_60390 = 0;
          v5 = dword_60388;
        }
      }
      while ( v5 != 0 )
      {
        dword_6038C = v5;
        v3 = _MemAllocator(a1, a2: (unsigned __int16)__DS__, a3: v5);
        if ( v3 != 0 )
          goto LABEL_21;
        if ( *(_DWORD *)(v5 + 20) > (unsigned int)dword_60390 )
          dword_60390 = *(_DWORD *)(v5 + 20);
        v5 = *(_DWORD *)(v5 + 8);
      }
      if ( v7 != 0 || _ExpandDGROUP(a1) == 0 )
        break;
      v7 = 1;
    }
    if ( sub_44211(a1) == 0 )
      break;
    v7 = 0;
  }
LABEL_21:
  byte_69EAD = 0;
  return v3;
}
