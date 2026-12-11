// parse_rule  @0x51E37-0x51F3D
// Hex-Rays decompilation, verbatim.
_BYTE *__cdecl parse_rule(_BYTE *a1, _DWORD *a2)
{
  _BYTE *v2; // edx
  int v3; // esi
  _BYTE *v4; // ecx
  _BYTE *v5; // edx
  _BYTE *v6; // ecx
  _BYTE *v7; // eax
  _BYTE *v8; // eax
  int v10; // [esp+0h] [ebp-18h] BYREF
  int v11; // [esp+4h] [ebp-14h] BYREF
  int v12; // [esp+8h] [ebp-10h] BYREF
  _DWORD v13[3]; // [esp+Ch] [ebp-Ch] BYREF

  v2 = a1;
  v3 = -1;
  if ( *a1 == 74 )
  {
    v3 = 1;
    v2 = a1 + 1;
  }
  if ( *v2 == 77 )
  {
    ++v2;
    v3 = 0;
  }
  a2[8] = v3;
  v4 = (_BYTE *)parse_time(a1: (unsigned int)v2, a2: v13);
  v5 = v4;
  if ( v3 != 0 )
  {
    a2[7] = v13[0];
  }
  else
  {
    a2[4] = v13[0] - 1;
    if ( *v4 == 46 )
    {
      v6 = (_BYTE *)parse_time(a1: (unsigned int)(v4 + 1), a2: v13);
      v5 = v6;
      a2[3] = v13[0];
      if ( *v6 == 46 )
      {
        v5 = (_BYTE *)parse_time(a1: (unsigned int)(v6 + 1), a2: v13);
        a2[6] = v13[0];
      }
    }
    a2[7] = 0;
  }
  v12 = 2;
  v10 = 0;
  v11 = 0;
  if ( *v5 == 47 )
  {
    v7 = (_BYTE *)parse_time(a1: (unsigned int)(v5 + 1), a2: &v12);
    v5 = v7;
    if ( *v7 == 58 )
    {
      v8 = (_BYTE *)parse_time(a1: (unsigned int)(v7 + 1), a2: &v11);
      v5 = v8;
      if ( *v8 == 58 )
        v5 = (_BYTE *)parse_time(a1: (unsigned int)(v8 + 1), a2: &v10);
    }
  }
  *a2 = v10;
  a2[1] = v11;
  a2[2] = v12;
  return v5;
}
