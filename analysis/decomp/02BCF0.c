// sub_2BCF0  @0x2BCF0-0x2BFA1
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2BCF0(int a1)
{
  int result; // eax
  _DWORD v2[6]; // [esp+0h] [ebp-28h] BYREF
  int v3; // [esp+18h] [ebp-10h]
  int v4; // [esp+1Ch] [ebp-Ch]
  int i; // [esp+20h] [ebp-8h]
  int v6; // [esp+24h] [ebp-4h]

  if ( dword_69D14 != dword_69D64 )
  {
    for ( i = 0; i < dword_69CDC; ++i )
    {
      dword_69BF0[i] += dword_69C50[i];
      dword_69C08[i] += dword_69C38[i];
    }
    dword_69D14 = dword_69D64;
  }
  sub_2BFB0(a1: v2);
  for ( i = 0; i < dword_69CDC; ++i )
  {
    v6 = v2[i];
    if ( (unsigned __int8)byte_69CFE[v6] < 0xAu )
    {
      v3 = (dword_69BF0[v6] + dword_69C80[v6] * dword_69CE4) >> 3;
      v4 = (dword_69C08[v6] + dword_69C68[v6] * dword_69CE0) >> 3;
      sub_2C0C0(
        a1,
        a2: dword_69CB0[v6],
        a3: dword_69C20[v6],
        a4: dword_60144,
        a5: v3,
        a6: v4,
        a7: dword_69C98[v6],
        a8: (unsigned __int8)byte_69CF8[v6]);
    }
  }
  sub_2C430(a1);
  sub_2CFD0(a1, a2: 0);
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= dword_69CDC )
      break;
    v6 = v2[i];
    if ( (unsigned __int8)byte_69CFE[v6] > 0xAu )
    {
      v3 = (dword_69BF0[v6] + dword_69C80[v6] * dword_69CE4) >> 3;
      v4 = (dword_69C08[v6] + dword_69C68[v6] * dword_69CE0) >> 3;
      sub_2C0C0(
        a1,
        a2: dword_69CB0[v6],
        a3: dword_69C20[v6],
        a4: dword_60144,
        a5: v3,
        a6: v4,
        a7: dword_69C98[v6],
        a8: (unsigned __int8)byte_69CF8[v6]);
    }
  }
  return result;
}
