// sub_194C0  @0x194C0-0x196A1
// Hex-Rays decompilation, verbatim.
int __cdecl sub_194C0(int a1, int a2, int a3, int *a4, int *a5, int a6)
{
  int v7[3]; // [esp+0h] [ebp-34h] BYREF
  int v8; // [esp+Ch] [ebp-28h]
  int v9; // [esp+10h] [ebp-24h]
  int v10; // [esp+14h] [ebp-20h]
  int v11; // [esp+18h] [ebp-1Ch]
  int v12; // [esp+1Ch] [ebp-18h]
  int v13; // [esp+20h] [ebp-14h]
  int i; // [esp+24h] [ebp-10h]
  int v15; // [esp+28h] [ebp-Ch]
  int v16; // [esp+2Ch] [ebp-8h]
  int v17; // [esp+30h] [ebp-4h]

  v7[0] = malloc(a1: &loc_16480);
  v7[1] = 368;
  v7[2] = 248;
  v11 = 0;
  v12 = 0;
  v13 = 0;
  v9 = 24;
  v17 = sub_2CFA0(a1);
  if ( *(_BYTE *)(v17 + 6) != 0 )
    v15 = 15;
  else
    v15 = -15;
  for ( i = 8; i >= 0; --i )
  {
    memset(a1: v7[0], a2: 0, a3: &loc_16480);
    v10 = a6;
    v11 = 0;
    v8 = 24;
    v9 = 20 * i + 24;
    sub_14140(a1: v7, a2: 0);
    if ( a3 == 0 )
    {
      sub_14540(a1: a5, a2: 0);
      v9 = 24;
      v10 = a5[2];
      v11 = *a5;
      sub_14140(a1: v7, a2: 0);
      sub_192F0(a1: v7[0], a2: 368, a3: a2);
    }
    sub_14540(a1: a4, a2: 0);
    v10 = a4[2];
    v11 = *a4;
    v8 = v15 * i + 24;
    sub_14140(a1: v7, a2: 0);
    sub_192F0(a1: v7[0], a2: 368, a3: a1);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v7[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
    while ( v16 == dword_69D64 )
      ;
    v16 = dword_69D64;
  }
  return free(a1: v7[0]);
}
