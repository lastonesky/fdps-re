// sub_10B20  @0x10B20-0x10B8E
// Hex-Rays decompilation, verbatim.
int sub_10B20()
{
  int result; // eax
  int v1; // [esp+0h] [ebp-10h]
  int v2; // [esp+4h] [ebp-Ch]
  int i; // [esp+8h] [ebp-8h]
  _BYTE *v4; // [esp+Ch] [ebp-4h]

  if ( dword_60144 != 0 )
  {
    v4 = (_BYTE *)(dword_60144 + 4);
    v1 = *(__int16 *)dword_60144;
    v2 = *(__int16 *)(dword_60144 + 2);
    for ( i = 0; ; ++i )
    {
      result = v2 * v1;
      if ( v2 * v1 <= i )
        break;
      *v4 &= 0x3Fu;
      v4[1] = -1;
      v4 += 2;
    }
  }
  return result;
}
