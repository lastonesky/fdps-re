// sub_276C0  @0x276C0-0x2780D
// Hex-Rays decompilation, verbatim.
int __cdecl sub_276C0(int a1, int a2, int a3, int a4, int a5)
{
  int result; // eax
  _BYTE v6[40]; // [esp+0h] [ebp-40h] BYREF
  int v7; // [esp+28h] [ebp-18h]
  int i; // [esp+2Ch] [ebp-14h]
  int v9; // [esp+30h] [ebp-10h]
  int v10; // [esp+34h] [ebp-Ch]
  int v11; // [esp+38h] [ebp-8h]
  int v12; // [esp+3Ch] [ebp-4h]

  result = sub_27810(a1, a2: v6);
  v7 = result;
  if ( result != 0 )
  {
    for ( i = 0; i < 8; ++i )
    {
      v10 = i + a2;
      if ( i + a2 < v7 )
      {
        if ( a3 == v10 )
          sub_2D930(a1: dword_643A8, a2: 0, a3: a4, a4: a5, a5: 0, a6: 17 * i + 8, a7: 0, a8: 0);
        v9 = (unsigned __int8)v6[v10];
        v12 = sub_18BC0(a1: v9);
        sub_15B80(a1: a4 + a5 * (17 * i + 9) + 3, a2: a5, a3: 32);
        sub_1FF30(a1: dword_643D0, a2: v9 + 446, a3: a4 + a5 * (17 * i + 8) + 19, a4: a5, a5: 208, a6: 0, a7: 109);
        v11 = a4 + a5 * (17 * i + 13) + 102;
        sub_15B80(a1: v11, a2: a5, a3: 66);
        sub_17520(a1: v11 + 22, a2: a5, a3: *(unsigned __int8 *)(v12 + 5), a4: 4, a5: 0);
      }
      result = i;
    }
  }
  return result;
}
