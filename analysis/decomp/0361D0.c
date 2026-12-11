// sub_361D0  @0x361D0-0x36859
// Hex-Rays decompilation, verbatim.
__int16 sub_361D0()
{
  __int16 result; // ax
  int v1; // eax
  int v2; // eax
  unsigned int v3; // eax
  _DWORD v4[10]; // [esp+0h] [ebp-94h]
  _DWORD v5[6]; // [esp+28h] [ebp-6Ch] BYREF
  int v6; // [esp+40h] [ebp-54h]
  _DWORD *v7; // [esp+44h] [ebp-50h]
  int v8; // [esp+48h] [ebp-4Ch]
  _DWORD v9[3]; // [esp+4Ch] [ebp-48h] BYREF
  _DWORD v10[3]; // [esp+58h] [ebp-3Ch] BYREF
  unsigned __int8 v11; // [esp+64h] [ebp-30h] BYREF
  unsigned __int8 v12; // [esp+65h] [ebp-2Fh]
  __int16 v13; // [esp+66h] [ebp-2Eh]
  int v14; // [esp+6Ch] [ebp-28h]
  int v15; // [esp+70h] [ebp-24h]
  int v16; // [esp+74h] [ebp-20h]
  int i; // [esp+78h] [ebp-1Ch]
  int j; // [esp+7Ch] [ebp-18h]
  int v19; // [esp+80h] [ebp-14h]
  int k; // [esp+84h] [ebp-10h]
  int v21; // [esp+88h] [ebp-Ch]
  int v22; // [esp+8Ch] [ebp-8h]
  int v23; // [esp+90h] [ebp-4h]

  qmemcpy(v4, &dword_30F50, sizeof(v4));
  result = dos_getdate(a1: &v11);
  if ( dword_64110 == 0 )
  {
    result = v13;
    if ( v13 == 1998 )
    {
      result = v12;
      if ( v12 == 1 )
      {
        result = v11;
        if ( v11 == 28 )
        {
          v16 = malloc(a1: 64000);
          memmove(a1: v16, a2: 655360, a3: 64000);
          sub_322E0(a1: v16, a2: 0);
          sub_1FF30(a1: dword_643D0, a2: 548, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
          sub_322E0(a1: v16, a2: 1);
          v19 = sub_2A110(a1: aMiscVfs, a2: &aXbonus1Saf[1]);
          v9[2] = v19;
          sub_14540(a1: v9, a2: 1);
          v10[0] = &dword_653F0;
          v10[2] = &byte_643F0;
          v5[0] = malloc(a1: &loc_16480);
          v5[5] = v19;
          v5[1] = 368;
          v5[2] = 248;
          v7 = v10;
          v8 = 9;
          v5[3] = 24;
          v5[4] = 24;
          v1 = v9[0];
          v6 = v9[0];
          for ( i = 15; i >= 0; i -= 3 )
          {
            v10[1] = i;
            memset(a1: v5[0], a2: 0, a3: &loc_16480);
            sub_2F080(a1: v16, a2: 320, a3: v5[0] + 8856, a4: 368, a5: 320, a6: 200);
            sub_14140(a1: v5, a2: 0);
            while ( (inp(a1: 986) & 8) == 0 )
              ;
            while ( (inp(a1: 986) & 8) != 0 )
              ;
            sub_2F080(a1: v5[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
            while ( v22 == dword_69D64 )
              ;
            v1 = dword_69D64;
            v22 = dword_69D64;
          }
          v7 = nullptr;
          v8 = 0;
          for ( i = 8; i >= 1; --i )
          {
            v23 = rand(a1: v1) % 10 + 1;
            for ( j = 0; j < v23; ++j )
            {
              sub_14540(a1: v9, a2: 0);
              v6 = v9[0];
              sub_14140(a1: v5, a2: 1);
              for ( k = 0; k < i; ++k )
              {
                while ( (inp(a1: 986) & 8) == 0 )
                  ;
                while ( (inp(a1: 986) & 8) != 0 )
                  ;
                sub_2F080(a1: v5[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
                while ( v22 == dword_69D64 )
                  ;
                v22 = dword_69D64;
              }
            }
            v1 = i;
          }
          v2 = sub_56523(a1: v1);
          while ( 1 )
          {
            v3 = (unsigned __int8)sub_5652E(a1: v2);
            if ( v3 <= 0x7F )
              break;
            sub_14540(a1: v9, a2: 0);
            v6 = v9[0];
            sub_14140(a1: v5, a2: 1);
            while ( (inp(a1: 986) & 8) == 0 )
              ;
            while ( (inp(a1: 986) & 8) != 0 )
              ;
            sub_2F080(a1: v5[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
            while ( v22 == dword_69D64 )
              ;
            v2 = dword_69D64;
            v22 = dword_69D64;
          }
          for ( i = 1; i <= 8; ++i )
          {
            v23 = rand(a1: v3) % 3 + 1;
            for ( j = 0; j < v23; ++j )
            {
              sub_14540(a1: v9, a2: 0);
              v6 = v9[0];
              sub_14140(a1: v5, a2: 1);
              for ( k = 0; k < i; ++k )
              {
                while ( (inp(a1: 986) & 8) == 0 )
                  ;
                while ( (inp(a1: 986) & 8) != 0 )
                  ;
                sub_2F080(a1: v5[0] + 8856, a2: 368, a3: 655360, a4: 320, a5: 320, a6: 200);
                while ( v22 == dword_69D64 )
                  ;
                v22 = dword_69D64;
              }
            }
            v3 = i;
          }
          if ( v21 != 0 )
          {
            if ( v21 == 1 )
            {
              for ( i = 0; i < 10; ++i )
                sub_36860(a1: 185);
            }
            else if ( v21 == 2 )
            {
              dword_643B8 += 20000;
            }
            else
            {
              sub_36860(a1: 180);
            }
          }
          else
          {
            v14 = sub_2A110(a1: aMiscVfs, a2: aBonusWav);
            i = sub_30790(a1: v14, a2: 1, a3: -1, a4: -1);
            sub_36860(a1: dword_69CF4 / 10 + 191);
            while ( sub_304D0(a1: i) != 0 )
              ;
          }
          v15 = malloc(a1: 64000);
          memmove(a1: v15, a2: 655360, a3: 64000);
          v21 = v4[v9[0]];
          sub_322E0(a1: v15, a2: 0);
          sub_1FF30(a1: dword_643D0, a2: v4[v9[0]] + 549, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
          sub_322E0(a1: v15, a2: 1);
          sub_322E0(a1: v15, a2: 0);
          sub_1FF30(a1: dword_643D0, a2: 553, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
          sub_322E0(a1: v15, a2: 1);
          free(a1: v15);
          free(a1: v19);
          free(a1: v5[0]);
          result = free(a1: v16);
          dword_64110 = 1;
        }
      }
    }
  }
  return result;
}
