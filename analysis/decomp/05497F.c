// _EFG_Format  @0x5497F-0x54A67
// Hex-Rays decompilation, verbatim.
_BYTE *__cdecl EFG_Format(_BYTE *a1, int *a2, int a3)
{
  _BYTE *v3; // ebx
  _BYTE *result; // eax
  char v5; // cl
  int v6; // ebp
  int v7; // eax
  _DWORD v8[6]; // [esp+0h] [ebp-18h] BYREF

  v3 = a1;
  *(_DWORD *)(a3 + 12) = 0;
  result = a1;
  v5 = *(_BYTE *)(a3 + 21);
  v6 = 0;
  if ( (unsigned __int8)v5 < 0x47u )
  {
    if ( (unsigned __int8)v5 < 0x45u )
      return result;
    if ( (unsigned __int8)v5 > 0x45u )
      goto LABEL_16;
    goto LABEL_15;
  }
  if ( (unsigned __int8)v5 <= 0x47u )
    goto LABEL_12;
  if ( (unsigned __int8)v5 < 0x66u )
  {
    if ( v5 != 101 )
      return result;
    goto LABEL_15;
  }
  if ( (unsigned __int8)v5 > 0x66u )
  {
    if ( v5 != 103 )
      return result;
LABEL_12:
    if ( *(_DWORD *)(a3 + 8) == 0 )
      *(_DWORD *)(a3 + 8) = 1;
    v5 -= 2;
LABEL_15:
    v6 = 1;
  }
LABEL_16:
  v7 = *a2 + 8;
  *a2 = v7;
  v8[0] = *(_DWORD *)(v7 - 8);
  v8[1] = *(_DWORD *)(v7 - 4);
  if ( *(_DWORD *)(a3 + 8) == -1 )
    *(_DWORD *)(a3 + 8) = 6;
  FtoS(a1, a2: v8, a3: *(_DWORD *)(a3 + 8), a4: 0, a5: 39, a6: v6, a7: 3, a8: v5, a9: *(_BYTE *)(a3 + 21) & 0x5F);
  if ( *a1 == 42 )
    *(_BYTE *)(a3 + 22) = 42;
  a1[39] = 0;
  while ( *v3 == 32 )
    ++v3;
  forcedecpt(a1: v3, a2: a3);
  *(_DWORD *)(a3 + 8) = -1;
  return v3;
}
