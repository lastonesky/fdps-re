// sub_16A90  @0x16A90-0x16E61
// Hex-Rays decompilation, verbatim.
int __cdecl sub_16A90(int a1)
{
  int result; // eax
  int v2; // eax
  int v3; // eax
  _BYTE v4[40]; // [esp+0h] [ebp-44h] BYREF
  int v5; // [esp+28h] [ebp-1Ch]
  int v6; // [esp+2Ch] [ebp-18h]
  int v7; // [esp+30h] [ebp-14h]
  int v8; // [esp+34h] [ebp-10h]
  int i; // [esp+38h] [ebp-Ch]
  int v10; // [esp+3Ch] [ebp-8h]
  int v11; // [esp+40h] [ebp-4h]

  v5 = sub_2CFA0(a1);
  if ( *(unsigned __int8 *)(v5 + 7) < 0x24u || (unsigned int)(result = *(unsigned __int8 *)(v5 + 7)) > 0x27 )
  {
    v5 = sub_16830();
    byte_63FB8 = byte_60159;
    byte_60159 = 0;
    if ( byte_60070 == 0 )
      sub_2BC40();
    sub_2A1C0(a1: aOpwin1Wav);
    v6 = malloc(a1: 64000);
    memmove(a1: v6, a2: 655360, a3: 64000);
    v8 = malloc(a1: 22499);
    sub_2F080(a1: v5 + 15192, a2: 320, a3: v8, a4: 151, a5: 151, a6: 149);
    sub_162F0(a1, a2: v5);
    sub_24E70(a1, a2: -1, a3: v5 + 15192, a4: 320);
    v7 = sub_2CFA0(a1);
    v10 = *(unsigned __int8 *)(v7 + 2);
    for ( i = 0; i < 9; ++i )
      sub_16E70(a1: v6, a2: v5, a3: i);
    sub_170B0(a1: v5, a2: v10, a3: 1);
    v2 = sub_27810(a1, a2: v4);
    v11 = v2;
    if ( v2 != 0 )
    {
      for ( i = 2; i < 12; i += 2 )
      {
        sub_2FBD0(a1: v5 + 15192, a2: 320, a3: 670552, a4: 320, a5: 151, a6: 149, a7: i, a8: i);
        while ( (inp(a1: 986) & 8) == 0 )
          ;
        while ( (inp(a1: 986) & 8) != 0 )
          ;
      }
      sub_2F080(a1: v8, a2: 151, a3: v5 + 15192, a4: 320, a5: 151, a6: 149);
      sub_276C0(a1, a2: 0, a3: -1, a4: v5 + 15192, a5: 320);
      for ( i = 11; i >= 1; i -= 2 )
      {
        sub_2FBD0(a1: v5 + 15192, a2: 320, a3: 670552, a4: 320, a5: 151, a6: 149, a7: i, a8: i);
        while ( (inp(a1: 986) & 8) == 0 )
          ;
        while ( (inp(a1: 986) & 8) != 0 )
          ;
      }
      sub_278B0(a1: v5, a2: v8, a3: a1, a4: 0, a5: -1);
      if ( v11 > 8 )
      {
        sub_276C0(a1, a2: 8, a3: -1, a4: v8, a5: 151);
        for ( i = 1; i < 16; i += 2 )
        {
          sub_2FFC0(
            a1: v8,
            a2: 151,
            a3: v5 + 15192,
            a4: 320,
            a5: 670552,
            a6: 320,
            a7: 151,
            a8: 149,
            a9: dword_653F0,
            a10: byte_643F0,
            a11: i);
          while ( (inp(a1: 986) & 8) == 0 )
            ;
          while ( (inp(a1: 986) & 8) != 0 )
            ;
        }
        sub_2F080(a1: v8, a2: 151, a3: v5 + 15192, a4: 320, a5: 151, a6: 149);
        sub_278B0(a1: v5, a2: v8, a3: a1, a4: 8, a5: -1);
      }
    }
    sub_168D0(a1: v5, a2: v6);
    free(a1: v5);
    free(a1: v6);
    v3 = free(a1: v8);
    return sub_56523(a1: v3);
  }
  return result;
}
