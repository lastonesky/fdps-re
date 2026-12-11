// sub_30F80  @0x30F80-0x312AA
// Hex-Rays decompilation, verbatim.
int __fastcall sub_30F80(int a1)
{
  int v2; // eax
  int v3; // [esp+4h] [ebp-14h]
  int v4; // [esp+8h] [ebp-10h]
  int v5; // [esp+8h] [ebp-10h]
  int v6; // [esp+Ch] [ebp-Ch] BYREF
  int v7; // [esp+10h] [ebp-8h]

  v6 = 0;
  sub_56523(a1);
  if ( byte_643EB != 0 )
    return 0;
  if ( dword_69CF4 > 15 && dword_69CF4 <= 17 || dword_69CF4 == 21 || dword_69CF4 == 22 || dword_69CF4 > 25 )
  {
    sub_30960(a1: -1);
    if ( byte_60131 == 0 )
    {
      memset(a1: 655360, a2: 0, a3: 64000);
      sub_22F10(a1: dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
      v4 = malloc(a1: 64000);
      memset(a1: v4, a2: 0, a3: 64000);
      sub_241B0(a1: v4);
      free(a1: v4);
    }
  }
  else
  {
    byte_60070 = 1;
    dword_69D84 = sub_2A110(a1: aMiscVfs, a2: aShopwinCel);
    sub_312B0();
    sub_30960(a1: 2);
    do
    {
      v5 = malloc(a1: 64000);
      v3 = sub_2A110(a1: aMiscVfs, a2: aVillageCel);
      sub_2D930(a1: v3, a2: 0, a3: v5, a4: 320, a5: 0, a6: 0, a7: 0, a8: 0);
      free(a1: v3);
      sub_314F0(a1: v5, a2: dword_60174[v6], a3: dword_6018C[v6], a4: 1);
      sub_31930(a1: v5, a2: &v6);
      sub_314F0(a1: v5, a2: dword_60174[v6], a3: dword_6018C[v6], a4: 0);
      free(a1: v5);
      switch ( v6 )
      {
        case 1:
          v2 = sub_35A30();
          if ( dword_69CF4 > 15 && dword_69CF4 <= 17 || dword_69CF4 == 21 || dword_69CF4 == 22 || dword_69CF4 > 25 )
            v6 = 0;
          break;
        case 2:
          v2 = sub_35810();
          break;
        case 3:
          v2 = sub_355D0();
          break;
        case 4:
          v2 = sub_35D40();
          break;
        case 5:
          v2 = sub_35F80();
          break;
        default:
          v2 = v6 - 1;
          break;
      }
      sub_56523(a1: v2);
    }
    while ( v6 != 0 && byte_643EB == 0 );
    free(a1: dword_69D84);
    free(a1: dword_69D80);
    byte_60070 = 0;
    dword_60150 = 0;
    dword_69CD8 = 0;
  }
  v7 = (unsigned __int8)byte_60158;
  byte_60158 = 0;
  sub_30960(a1: -1);
  if ( byte_643EB == 0 )
    (*(&funcs_2A82E + dword_69CF4))();
  byte_60158 = v7;
  byte_60131 = 0;
  sub_30A30(a1: dword_69CF4, a2: 0);
  return v6;
}
