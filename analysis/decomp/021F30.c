// sub_21F30  @0x21F30-0x220C9
// Hex-Rays decompilation, verbatim.
int __cdecl sub_21F30(int a1, int a2)
{
  int v2; // eax
  int v4; // [esp+0h] [ebp-28h]
  int v5; // [esp+4h] [ebp-24h]
  int v6; // [esp+8h] [ebp-20h]
  int i; // [esp+Ch] [ebp-1Ch]
  int j; // [esp+10h] [ebp-18h]
  int m; // [esp+18h] [ebp-10h]
  int k; // [esp+1Ch] [ebp-Ch]
  _BYTE *v11; // [esp+20h] [ebp-8h]
  int v12; // [esp+40h] [ebp+18h]

  dword_69CD0 = 0;
  byte_60159 = 0;
  v4 = *(unsigned __int8 *)(a2 + a1 + 1);
  v5 = *(unsigned __int8 *)(a2 + a1 + 2);
  v6 = *(unsigned __int8 *)(a2 + a1 + 3);
  v12 = a2 + 4;
  for ( i = 0; i < v5; ++i )
  {
    for ( j = 1; j <= 6; ++j )
    {
      for ( k = 0; k < v4; ++k )
      {
        for ( m = 0; m < v6; ++m )
        {
          v11 = (_BYTE *)sub_2CFA0(a1: *(unsigned __int8 *)(v12 + 2 * m + a1));
          v11[3] = *(_BYTE *)(a1 + v12 + 2 * m + 1);
          if ( j == 6 )
          {
            if ( k == 0 )
            {
              v11[4] = 0;
              if ( v11[3] != 0 )
              {
                if ( v11[3] == 1 )
                {
                  --*v11;
                }
                else if ( v11[3] == 2 )
                {
                  --v11[1];
                }
                else
                {
                  ++*v11;
                }
              }
              else
              {
                ++v11[1];
              }
            }
          }
          else
          {
            v11[4] = j;
          }
        }
        v2 = sub_2BC40();
        sub_2E840(a1: v2);
      }
    }
  }
  dword_69CD0 = 1;
  byte_60159 = 1;
  return 2 * v6 + v12;
}
