// sub_1FBD0  @0x1FBD0-0x1FD1E
// Hex-Rays decompilation, verbatim.
int __cdecl sub_1FBD0(int a1, int a2)
{
  int result; // eax
  unsigned __int8 *v3; // [esp+0h] [ebp-14h]
  int v4; // [esp+4h] [ebp-10h]
  int v5; // [esp+8h] [ebp-Ch]
  int i; // [esp+Ch] [ebp-8h]
  int v7; // [esp+10h] [ebp-4h]

  v7 = 0;
  v3 = (unsigned __int8 *)sub_2CFA0(a1);
  v4 = *v3;
  v5 = v3[1];
  result = dword_69CE4 / 24 - 1;
  if ( result < v4 )
  {
    result = dword_69CE4 / 24 + 13;
    if ( result > v4 )
    {
      result = dword_69CE0 / 24 - 1;
      if ( result <= v5 )
      {
        result = dword_69CE0 / 24 + 8;
        if ( result >= v5 )
        {
          for ( i = 0; i < 4; ++i )
          {
            if ( *(_BYTE *)(i + a2) != 0 )
            {
              if ( i == 1 )
                byte_64120[dword_64378 + 1] = 8;
              else
                byte_64120[i + dword_64378] = 6 * i + 1;
              byte_641E8[i + dword_64378] = a1;
              byte_642B0[i + dword_64378] = *(_BYTE *)(i + a2);
              ++v7;
            }
          }
          dword_64378 += v7;
          return v7;
        }
      }
    }
  }
  return result;
}
