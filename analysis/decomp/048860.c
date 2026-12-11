// sub_48860  @0x48860-0x48926
// Hex-Rays decompilation, verbatim.
void __cdecl sub_48860(_DWORD *a1)
{
  _DWORD *v1; // esi
  int v2; // edi
  int v3; // eax
  int v4; // esi
  _BYTE v5[4]; // [esp+0h] [ebp-1Ch] BYREF
  __int16 v6; // [esp+4h] [ebp-18h]
  _DWORD *v7; // [esp+Ch] [ebp-10h]

  v1 = a1;
  v2 = 0;
  v7 = a1 + 32;
  do
  {
    v3 = v1[325];
    if ( v3 != -1 )
    {
      ++v2;
      sub_48410((int)a1, a2: v3 | 0x80, a3: v1[357], a4: 0, a5: 0);
      v1[325] = -1;
    }
    ++v1;
  }
  while ( v1 != v7 );
  v4 = *a1;
  a1[324] = 0;
  if ( *(int *)(v4 + 424) > 0 )
  {
    v6 = *(_WORD *)(v4 + 424);
    sub_3DA33(a1: (int)v5, a2: *(_DWORD *)v4, a3: 1282, a4: (int)v5, a5: 0);
    *(_DWORD *)(v4 + 424) = 0;
    *(_DWORD *)(v4 + 428) = 0;
  }
  if ( v2 != 0 && sub_3DBA8(a1: v3) == 0 )
    sub_3DB3B(a1: 0, a2: 3);
}
