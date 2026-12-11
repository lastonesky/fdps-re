// sub_13E10  @0x13E10-0x13EC6
// Hex-Rays decompilation, verbatim.
int __cdecl sub_13E10(int a1, _BYTE *a2)
{
  int i; // [esp+0h] [ebp-14h]
  int v4; // [esp+4h] [ebp-10h]
  int v5; // [esp+8h] [ebp-Ch]
  int v6; // [esp+Ch] [ebp-8h]

  v5 = *(__int16 *)dword_60144;
  v6 = *(__int16 *)(dword_60144 + 2);
  v4 = 0;
LABEL_2:
  if ( v4 >= v6 )
    return -1;
  for ( i = 0; ; ++i )
  {
    if ( i >= v5 )
    {
      ++v4;
      goto LABEL_2;
    }
    sub_2B790(a1: i, a2: v4);
    if ( (byte_69D08 & 0x60) == 0x20 && word_69D06 == a1 )
      break;
  }
  *a2 = i;
  a2[1] = v4;
  return 0;
}
