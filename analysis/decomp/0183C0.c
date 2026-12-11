// sub_183C0  @0x183C0-0x184D8
// Hex-Rays decompilation, verbatim.
int sub_183C0()
{
  int result; // eax
  int v1; // [esp+0h] [ebp-28h] BYREF
  int v2; // [esp+4h] [ebp-24h]
  int v3; // [esp+8h] [ebp-20h]
  int v4; // [esp+Ch] [ebp-1Ch]
  _DWORD v5[4]; // [esp+10h] [ebp-18h] BYREF
  int v6; // [esp+20h] [ebp-8h]
  int v7; // [esp+24h] [ebp-4h] BYREF

  memset(v5, 0, sizeof(v5));
  v7 = 0;
  while ( 1 )
  {
    v1 = byte_60008 != 0 ? 13 : 49;
    v2 = byte_69D70 != 0 ? 14 : 50;
    v3 = byte_60010 != 0 ? 15 : 51;
    v4 = byte_60158 != 0 ? 24 : 60;
    sub_16120(a1: (int)&v1, a2: (int)v5, a3: v7);
    v6 = sub_161F0(a1: (int)&v1, a2: (int)&v1, a3: v5, a4: &v7);
    result = sub_161A0(a1: (int)&v1, a2: (int)v5, a3: v7);
    if ( v6 == -1 )
      break;
    if ( v7 != 0 )
    {
      if ( v7 == 2 )
      {
        byte_60010 ^= 1u;
      }
      else if ( v7 == 3 )
      {
        byte_60158 ^= 1u;
      }
      else
      {
        byte_69D70 ^= 1u;
      }
    }
    else
    {
      byte_60008 ^= 1u;
      sub_30A30(a1: dword_69CF4, a2: 0);
    }
  }
  return result;
}
