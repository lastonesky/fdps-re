// sub_47160  @0x47160-0x471D9
// Hex-Rays decompilation, verbatim.
void __cdecl __spoils<> sub_47160(_DWORD *a1)
{
  _DWORD *v1; // eax
  int v2; // esi
  _BYTE v3[4]; // [esp+0h] [ebp-18h] BYREF
  __int16 v4; // [esp+4h] [ebp-14h]
  __int16 v5; // [esp+6h] [ebp-12h]

  if ( a1 != nullptr && a1[1] != 1 )
  {
    v1 = &a1[a1[10]];
    if ( v1[4] != 0 && v1[2] != 0 )
    {
      v1[6] = 0;
      a1[1] = 4;
      v2 = *a1;
      if ( *(_DWORD *)(*a1 + 84) == 0 )
      {
        v5 = *(_WORD *)(v2 + 24);
        v4 = *(_WORD *)(v2 + 20);
        sub_3DA33(a1: (int)v3, a2: *(_DWORD *)v2, a3: 1025, a4: (int)v3, a5: 0);
        *(_DWORD *)(v2 + 84) = 1;
      }
    }
  }
}
