// sub_15460  @0x15460-0x1584B
// Hex-Rays decompilation, verbatim.
int __cdecl sub_15460(int a1)
{
  int v1; // eax
  int v2; // eax
  int v4; // [esp+0h] [ebp-48h] BYREF
  int v5; // [esp+4h] [ebp-44h]
  int v6; // [esp+8h] [ebp-40h]
  int v7; // [esp+Ch] [ebp-3Ch]
  int v8; // [esp+10h] [ebp-38h] BYREF
  int v9; // [esp+14h] [ebp-34h]
  int v10; // [esp+18h] [ebp-30h]
  int v11; // [esp+1Ch] [ebp-2Ch]
  int v12; // [esp+20h] [ebp-28h]
  _BYTE *v13; // [esp+24h] [ebp-24h]
  unsigned __int8 *v14; // [esp+28h] [ebp-20h]
  int v15; // [esp+2Ch] [ebp-1Ch]
  int v16; // [esp+30h] [ebp-18h]
  int v17; // [esp+34h] [ebp-14h]
  int v18; // [esp+38h] [ebp-10h]
  int v19; // [esp+3Ch] [ebp-Ch]
  int v20; // [esp+40h] [ebp-8h]
  char v21; // [esp+44h] [ebp-4h]

  v4 = 3;
  v5 = dword_14710[1];
  v6 = dword_14710[2];
  v7 = dword_14710[3];
  v8 = 0;
  v9 = dword_14720[1];
  v10 = dword_14720[2];
  v11 = dword_14720[3];
  v21 = 0;
  v14 = (unsigned __int8 *)sub_2CFA0(a1);
  v19 = v14[59];
  v13 = (_BYTE *)malloc(a1: v19);
  v20 = v14[32];
  dword_6015C = 20;
  while ( v21 == 0 )
  {
    sub_2DD20(a1: v4, a2: v5, a3: v6, a4: v7, a5: v8);
    v14 = (unsigned __int8 *)sub_2CFA0(a1);
    dword_69D90 = 255;
    v12 = sub_18B60(a1: v20 + 1);
    sub_10B90(a1: 1);
    v16 = dword_69CD4 / 24;
    v17 = dword_69CCC / 24;
    sub_10DE0(a1: v12, a2: dword_69CD4 / 24, a3: dword_69CCC / 24, a4: v19);
    sub_118F0(a1, a2: 1);
    v15 = sub_2B280(a1: 4, a2: 0, a3: nullptr);
    sub_10B20();
    if ( v15 == -1 )
    {
      sub_2D550(a1: 24 * v16, a2: 24 * v17);
      v21 = 1;
    }
    else
    {
      byte_60159 = 0;
      sub_10B90(a1: 1);
      sub_10DE0(a1: v12, a2: v16, a3: v17, a4: v19);
      v18 = sub_11460(a1: v16, a2: v17, a3: v13, a4: dword_69CD4 / 24, a5: dword_69CCC / 24, a6: 0);
      sub_10B20();
      dword_69CD0 = 0;
      v1 = sub_2D550(a1: 24 * v16, a2: 24 * v17);
      if ( v18 != 0 && v18 != -1 )
      {
        v2 = v14[8];
        if ( v2 != 7 )
        {
          v2 = v14[8];
          if ( v2 != 3 )
            v9 = 1;
        }
        sub_56523(a1: v2);
        sub_2D060(a1, a2: v13, a3: v18);
        byte_60159 = 1;
        v15 = sub_15CF0(a1, a2: &v4, a3: &v8, a4: 1);
        if ( v15 != -1 || dword_60004 != 0 )
        {
          sub_119B0(a1);
          sub_2DDC0(a1: *v14, a2: v14[1], a3: 1);
          v21 = 1;
        }
        else
        {
          v14 = (unsigned __int8 *)(80 * a1 + dword_69CD8);
          *v14 = v16;
          v14[1] = v17;
          dword_69CD0 = 1;
          sub_2D550(a1: 24 * v16, a2: 24 * v17);
        }
        byte_60159 = 1;
      }
      else if ( v18 == 0 )
      {
        v9 = 0;
        sub_56523(a1: v1);
        byte_60159 = 1;
        v15 = sub_15CF0(a1, a2: &v4, a3: &v8, a4: 0);
        if ( v15 == -1 )
        {
          dword_69CD0 = 1;
          if ( dword_60004 != 0 )
          {
            sub_119B0(a1);
            sub_2DDC0(a1: *v14, a2: v14[1], a3: 1);
            v21 = 1;
          }
        }
        else
        {
          sub_119B0(a1);
          v21 = 1;
        }
        byte_60159 = 1;
      }
    }
  }
  dword_69CD0 = 1;
  free(a1: v13);
  if ( dword_69D90 != 255 )
    funcs_12A33[dword_69D90](a1);
  return funcs_12A48[dword_69CF4]();
}
