// sub_16E70  @0x16E70-0x170AC
// Hex-Rays decompilation, verbatim.
int __cdecl sub_16E70(int a1, int a2, int a3)
{
  _DWORD v4[9]; // [esp+0h] [ebp-9Ch]
  _DWORD v5[9]; // [esp+24h] [ebp-78h]
  _DWORD v6[9]; // [esp+48h] [ebp-54h]
  _DWORD v7[9]; // [esp+6Ch] [ebp-30h]
  int v8; // [esp+90h] [ebp-Ch]
  int v9; // [esp+94h] [ebp-8h]
  int v10; // [esp+98h] [ebp-4h]

  qmemcpy(v7, byte_14778, sizeof(v7));
  qmemcpy(v6, dword_1479C, sizeof(v6));
  qmemcpy(v5, dword_147C0, sizeof(v5));
  qmemcpy(v4, dword_147E4, sizeof(v4));
  v10 = malloc(a1: 64000);
  memmove(a1: v10, a2: a1, a3: 64000);
  if ( (int)v7[a3] >= 0 )
  {
    v8 = 133;
    v9 = v7[a3];
  }
  else
  {
    v8 = v7[a3] + 133;
    v9 = 0;
  }
  sub_2F080(a1: a2 + 148 - v8, a2: 320, a3: v9 + v10, a4: 320, a5: v8, a6: 108);
  sub_2F080(a1: a2 + 34575, a2: 320, a3: v10 + 320 * v6[a3] + 15, a4: 320, a5: 133, a6: 200 - v6[a3]);
  v8 = 320 - v5[a3];
  if ( v8 > 158 )
    v8 = 158;
  sub_2F080(a1: a2 + 14228, a2: 320, a3: v5[a3] + v10 + 14080, a4: 320, a5: v8, a6: 156);
  v8 = v4[a3] + 44;
  sub_2F080(a1: a2 + 320 * (44 - v8) + 148, a2: 320, a3: v10 + 148, a4: 320, a5: 158, a6: v8);
  j___delay(a1: 15);
  while ( (inp(a1: 986) & 8) == 0 )
    ;
  while ( (inp(a1: 986) & 8) != 0 )
    ;
  memmove(a1: 655360, a2: v10, a3: 64000);
  return free(a1: v10);
}
