// sub_473C0  @0x473C0-0x47444
// Hex-Rays decompilation, verbatim.
void __cdecl sub_473C0(int *a1, int a2, int a3, int a4)
{
  int v4; // esi
  _BYTE v5[4]; // [esp+0h] [ebp-10h] BYREF
  __int16 v6; // [esp+4h] [ebp-Ch]
  __int16 v7; // [esp+6h] [ebp-Ah]

  if ( a1 != nullptr )
  {
    a1[a2 + 6] = 0;
    a1[a2 + 8] = a4 == 0;
    a1[a2 + 4] = a4;
    a1[a2 + 2] = a3;
    if ( a4 != 0 && a1[1] != 4 )
    {
      v4 = *a1;
      a1[1] = 4;
      if ( *(_DWORD *)(v4 + 84) == 0 )
      {
        v7 = *(_WORD *)(v4 + 24);
        v6 = *(_WORD *)(v4 + 20);
        sub_3DA33(a1: (int)v5, a2: *(_DWORD *)v4, a3: 1025, a4: (int)v5, a5: 0);
        *(_DWORD *)(v4 + 84) = 1;
      }
    }
  }
}
