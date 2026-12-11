// sub_32480  @0x32480-0x327D1
// Hex-Rays decompilation, verbatim.
int __cdecl sub_32480(int a1)
{
  _DWORD v2[12]; // [esp+0h] [ebp-58h] BYREF
  int v3; // [esp+30h] [ebp-28h]
  int v4; // [esp+34h] [ebp-24h]
  int v5; // [esp+38h] [ebp-20h]
  int v6; // [esp+3Ch] [ebp-1Ch]
  int i; // [esp+40h] [ebp-18h]
  int v8; // [esp+44h] [ebp-14h]
  int v9; // [esp+48h] [ebp-10h]
  int v10; // [esp+4Ch] [ebp-Ch]
  unsigned int v11; // [esp+50h] [ebp-8h]
  unsigned int v13; // [esp+6Ch] [ebp+14h]

  v9 = 0;
  v4 = sub_31470(a1, a2: (int)v2);
  if ( dword_601AC >= v4 )
  {
    dword_601A8 = 0;
    dword_601AC = 0;
  }
  while ( v9 == 0 )
  {
    sub_309C0();
    v10 = sub_178E0();
    if ( v10 == 1 )
    {
      v9 = -1;
    }
    else if ( v10 == 28 || v10 == 57 )
    {
      v9 = 1;
    }
    else
    {
      if ( v10 == 77 && v4 - 1 > dword_601AC )
      {
        if ( dword_601A8 + 6 <= ++dword_601AC )
          dword_601A8 += 2;
      }
      else if ( v10 == 75 && dword_601AC > 0 )
      {
        if ( --dword_601AC < dword_601A8 )
          dword_601A8 -= 2;
      }
      else if ( v10 == 72 && dword_601AC > 1 )
      {
        dword_601AC -= 2;
        if ( dword_601AC < dword_601A8 )
          dword_601A8 -= 2;
      }
      else
      {
        if ( v10 != 80 || v4 - 2 <= dword_601AC )
          goto LABEL_33;
        dword_601AC += 2;
        if ( dword_601A8 + 6 <= dword_601AC )
          dword_601A8 += 2;
      }
      sub_2A1C0(a1: (int)&a1beepWav[1]);
    }
LABEL_33:
    v3 = malloc(a1: 23712);
    sub_2D930(a1: dword_69D84, a2: 0, a3: v3, a4: 312, a5: 0, a6: 0, a7: 0, a8: 0);
    for ( i = 0; i < 6; ++i )
    {
      v8 = dword_601A8 + i;
      if ( dword_601A8 + i < v4 )
      {
        v5 = 145 * (i & 1) + 16;
        v6 = 19 * (i / 2) + 11;
        if ( dword_601AC == v8 )
          sub_2D930(a1: dword_643A8, a2: 1, a3: v3, a4: 312, a5: v5 - 5, a6: v6 - 1, a7: 0, a8: 0);
        sub_327E0(a1: v2[v8], a2: v5 + v3 + 312 * v6, a3: 312);
      }
    }
    v13 = (v11 / 5) & 1;
    if ( dword_601A8 != 0 )
      sub_15B80(a1: v3 + 1710, a2: 312, a3: v13 + 68);
    if ( dword_601A8 + 6 < v4 )
      sub_15B80(a1: v3 + 20118, a2: 312, a3: v13 + 70);
    sub_15BD0();
    sub_2F080(a1: v3 + 941, a2: 312, a3: 695368, a4: 320, a5: 304, a6: 67);
    while ( v11 == dword_69D64 )
      ;
    v11 = dword_69D64;
    free(a1: v3);
  }
  if ( v9 <= 0 )
    return -1;
  else
    return v2[dword_601AC];
}
