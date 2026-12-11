// calc_yday  @0x5218E-0x5227F
// Hex-Rays decompilation, verbatim.
int __cdecl calc_yday(_DWORD *a1, int a2)
{
  int v2; // edx
  int v3; // eax
  int v4; // esi
  int v5; // eax
  int v6; // eax
  int v7; // esi
  int v8; // edx
  int v9; // ebp
  int v10; // eax
  _DWORD v12[13]; // [esp+0h] [ebp-34h] BYREF

  v2 = a1[8];
  if ( v2 != 0 )
  {
    if ( v2 == 1 )
      return a1[7] - 1;
    else
      return a1[7];
  }
  else
  {
    if ( _leapyear(a1: a2 + 1900) )
    {
      v3 = a1[4];
      v4 = *(int *)((char *)&dword_6385C + 2 * v3 + 2);
      v5 = *(int *)((char *)&dword_6385C + 2 * v3);
    }
    else
    {
      v6 = a1[4];
      v4 = *(int *)((char *)&dword_63842 + 2 * v6 + 2);
      v5 = *(int *)((char *)&dword_63842 + 2 * v6);
    }
    v7 = (v4 >> 16) - (v5 >> 16);
    memset(v12, 0, 12);
    v12[3] = 1;
    v12[4] = a1[4];
    v12[5] = a2;
    v12[8] = 0;
    mktime(a1: v12);
    v8 = (a1[6] - v12[6] + 7) % 7;
    v9 = a1[3];
    if ( v9 == 5 )
    {
      if ( v8 + 29 <= v7 )
        v10 = 4;
      else
        v10 = 3;
    }
    else
    {
      v10 = v9 - 1;
    }
    return v8 + v12[7] + 7 * v10;
  }
}
