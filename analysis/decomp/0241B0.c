// sub_241B0  @0x241B0-0x24459
// Hex-Rays decompilation, verbatim.
int __cdecl sub_241B0(int a1)
{
  int v1; // eax
  _BYTE v3[8]; // [esp+0h] [ebp-24h] BYREF
  int v4; // [esp+8h] [ebp-1Ch]
  int v5; // [esp+Ch] [ebp-18h]
  int v6; // [esp+10h] [ebp-14h] BYREF
  int v7; // [esp+14h] [ebp-10h]
  int v8; // [esp+18h] [ebp-Ch]
  int v9; // [esp+1Ch] [ebp-8h]
  _BYTE v10[4]; // [esp+20h] [ebp-4h] BYREF

  v6 = 0;
  v7 = 1;
  dword_64104 = 0;
  v4 = sub_24800(a1: &aSsaveCel[3]);
  sub_2F910(a1: v4, a2: 320, a3: 655360, a4: 320, a5: 320, a6: 200, a7: 16, a8: 16, a9: 4, a10: 3, a11: 1);
  while ( v7 == 1 )
  {
    v7 = sub_24620(a1: v4, a2: &v6);
    if ( v7 == 1 )
    {
      v9 = malloc(a1: 22987);
      v8 = fopen(a1: aFdeSav, a2: &aRb_2[1]);
      if ( v8 != 0 )
      {
        fread(a1: v9, a2: 1, a3: 22987, a4: v8);
        sub_56627(a1: v9, a2: 22987);
        fclose(a1: v8);
      }
      else
      {
        memset(a1: v9, a2: 255, a3: 22987);
      }
      v5 = 2600 * v6 + v9 + 12587;
      dos_getdate(a1: v3);
      dos_gettime(a1: v10);
      memmove(a1: v5, a2: dword_64108, a3: 2560);
      v5 += 2560;
      *(_DWORD *)(v5 - 4) = v3[1];
      *(_DWORD *)(v5 - 8) = v3[0];
      *(_DWORD *)(v5 - 12) = v10[0];
      *(_DWORD *)(v5 - 16) = v10[1];
      *(_DWORD *)(v5 - 20) = dword_64110;
      *(_BYTE *)v5 = dword_69CF4;
      *(_BYTE *)(v5 + 1) = dword_64114;
      *(_DWORD *)(v5 + 2) = dword_643B8;
      *(_BYTE *)(v5 + 6) = byte_60158;
      *(_BYTE *)(v5 + 7) = byte_60010;
      *(_BYTE *)(v5 + 8) = byte_60008;
      *(_BYTE *)(v5 + 9) = byte_69D70;
      v8 = fopen(a1: aFdeSav, a2: &aIlewb[3]);
      v1 = sub_56608(a1: v9, a2: 22987);
      *(_DWORD *)(v9 + 22983) = v1;
      sub_56627(a1: v9, a2: 22987);
      fwrite(a1: v9, a2: 1, a3: 22987, a4: v8);
      fclose(a1: v8);
      free(a1: v9);
      free(a1: v4);
      v4 = sub_24800(a1: &aSsaveCel[3]);
    }
  }
  free(a1: v4);
  return sub_2F910(a1, a2: 320, a3: 655360, a4: 320, a5: 320, a6: 200, a7: 16, a8: 16, a9: 4, a10: 3, a11: 1);
}
