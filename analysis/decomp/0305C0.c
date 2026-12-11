// sub_305C0  @0x305C0-0x3078C
// Hex-Rays decompilation, verbatim.
int __cdecl sub_305C0(_BYTE *a1, int a2)
{
  _BYTE *v3; // [esp+8h] [ebp-Ch]
  _BYTE *v4; // [esp+Ch] [ebp-8h]
  _BYTE *v6; // [esp+28h] [ebp+14h]

  if ( *a1 != 82 || a1[1] != 73 || a1[2] != 70 || a1[3] != 70 )
    return -1;
  if ( a1[8] != 87 || a1[9] != 65 || a1[10] != 86 || a1[11] != 69 )
    return -1;
  v6 = a1 + 12;
  v3 = nullptr;
  v4 = nullptr;
  while ( 1 )
  {
    if ( *v6 == 102 && v6[1] == 109 && v6[2] == 116 && v6[3] == 32 )
      v3 = v6;
    if ( *v6 == 100 && v6[1] == 97 && v6[2] == 116 && v6[3] == 97 )
      v4 = v6;
    if ( v3 != nullptr && v4 != nullptr )
      break;
    v6 += *((_DWORD *)v6 + 1) + 8;
  }
  *(_BYTE *)a2 = v3[10];
  *(_BYTE *)(a2 + 1) = v3[22];
  *(_DWORD *)(a2 + 2) = *((_DWORD *)v3 + 3);
  *(_DWORD *)(a2 + 6) = *((_DWORD *)v4 + 1);
  *(_DWORD *)(a2 + 10) = v4 + 8;
  return 0;
}
