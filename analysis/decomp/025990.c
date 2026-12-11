// sub_25990  @0x25990-0x25AE7
// Hex-Rays decompilation, verbatim.
int __cdecl sub_25990(int a1, int a2, int a3)
{
  int i; // [esp+0h] [ebp-20h]
  int v5; // [esp+4h] [ebp-1Ch]
  int v6; // [esp+Ch] [ebp-14h]
  int v7; // [esp+10h] [ebp-10h]
  int v8; // [esp+18h] [ebp-8h]

  sub_2A1C0(a1: aOpwin1Wav_0);
  v6 = sub_16830();
  v8 = malloc(a1: 64000);
  memmove(a1: v8, a2: 655360, a3: 64000);
  v7 = malloc(a1: 22499);
  sub_2F080(a1: v6 + 15192, a2: 320, a3: v7, a4: 151, a5: 151, a6: 149);
  sub_162F0(a1, a2: v6);
  sub_24E70(a1, a2: 0, a3: v6 + 15192, a4: 320);
  sub_2CFA0(a1);
  for ( i = 0; i < 9; ++i )
    sub_16E70(a1: v8, a2: v6, a3: i);
  v5 = sub_25AF0(a1, a2, a3: v6, a4: v7, a5: a3);
  sub_168D0(a1: v6, a2: v8);
  free(a1: v6);
  free(a1: v7);
  free(a1: v8);
  return v5;
}
