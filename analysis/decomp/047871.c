// sub_47871  @0x47871-0x47959
// Hex-Rays decompilation, verbatim.
int __cdecl sub_47871(int a1, int a2)
{
  int i; // esi
  int v3; // eax
  int j; // esi

  for ( i = a1 + 12; strnicmp(a1: i, a2: aFmt, a3: 4) != 0; i += *(_DWORD *)(i + 4) + 8 + (*(_DWORD *)(i + 4) & 1) )
    ;
  if ( *(_WORD *)(i + 10) == 1 && *(_WORD *)(i + 22) == 8 )
  {
    v3 = sub_3EE60(a1: 8, a2, a3: 0, a4: 0);
  }
  else if ( *(_WORD *)(i + 10) == 2 && *(_WORD *)(i + 22) == 8 )
  {
    v3 = sub_3EE60(a1: 8, a2, a3: 2, a4: 0);
  }
  else if ( *(_WORD *)(i + 10) == 1 && *(_WORD *)(i + 22) == 16 )
  {
    v3 = sub_3EE60(a1: 16, a2, a3: 1, a4: 1);
  }
  else
  {
    v3 = *(__int16 *)(i + 10);
    if ( v3 == 2 )
    {
      v3 = *(__int16 *)(i + 22);
      if ( v3 == 16 )
        v3 = sub_3EE60(a1: 16, a2, a3: 3, a4: 1);
    }
  }
  sub_3F096(a1: v3, a2, a3: *(_DWORD *)(i + 12));
  for ( j = a1 + 12; strnicmp(a1: j, a2: aData, a3: 4) != 0; j += *(_DWORD *)(j + 4) + 8 + (*(_DWORD *)(j + 4) & 1) )
    ;
  return sub_3EDDE(a1: 0, a2, a3: j + 8, a4: *(_DWORD *)(j + 4));
}
