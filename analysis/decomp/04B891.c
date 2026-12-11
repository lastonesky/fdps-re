// sub_4B891  @0x4B891-0x4BA09
// Hex-Rays decompilation, verbatim.
int *__cdecl sub_4B891(int a1, int a2, int a3, int a4)
{
  int *result; // eax
  int *v5; // ebp
  int *v6; // esi
  int v7; // edx
  int v8; // eax
  int v9; // ebx
  int v10; // eax
  int i; // ecx
  int v12; // eax
  int v13; // eax
  int v14; // eax
  int j; // ecx
  int k; // ecx

  sub_4B0E0();
  result = (int *)sub_3C76B(a1: 1628);
  v5 = result;
  v6 = result;
  if ( result != nullptr )
  {
    result[1] = a1;
    *result = a2;
    result[2] = a3;
    v7 = a2;
    sub_41866(a1: a3, a2, a3: (int)sub_4B490);
    v5[3] = v8;
    v9 = a2;
    sub_41953(a1: v8, a2, a3: (int)sub_4B465);
    v5[4] = v10;
    *(_DWORD *)(a2 + 432) = v5;
    for ( i = 0; i < 16; ++i )
    {
      v6[i + 5] = 0;
      v6[i + 21] = 0;
      v6[i + 37] = 64;
      v6[i + 101] = 0;
      v6[i + 165] = 127;
      v6[i + 181] = 64;
      v6[i + 197] = 127;
      v7 = dword_6A02C;
      v6[i + 261] = dword_6A02C;
    }
    for ( v6[309] = 0; ; v6[309] = v13 + 1 )
    {
      v14 = a4 <= 16 ? a4 : 16;
      if ( v14 <= v6[309] )
        break;
      sub_3EA1A(a1: v14, a2: v7, a3: v9, a4: i, a5: v6[1]);
      i = v12;
      v6[v6[309] + 293] = v12;
      v13 = v6[309];
      if ( v6[v13 + 293] == 0 )
        break;
      v9 = v13 + 1;
    }
    for ( j = 0; j < 16; ++j )
      v6[j + 277] = 0;
    for ( k = 0; k < v6[309]; ++k )
      v6[k + 310] = -1;
    v6[406] = 0;
    return v6;
  }
  else
  {
    strcpy(&byte_69EF0, "Insufficient memory for HWAVE descriptor\n");
  }
  return result;
}
