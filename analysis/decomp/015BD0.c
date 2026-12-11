// sub_15BD0  @0x15BD0-0x15CE2
// Hex-Rays decompilation, verbatim.
int sub_15BD0()
{
  int result; // eax
  _BYTE v1[24]; // [esp+0h] [ebp-4Ch]
  _BYTE v2[24]; // [esp+18h] [ebp-34h]
  _BYTE v3[24]; // [esp+30h] [ebp-1Ch]
  int i; // [esp+48h] [ebp-4h]

  qmemcpy(v2, dword_14730, sizeof(v2));
  qmemcpy(v1, dword_14748, sizeof(v1));
  qmemcpy(v3, dword_14760, sizeof(v3));
  while ( (inp(a1: 986) & 8) == 0 )
    ;
  result = dword_63FBC;
  if ( dword_63FBC != dword_69D64 )
  {
    result = dword_69D64;
    dword_63FBC = dword_69D64;
    for ( i = 0; i < 8; ++i )
    {
      outp(a1: 968, a2: i + 8);
      outp(a1: 969, a2: v2[i + dword_60014]);
      outp(a1: 969, a2: v1[i + dword_60014]);
      outp(a1: 969, a2: v3[i + dword_60014]);
      result = i;
    }
    if ( --dword_60014 == -1 )
      dword_60014 = 15;
  }
  return result;
}
