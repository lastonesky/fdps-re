// sub_4A570  @0x4A570-0x4A66C
// Hex-Rays decompilation, verbatim.
int __cdecl sub_4A570(int *a1, int a2, int a3)
{
  int v4; // edi
  int v5; // ebp
  _BYTE v6[4]; // [esp+0h] [ebp-24h] BYREF
  __int16 v7; // [esp+4h] [ebp-20h]
  __int16 v8; // [esp+Ch] [ebp-18h] BYREF
  int v9; // [esp+Eh] [ebp-16h]

  if ( a1[105] != 0 && ((int (__cdecl *)(int *, int, int))a1[105])(a1, a2, a3) != 0 )
    return 1;
  v4 = a1[5];
  v5 = a1[106];
  byte_61136 = a3;
  byte_61137 = a2;
  a1[5] = v4 + 1;
  if ( v5 > 0 )
  {
    v7 = *((_WORD *)a1 + 212);
    sub_3DA33(a1: *a1, a2: *a1, a3: 1282, a4: (int)v6, a5: 0);
    a1[106] = 0;
    a1[107] = 0;
  }
  memmove(a1: (char *)(a1[2] + 256), a2: aTimb_0, a3: 0xCu);
  sub_3DA33(a1: (int)&v8, a2: *a1, a3: 1283, a4: 0, a5: (int)&v8);
  --a1[5];
  if ( v8 == 0 )
    sprintf(
      a1: (int)&byte_69EF0,
      a2: "Driver could not install timbre bank %u, patch %u\n",
      (__int16)v9 >> 8,
      (unsigned __int8)v9);
  return v8;
}
