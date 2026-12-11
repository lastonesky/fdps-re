// sub_45C40  @0x45C40-0x45C83
// Hex-Rays decompilation, verbatim.
void __cdecl sub_45C40(int a1)
{
  _BYTE v1[4]; // [esp+0h] [ebp-10h] BYREF
  __int16 v2; // [esp+4h] [ebp-Ch]
  __int16 v3; // [esp+6h] [ebp-Ah]

  if ( *(_DWORD *)(a1 + 84) == 0 )
  {
    v3 = *(_WORD *)(a1 + 24);
    v2 = *(_WORD *)(a1 + 20);
    sub_3DA33(a1: (int)v1, a2: *(_DWORD *)a1, a3: 1025, a4: (int)v1, a5: 0);
    *(_DWORD *)(a1 + 84) = 1;
  }
}
