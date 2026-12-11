// sub_192F0  @0x192F0-0x194B9
// Hex-Rays decompilation, verbatim.
int __cdecl sub_192F0(int a1, int a2, int a3)
{
  int v3; // eax
  int v5; // [esp+1Ch] [ebp-58h]
  int v6; // [esp+24h] [ebp-50h]
  int v7; // [esp+50h] [ebp-24h]
  int v8; // [esp+58h] [ebp-1Ch]
  int v9; // [esp+5Ch] [ebp-18h]
  int v10; // [esp+60h] [ebp-14h]
  int v11; // [esp+64h] [ebp-10h]
  int v12; // [esp+68h] [ebp-Ch]
  int v13; // [esp+6Ch] [ebp-8h]
  int v14; // [esp+70h] [ebp-4h]
  int v15; // [esp+88h] [ebp+14h]

  v8 = sub_2CFA0(a1: a3);
  v10 = *(__int16 *)(v8 + 64);
  v11 = *(__int16 *)(v8 + 66);
  v12 = *(__int16 *)(v8 + 68);
  v13 = *(__int16 *)(v8 + 70);
  if ( *(_BYTE *)(v8 + 6) != 0 )
  {
    v9 = 0;
    v14 = 1;
    v3 = 32 * a2 + 195;
  }
  else
  {
    v9 = 2;
    v14 = 19;
    v3 = 199 * a2 + 30;
  }
  v15 = v3 + a1;
  sub_2D930(a1: dword_64004, a2: v9, a3: v15, a4: a2, a5: 0, a6: 0, a7: 0, a8: 0);
  sub_2D930(a1: dword_64004, a2: v9 + 1, a3: v15, a4: a2, a5: 0, a6: 10, a7: 0, a8: 0);
  v7 = v15 + 2 * a2 + v14;
  if ( v11 > 0 )
    sub_19230(a1: v7, a2, a3: v9, a4: (v11 + 125 * v10 - 1) / v11);
  else
    sub_19230(a1: v7, a2, a3: v9, a4: 0);
  v6 = v15 + 12 * a2 + v14;
  v5 = v9 + 1;
  if ( v13 > 0 )
    return sub_19230(a1: v6, a2, a3: v5, a4: (v13 + 125 * v12 - 1) / v13);
  else
    return sub_19230(a1: v6, a2, a3: v5, a4: 0);
}
