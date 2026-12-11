// sub_4A250  @0x4A250-0x4A311
// Hex-Rays decompilation, verbatim.
void __cdecl __spoils<> sub_4A250(_DWORD *a1)
{
  _DWORD *v1; // esi
  int v2; // eax
  int v3; // ebp
  int v4; // edi

  if ( a1 != nullptr && a1[1] == 4 )
  {
    v1 = a1;
    a1[1] = 8;
    sub_48860(a1);
    v3 = *a1;
    do
    {
      v4 = v1[36];
      if ( (int)v1[260] >= 64 )
        v2 = sub_47D50(a1: v3, a2: v4 | 0xB0, a3: 64, a4: 0);
      if ( (int)v1[116] >= 64 )
        *(_DWORD *)(v3 + 4 * v4 + 32) = 0;
      if ( (int)v1[132] >= 64 )
        v2 = sub_47D50(a1: v3, a2: v4 | 0xB0, a3: 112, a4: 0);
      if ( (int)v1[100] >= 64 )
        sub_41D0A(a1: v2, a2: v3, a3: v4 + 1);
      ++v1;
    }
    while ( v1 != a1 + 16 );
  }
}
