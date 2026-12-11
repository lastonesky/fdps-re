// sub_24460  @0x24460-0x2461D
// Hex-Rays decompilation, verbatim.
int __cdecl sub_24460(int a1)
{
  int v2; // [esp+0h] [ebp-1Ch]
  char *v3; // [esp+4h] [ebp-18h]
  int v4; // [esp+8h] [ebp-14h]
  unsigned __int8 *v5; // [esp+8h] [ebp-14h]
  int v6; // [esp+Ch] [ebp-10h]
  int v7; // [esp+10h] [ebp-Ch] BYREF
  int v8; // [esp+14h] [ebp-8h]

  v7 = 0;
  dword_64104 = 1;
  v2 = sub_24800(a1: &aTloadCel[1]);
  sub_2F910(a1: v2, a2: 320, a3: 655360, a4: 320, a5: 320, a6: 200, a7: 16, a8: 16, a9: 4, a10: 3, a11: 1);
  v8 = sub_24620(a1: v2, a2: &v7);
  free(a1: v2);
  if ( v8 == 1 )
  {
    v3 = (char *)malloc(a1: 22987);
    v6 = fopen(a1: aFdeSav, a2: &aRb_2[1]);
    fread(a1: v3, a2: 1, a3: 22987, a4: v6);
    sub_56627(a1: v3, a2: 22987);
    fclose(a1: v6);
    v4 = (int)&v3[2600 * v7 + 12587];
    memmove(a1: dword_64108, a2: v4, a3: 2560);
    v5 = (unsigned __int8 *)(v4 + 2560);
    dword_69CF4 = *v5;
    dword_64114 = v5[1];
    dword_643B8 = *(_DWORD *)(v5 + 2);
    byte_60158 = v5[6];
    byte_60010 = v5[7];
    byte_60008 = v5[8];
    byte_69D70 = v5[9];
    if ( byte_60070 == 0 )
      dword_64110 = *((_DWORD *)v5 - 5);
  }
  sub_2F910(a1, a2: 320, a3: 655360, a4: 320, a5: 320, a6: 200, a7: 16, a8: 16, a9: 4, a10: 3, a11: 1);
  return v8;
}
