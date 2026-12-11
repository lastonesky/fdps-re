// sub_31930  @0x31930-0x31CC9
// Hex-Rays decompilation, verbatim.
int __cdecl sub_31930(int a1, int *a2)
{
  int v2; // eax
  _DWORD v4[3]; // [esp+0h] [ebp-48h] BYREF
  _DWORD v5[3]; // [esp+Ch] [ebp-3Ch] BYREF
  _DWORD v6[3]; // [esp+18h] [ebp-30h] BYREF
  unsigned int v7; // [esp+24h] [ebp-24h]
  int v8; // [esp+28h] [ebp-20h]
  int v9; // [esp+2Ch] [ebp-1Ch]
  int v10; // [esp+30h] [ebp-18h]
  unsigned int v11; // [esp+34h] [ebp-14h]
  int v12; // [esp+38h] [ebp-10h]
  unsigned int v13; // [esp+3Ch] [ebp-Ch]
  int i; // [esp+40h] [ebp-8h]
  char v15; // [esp+44h] [ebp-4h]

  v15 = 0;
  qmemcpy(v4, "<7137<713", 9);
  qmemcpy(v5, "<9369<936", 9);
  qmemcpy(v6, "<<:;<<<:;", 9);
  if ( dword_601A4 >= dword_64114 )
    dword_601A4 = 0;
  v12 = sub_2A110(a1: aMiscVfs, a2: aCanbanCel);
  while ( v15 == 0 )
  {
    v2 = sub_309C0(a1: v4[0], a2: v4[1], a3: v4[2], a4: v5[0], a5: v5[1], a6: v5[2], a7: v6[0], a8: v6[1], a9: v6[2]);
    v13 = (unsigned __int8)sub_5652E(a1: v2);
    v8 = *a2;
    if ( v13 < 0x7F )
    {
      if ( sub_35510(a1: v13) != 0 )
      {
        *a2 = 5;
        sub_31CD0(a1, a2: v8, a3: *a2, a4: v12);
      }
      else
      {
        switch ( v13 )
        {
          case 0x4Bu:
          case 0x48u:
            sub_2A1C0(a1: &a1beepWav[1]);
            *a2 = (*a2 + 4) % 5;
            sub_31CD0(a1, a2: v8, a3: *a2, a4: v12);
            break;
          case 0x4Du:
          case 0x50u:
            sub_2A1C0(a1: &a1beepWav[1]);
            *a2 = (*a2 + 1) % 5;
            sub_31CD0(a1, a2: v8, a3: *a2, a4: v12);
            break;
          case 0x1Cu:
          case 0x39u:
            v15 = 1;
            break;
          case 0xFu:
            dword_601A4 = (dword_601A4 + 1) % dword_64114;
            break;
          default:
            break;
        }
      }
    }
    v11 = (v7 / 5) & 3;
    if ( v11 == 3 )
      v11 = 1;
    v10 = dword_60138 + *(_DWORD *)(dword_60138 + 4 * v11 + 48 * dword_601A4);
    v9 = malloc(a1: 64000);
    memmove(a1: v9, a2: a1, a3: 64000);
    sub_5664B(a1: v10, a2: dword_60174[*a2] + v9 + 320 * dword_6018C[*a2], a3: 24, a4: 24, a5: 320, a6: 0, a7: 0);
    sub_2D930(a1: v12, a2: 6, a3: v9, a4: 320, a5: 3, a6: 174, a7: 0, a8: 0);
    sub_2D930(a1: v12, a2: *a2, a3: v9, a4: 320, a5: 3, a6: 174, a7: 0, a8: 0);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    v11 = v7 / 3 % 5;
    for ( i = 0; i < 5; ++i )
    {
      outp(a1: 968, a2: i - 16);
      outp(a1: 969, a2: *((_BYTE *)v4 + i + v11));
      outp(a1: 969, a2: *((_BYTE *)v5 + i + v11));
      outp(a1: 969, a2: *((_BYTE *)v6 + i + v11));
    }
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    memmove(a1: 655360, a2: v9, a3: 64000);
    while ( v7 == dword_69D64 )
      ;
    v7 = dword_69D64;
    free(a1: v9);
  }
  return free(a1: v12);
}
