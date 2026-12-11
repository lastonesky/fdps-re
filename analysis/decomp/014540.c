// sub_14540  @0x14540-0x146C2
// Hex-Rays decompilation, verbatim.
int __cdecl sub_14540(int *a1, char a2)
{
  int v3; // [esp+4h] [ebp-34h]
  int v4; // [esp+Ch] [ebp-2Ch]
  int v5; // [esp+10h] [ebp-28h]
  int v6; // [esp+20h] [ebp-18h]
  int v7; // [esp+24h] [ebp-14h]

  if ( a2 == 1 )
  {
    a1[1] = 0;
    *a1 = 0;
    return 0;
  }
  else
  {
    v7 = a1[2];
    if ( *(_BYTE *)v7 == 83 || *(_BYTE *)(v7 + 1) == 65 || *(_BYTE *)(v7 + 2) == 70 )
      v6 = *(unsigned __int16 *)(v7 + 12);
    else
      v6 = 0;
    if ( v6 != 0 )
    {
      ++a1[1];
      v5 = a1[2];
      v4 = *a1;
      if ( *(unsigned __int16 *)(v5 + 12) > *a1 && v4 >= 0 )
        v3 = *(_DWORD *)(4 * v4 + *(_DWORD *)(v5 + 14) + v5) + v5;
      else
        v3 = 0;
      if ( *(__int16 *)(v3 + 2) > a1[1] )
        return 0;
      a1[1] = 0;
      if ( ++*a1 < v6 )
      {
        return 0;
      }
      else
      {
        a1[1] = 0;
        if ( a2 != 0 )
          *a1 = v6 - 1;
        else
          *a1 = 0;
        return 1;
      }
    }
    else
    {
      return -1;
    }
  }
}
