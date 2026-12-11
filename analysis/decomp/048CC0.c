// sub_48CC0  @0x48CC0-0x48CFD
// Hex-Rays decompilation, verbatim.
void __cdecl sub_48CC0(int a1)
{
  int v1; // esi
  int i; // edi
  int v3; // edx

  v1 = a1;
  for ( i = 0; i < 16; ++i )
  {
    v3 = *(_DWORD *)(v1 + 848);
    if ( v3 != -1 )
      sub_48410(a1, a2: i | 0xB0, a3: 7u, a4: v3, a5: 0);
    v1 += 4;
  }
}
