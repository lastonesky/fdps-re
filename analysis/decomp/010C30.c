// sub_10C30  @0x10C30-0x10D9D
// Hex-Rays decompilation, verbatim.
_BYTE *__cdecl sub_10C30(int a1, int a2)
{
  _BYTE *v2; // eax
  _BYTE *v3; // eax
  _BYTE *v4; // eax
  _BYTE *v5; // eax
  _BYTE *result; // eax
  int v7; // [esp+54h] [ebp-8h]
  int v8; // [esp+58h] [ebp-4h]

  if ( dword_60144 != 0 )
  {
    v7 = *(__int16 *)dword_60144;
    v8 = *(__int16 *)(dword_60144 + 2);
    if ( a1 != 0 )
    {
      v2 = (_BYTE *)(dword_60144 + 2 * (a1 - 1 + a2 * *(__int16 *)dword_60144) + 4);
      *v2 |= 0x80u;
    }
    if ( a2 != 0 )
    {
      v3 = (_BYTE *)(dword_60144 + 2 * (a1 + (a2 - 1) * *(__int16 *)dword_60144) + 4);
      *v3 |= 0x80u;
    }
    if ( v7 - 1 > a1 )
    {
      v4 = (_BYTE *)(dword_60144 + 2 * (a1 + 1 + a2 * *(__int16 *)dword_60144) + 4);
      *v4 |= 0x80u;
    }
    if ( v8 - 1 > a2 )
    {
      v5 = (_BYTE *)(dword_60144 + 2 * (a1 + (a2 + 1) * *(__int16 *)dword_60144) + 4);
      *v5 |= 0x80u;
    }
    result = (_BYTE *)(dword_60144 + 2 * (a1 + v7 * a2) + 4);
    *result |= 0x40u;
  }
  return result;
}
