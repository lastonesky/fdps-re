// sub_11DA0  @0x11DA0-0x11E4B
// Hex-Rays decompilation, verbatim.
int __cdecl sub_11DA0(_BYTE *a1)
{
  int j; // [esp+0h] [ebp-1Ch]
  int i; // [esp+4h] [ebp-18h]
  int v4; // [esp+8h] [ebp-14h]
  int v5; // [esp+Ch] [ebp-10h]
  int v6; // [esp+10h] [ebp-Ch]
  unsigned __int8 *v7; // [esp+14h] [ebp-8h]

  v4 = 0;
  v7 = (unsigned __int8 *)(dword_60144 + 5);
  v5 = *(__int16 *)dword_60144;
  v6 = *(__int16 *)(dword_60144 + 2);
  for ( i = 0; i < v6; ++i )
  {
    for ( j = 0; j < v5; ++j )
    {
      if ( *v7 != 255 )
      {
        *a1 = j;
        a1[1] = i;
        a1 += 2;
        ++v4;
      }
      v7 += 2;
    }
  }
  return v4;
}
