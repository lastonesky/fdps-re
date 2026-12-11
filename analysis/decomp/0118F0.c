// sub_118F0  @0x118F0-0x119AD
// Hex-Rays decompilation, verbatim.
int __cdecl sub_118F0(int a1, int a2)
{
  int result; // eax
  int i; // [esp+0h] [ebp-14h]
  int v4; // [esp+8h] [ebp-Ch]
  _BYTE *v5; // [esp+Ch] [ebp-8h]
  unsigned __int8 *v6; // [esp+10h] [ebp-4h]

  v4 = *(__int16 *)dword_60144;
  v6 = (unsigned __int8 *)dword_69CD8;
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= dword_60150 )
      break;
    if ( i != a1 )
    {
      v5 = (_BYTE *)(dword_60144 + 2 * (v6[1] * v4 + *v6) + 5);
      if ( (v6[5] & 1) == 0 )
      {
        if ( a2 != 0 )
        {
          if ( v6[6] != 0 )
            *v5 = -1;
        }
        else if ( v6[6] == 0 )
        {
          *v5 = -1;
        }
      }
    }
    v6 += 80;
  }
  return result;
}
