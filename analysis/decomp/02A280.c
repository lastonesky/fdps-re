// sub_2A280  @0x2A280-0x2A91F
// Hex-Rays decompilation, verbatim.
int sub_2A280()
{
  int v0; // eax
  int v1; // eax
  _DWORD v3[5]; // [esp+0h] [ebp-88h] BYREF
  int v4; // [esp+14h] [ebp-74h]
  int v5; // [esp+18h] [ebp-70h]
  int v6; // [esp+1Ch] [ebp-6Ch]
  int v7; // [esp+20h] [ebp-68h]
  _DWORD v8[3]; // [esp+24h] [ebp-64h] BYREF
  _BYTE v9[12]; // [esp+30h] [ebp-58h] BYREF
  int v10; // [esp+3Ch] [ebp-4Ch]
  int i; // [esp+40h] [ebp-48h]
  int v12; // [esp+44h] [ebp-44h]
  int v13; // [esp+48h] [ebp-40h]
  int v14; // [esp+4Ch] [ebp-3Ch]
  int v15; // [esp+50h] [ebp-38h]
  int v16; // [esp+54h] [ebp-34h]
  int v17; // [esp+58h] [ebp-30h]
  int v18; // [esp+5Ch] [ebp-2Ch]
  int v19; // [esp+60h] [ebp-28h]
  int v20; // [esp+64h] [ebp-24h]
  int v21; // [esp+68h] [ebp-20h]
  void *v22; // [esp+6Ch] [ebp-1Ch]
  int v23; // [esp+70h] [ebp-18h]
  int v24; // [esp+74h] [ebp-14h]
  int v25; // [esp+78h] [ebp-10h]
  int v26; // [esp+80h] [ebp-8h]
  char v27; // [esp+84h] [ebp-4h]

  v10 = 0;
  v13 = 0;
  v22 = &loc_20200;
  v25 = 0;
  v26 = 0;
  sub_56523();
  byte_60159 = 1;
  dword_64110 = 0;
  v24 = fopen(a1: aFdeSav, a2: &aBasrb[3]);
  if ( v24 != 0 )
  {
    v18 = malloc(a1: 22987);
    fread(a1: v18, a2: 1, a3: 22987, a4: v24);
    fclose(a1: v24);
    sub_56627(a1: v18, a2: 22987);
    v19 = v18 + 12483;
    if ( sub_56608(a1: v18, a2: 22987) == *(_DWORD *)(v18 + 22983) && *(unsigned __int8 *)(v19 + 2) != 255 )
      *(_WORD *)((char *)&v22 + 1) = 0;
    free(a1: v18);
  }
  while ( v25 == 0 )
  {
    sub_3C217();
    v13 = 0;
    v16 = sub_2A110(a1: aMiscVfs, a2: aDynastyPal);
    v3[0] = malloc(a1: &loc_16480);
    v3[1] = 368;
    v3[2] = 248;
    v3[3] = 24;
    v3[4] = 24;
    v4 = sub_2A110(a1: aMiscVfs, a2: aLogoSaf);
    v5 = 0;
    v6 = 0;
    v7 = 0;
    v8[2] = v4;
    sub_14540(a1: v8, a2: 1);
    sub_22F10(a1: v16, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
    free(a1: v16);
    while ( v13 == 0 )
    {
      v5 = v8[0];
      sub_14140(a1: v3, a2: 1);
      v13 = sub_14540(a1: v8, a2: 0);
      if ( (unsigned __int8)sub_5652E(a1: v13) < 0x80u )
        v13 = 1;
      while ( (inp(a1: 986) & 8) == 0 )
        ;
      while ( (inp(a1: 986) & 8) != 0 )
        ;
      sub_2F080(a1: v3[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
      while ( v12 == dword_69D64 )
        ;
      v12 = dword_69D64;
    }
    free(a1: v3[0]);
    free(a1: v4);
    v13 = 0;
    sprintf(a1: v9, a2: "FD%d", v26 + 1);
    sub_30CB0(a1: v9);
    byte_60008 = 1;
    sub_30960(a1: 1);
    while ( v13 == 0 )
    {
      v17 = sub_2A110(a1: aMiscVfs, a2: &aFiestselCel[3]);
      v20 = sub_2A110(a1: aMiscVfs, a2: &aNdstboardCel[2]);
      v16 = sub_2A110(a1: aMiscVfs, a2: aStboardPal);
      sub_22F10(a1: v16, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
      v0 = malloc(a1: 64000);
      v21 = v0;
      v27 = 0;
      v15 = 1500;
      while ( v27 == 0 )
      {
        v23 = (unsigned __int8)sub_5652E(a1: v0);
        if ( (v23 == 28 || v23 == 57) && *((_BYTE *)&v22 + v10) == 0 )
        {
          v27 = 1;
        }
        else if ( v23 == 72 )
        {
          v10 = (v10 + 3) % 4;
        }
        else if ( v23 == 80 )
        {
          v10 = (v10 + 1) % 4;
        }
        memset(a1: v21, a2: 0, a3: 64000);
        sub_2D930(a1: v20, a2: 0, a3: v21, a4: 320, a5: 0, a6: 0, a7: 0, a8: 0);
        for ( i = 0; i < 4; ++i )
        {
          if ( v10 == i )
            v14 = 1;
          else
            v14 = *((unsigned __int8 *)&v22 + i);
          sub_2D930(a1: v17, a2: v14 + 3 * i, a3: v21, a4: 320, a5: 119, a6: 17 * i + 72, a7: 0, a8: 0);
        }
        while ( (inp(a1: 986) & 8) == 0 )
          ;
        while ( (inp(a1: 986) & 8) != 0 )
          ;
        memmove(a1: 655360, a2: v21, a3: 64000);
        while ( v12 == dword_69D64 )
          ;
        v0 = dword_69D64;
        v12 = dword_69D64;
        if ( --v15 == 0 )
          v27 = 1;
      }
      for ( i = 0; i < 10; ++i )
      {
        while ( (inp(a1: 986) & 8) == 0 )
          ;
        sub_22F10(a1: v16, a2: 0, a3: 255, a4: -6 * i, a5: -6 * i, a6: -6 * i);
        while ( v12 == dword_69D64 )
          ;
        v12 = dword_69D64;
      }
      memset(a1: 655360, a2: 0, a3: 64000);
      free(a1: v17);
      free(a1: v20);
      free(a1: v21);
      free(a1: v16);
      sub_22F10(a1: dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
      if ( v15 != 0 )
      {
        if ( v10 != 0 )
        {
          if ( v10 == 1 )
          {
            v16 = malloc(a1: 64000);
            memset(a1: v16, a2: 0, a3: 64000);
            v13 = sub_24460(a1: v16);
            if ( v13 == -1 )
              v13 = 0;
            v1 = free(a1: v16);
            byte_60131 = 1;
            if ( v13 == 1 )
              sub_30F80(a1: v1);
          }
          else if ( v10 == 2 )
          {
            sub_23DF0();
            v13 = 1;
          }
          else
          {
            v13 = 1;
            byte_643EB = 1;
          }
        }
        else
        {
          dword_64114 = 0;
          dword_69CF4 = 0;
          byte_60158 = 0;
          funcs_2A82E();
          byte_60158 = 1;
          v13 = 1;
        }
        dword_69CD0 = 1;
      }
      if ( v15 == 0 )
        v13 = 1;
    }
    if ( v15 != 0 )
      v25 = 1;
    v26 = (v26 + 1) % 2;
  }
  return v10;
}
