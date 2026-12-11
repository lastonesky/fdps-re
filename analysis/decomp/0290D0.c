// sub_290D0  @0x290D0-0x291D2
// Hex-Rays decompilation, verbatim.
int __cdecl sub_290D0(int a1)
{
  int result; // eax
  _BYTE v2[40]; // [esp+0h] [ebp-7Ch] BYREF
  _BYTE v3[40]; // [esp+28h] [ebp-54h]
  _BYTE v4[40]; // [esp+50h] [ebp-2Ch]
  int i; // [esp+78h] [ebp-4h]

  qmemcpy(v2, "??????????99????????????", sizeof(v2));
  qmemcpy(v3, "", sizeof(v3));
  qmemcpy(v4, "", sizeof(v4));
  for ( i = 0; i < 4; ++i )
  {
    outp(a1: 968, a2: 0);
    outp(a1: 969, a2: v2[a1]);
    outp(a1: 969, a2: v3[a1]);
    outp(a1: 969, a2: v4[a1]);
    sub_2BC40();
    outp(a1: 968, a2: 0);
    outp(a1: 969, a2: 0);
    outp(a1: 969, a2: 0);
    outp(a1: 969, a2: 0);
    sub_2BC40();
    result = i;
  }
  return result;
}
