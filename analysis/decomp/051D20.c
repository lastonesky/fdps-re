// parse_offset  @0x51D20-0x51E37
// Hex-Rays decompilation, verbatim.
_BYTE *__cdecl parse_offset(_BYTE *a1, void *a2, _DWORD *a3)
{
  _BYTE *v3; // edx
  _BYTE *v4; // esi
  unsigned __int8 v5; // bl
  unsigned int v6; // ebp
  int v7; // ebp
  _BYTE *v8; // eax
  _BYTE *v9; // eax
  int v10; // esi
  int v12; // [esp+0h] [ebp-1Ch] BYREF
  int v13; // [esp+4h] [ebp-18h] BYREF
  _DWORD v14[5]; // [esp+8h] [ebp-14h] BYREF

  v3 = a1;
  if ( *a1 == 58 )
    v3 = a1 + 1;
  v4 = v3;
  while ( 1 )
  {
    v5 = *v3;
    if ( *v3 == 0 || v5 == 44 || v5 == 45 || v5 == 43 || v5 >= 0x30u && v5 <= 0x39u )
      break;
    ++v3;
  }
  v6 = v3 - v4;
  if ( v3 - v4 > 30 )
    v6 = 30;
  qmemcpy(a2, v4, v6);
  *((_BYTE *)a2 + v6) = 0;
  v7 = 0;
  if ( v5 == 45 )
  {
    v7 = 1;
LABEL_16:
    ++v3;
    goto LABEL_17;
  }
  if ( v5 == 43 )
    goto LABEL_16;
LABEL_17:
  if ( *v3 >= 0x30u && *v3 <= 0x39u )
  {
    v12 = 0;
    v13 = 0;
    v14[0] = 0;
    v8 = (_BYTE *)parse_time(a1: (unsigned int)v3, a2: v14);
    v3 = v8;
    if ( *v8 == 58 )
    {
      v9 = (_BYTE *)parse_time(a1: (unsigned int)(v8 + 1), a2: &v13);
      v3 = v9;
      if ( *v9 == 58 )
        v3 = (_BYTE *)parse_time(a1: (unsigned int)(v9 + 1), a2: &v12);
    }
    v10 = 60 * (60 * v14[0] + v13) + v12;
    *a3 = v10;
    if ( v7 != 0 )
      *a3 = -v10;
  }
  return v3;
}
