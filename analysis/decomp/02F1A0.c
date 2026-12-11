// sub_2F1A0  @0x2F1A0-0x2F457
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2F1A0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10)
{
  int v11; // [esp+0h] [ebp-20h]
  int v12; // [esp+0h] [ebp-20h]
  int v13; // [esp+4h] [ebp-1Ch]
  int v14; // [esp+4h] [ebp-1Ch]
  int v15; // [esp+8h] [ebp-18h]
  int v16; // [esp+8h] [ebp-18h]
  int v17; // [esp+Ch] [ebp-14h]
  int v18; // [esp+Ch] [ebp-14h]
  int v19; // [esp+10h] [ebp-10h]
  int v20; // [esp+14h] [ebp-Ch]
  int v21; // [esp+18h] [ebp-8h]
  int v22; // [esp+1Ch] [ebp-4h]

  v21 = malloc(a1: a6 * a5);
  v22 = malloc(a1: a6 * a5);
  sub_2F080(a1: a3, a2: a4, a3: v22, a4: a5, a5, a6);
  if ( a10 != 0 )
  {
    v15 = a5 / (2 * a7);
    if ( a5 % (2 * a7) == 0 )
      --v15;
    v17 = a6 / (2 * a8);
    if ( a6 % (2 * a8) == 0 )
      --v17;
    if ( v15 <= v17 )
      v20 = v15;
    else
      v20 = v17;
    v16 = a7 * v20;
    v18 = a8 * v20;
    v12 = a5 - 2 * a7 * v20;
    v14 = a6 - 2 * a8 * v20;
    while ( v20 != 0 )
    {
      memmove(a1: v21, a2: v22, a3: a6 * a5);
      sub_2F080(a1: v16 + a1 + a2 * v18, a2, a3: v16 + v21 + a5 * v18, a4: a5, a5: v12, a6: v14);
      sub_2F080(a1: v21, a2: a5, a3, a4, a5, a6);
      j___delay(a1: a9);
      v12 += 2 * a7;
      v14 += 2 * a8;
      v16 -= a7;
      v18 -= a8;
      --v20;
    }
  }
  else
  {
    v11 = a5;
    v13 = a6;
    v19 = 0;
    while ( 2 * a7 <= v11 && 2 * a8 <= v13 )
    {
      sub_2F080(a1, a2, a3: v21, a4: a5, a5, a6);
      sub_2F080(a1: v19 + v22, a2: a5, a3: v19 + v21, a4: a5, a5: v11, a6: v13);
      sub_2F080(a1: v21, a2: a5, a3, a4, a5, a6);
      j___delay(a1: a9);
      v11 -= 2 * a7;
      v13 -= 2 * a8;
      v19 += a7 + a5 * a8;
    }
  }
  sub_2F080(a1, a2, a3, a4, a5, a6);
  free(a1: v21);
  return free(a1: v22);
}
