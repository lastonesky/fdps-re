// sub_17980  @0x17980-0x17C82
// Hex-Rays decompilation, verbatim.
int __fastcall sub_17980(int a1)
{
  int v1; // eax
  _BYTE *v3; // [esp+0h] [ebp-20h]
  int v4; // [esp+4h] [ebp-1Ch]
  int v5; // [esp+8h] [ebp-18h]
  int v6; // [esp+Ch] [ebp-14h]
  int v7; // [esp+10h] [ebp-10h]
  unsigned int v8; // [esp+14h] [ebp-Ch]

  v5 = 0;
  v6 = 0;
  v7 = 0;
  sub_56523(a1);
  v3 = (_BYTE *)malloc(a1: 22046);
  sub_2F080(a1: 693769, a2: 320, a3: v3, a4: 302, a5: 302, a6: 73);
  *v3 = 0;
  v3[301] = 0;
  v3[21744] = 0;
  v3[22045] = 0;
  while ( v7 == 0 )
  {
    sub_2E840();
    v4 = malloc(a1: 86400);
    if ( byte_60070 != 0 )
      sub_2F080(a1: 656644, a2: 320, a3: v4 + 8664, a4: 360, a5: 312, a6: 192);
    else
      sub_2BCF0(a1: v4);
    sub_2F120(a1: v3, a2: 302, a3: v4 + 50429, a4: 360, a5: 302, a6: 73);
    if ( dword_60120 != 0 )
      sub_5664B(a1: dword_60120, a2: v4 + 39632, a3: 125, a4: 100, a5: 360, a6: 0, a7: 0);
    if ( v6 != 0 )
    {
      sub_2D930(a1: dword_643E0, a2: 8, a3: v4, a4: 360, a5: 249, a6: 123, a7: 0, a8: 0);
      sub_2D930(a1: dword_643E0, a2: v5 / 3 % 4 + 9, a3: v4, a4: 360, a5: 275, a6: 123, a7: 0, a8: 0);
    }
    else
    {
      sub_2D930(a1: dword_643E0, a2: 13, a3: v4, a4: 360, a5: 275, a6: 123, a7: 0, a8: 0);
      sub_2D930(a1: dword_643E0, a2: v5 / 3 % 4 + 4, a3: v4, a4: 360, a5: 249, a6: 123, a7: 0, a8: 0);
    }
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v4 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
    while ( v5 == dword_69D64 )
      ;
    v5 = dword_69D64;
    v1 = free(a1: v4);
    v8 = (unsigned __int8)sub_5652E(a1: v1);
    if ( v8 < 0x7F )
    {
      switch ( v8 )
      {
        case 0x1Cu:
        case 0x39u:
          v7 = 1;
          break;
        case 1u:
        case 0x53u:
          v7 = 1;
          v6 = -1;
          break;
        case 0x4Bu:
          v6 = 0;
          break;
        case 0x4Du:
          v6 = 1;
          break;
        default:
          break;
      }
    }
  }
  free(a1: v3);
  return v6;
}
