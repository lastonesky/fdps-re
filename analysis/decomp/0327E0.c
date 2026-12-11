// sub_327E0  @0x327E0-0x329AA
// Hex-Rays decompilation, verbatim.
int __cdecl sub_327E0(int a1, int a2, int a3)
{
  unsigned __int8 *v4; // [esp+0h] [ebp-8h]
  int v5; // [esp+4h] [ebp-4h]

  sub_1FF30(a1: dword_643D0, a2: a1 + 201, a3: a2, a4: a3, a5: 208, a6: 0, a7: 109);
  v4 = (unsigned __int8 *)sub_18B30(a1);
  v5 = a2 + 8 * a3 + 84;
  sub_15B80(a1: a2 - a3 + 84, a2: a3, a3: 41);
  sub_17520(a1: a2 + 100, a2: a3, a3: *(unsigned __int16 *)(v4 + 19), a4: 5, a5: 0);
  if ( *v4 != 0 && *v4 <= 0x15u )
  {
    sub_15B80(a1: v5, a2: a3, a3: 64);
    return sub_17520(a1: a2 + 8 * a3 + 106, a2: a3, a3: *(__int16 *)(v4 + 1), a4: 4, a5: 0);
  }
  else if ( *v4 > 0x27u )
  {
    if ( v4[13] == 11 )
    {
      sub_15B80(a1: v5, a2: a3, a3: 62);
      return sub_17520(a1: a2 + 8 * a3 + 106, a2: a3, a3: *((__int16 *)v4 + 7), a4: 4, a5: 0);
    }
    else if ( v4[13] == 12 )
    {
      sub_15B80(a1: v5, a2: a3, a3: 63);
      return sub_17520(a1: a2 + 8 * a3 + 106, a2: a3, a3: *((__int16 *)v4 + 7), a4: 4, a5: 0);
    }
    else
    {
      return sub_15B80(a1: v5, a2: a3, a3: 67);
    }
  }
  else
  {
    sub_15B80(a1: v5, a2: a3, a3: 65);
    return sub_17520(a1: a2 + 8 * a3 + 106, a2: a3, a3: *(__int16 *)(v4 + 5), a4: 4, a5: 0);
  }
}
