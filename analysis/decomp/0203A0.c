// sub_203A0  @0x203A0-0x2057F
// Hex-Rays decompilation, verbatim.
int __cdecl sub_203A0(int a1, int a2)
{
  _BYTE *v2; // eax
  _BYTE *v4; // [esp+0h] [ebp-Ch]
  int v5; // [esp+4h] [ebp-8h]
  int v6; // [esp+8h] [ebp-4h]

  v6 = 0;
  v4 = (_BYTE *)malloc(a1: 22046);
  sub_2F080(a1: 693769, a2: 320, a3: v4, a4: 302, a5: 302, a6: 73);
  *v4 = 0;
  v4[301] = 0;
  v4[21744] = 0;
  v2 = v4;
  v4[22045] = 0;
  do
  {
    if ( (unsigned __int8)sub_5652E(a1: v2) <= 0x7Fu )
      break;
    v5 = malloc(a1: 86400);
    if ( byte_60070 != 0 )
      sub_2F080(a1: 656644, a2: 320, a3: v5 + 8664, a4: 360, a5: 312, a6: 192);
    else
      sub_2BCF0(a1: v5);
    sub_2F120(a1: v4, a2: 302, a3: v5 + 50429, a4: 360, a5: 302, a6: 73);
    if ( a1 != 0 )
      sub_15B80(a1: (int)&loc_106BC + v5, a2: 360, a3: ((v6 / 3) & 3) + 72);
    if ( dword_60120 != 0 )
      sub_5664B(a1: dword_60120, a2: v5 + 39632, a3: 125, a4: 100, a5: 360, a6: 0, a7: 0);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v5 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
    while ( v6 == dword_69D64 )
      ;
    v6 = dword_69D64;
    v2 = (_BYTE *)free(a1: v5);
    --a2;
  }
  while ( a2 != 0 );
  return free(a1: v4);
}
