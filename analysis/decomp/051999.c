// fgets  @0x51999-0x51A0E
// Hex-Rays decompilation, verbatim.
_BYTE *__cdecl fgets(_BYTE *a1, int a2, int a3)
{
  _BYTE *v3; // ebp
  _BYTE *v5; // ebx
  int v7; // [esp+0h] [ebp-18h]
  int v8; // [esp+4h] [ebp-14h]

  v3 = a1;
  v8 = *(_DWORD *)(a3 + 12) & 0x30;
  v5 = a1;
  *(_BYTE *)(a3 + 12) &= 0xCFu;
  do
  {
    if ( --a2 <= 0 )
      break;
    v7 = fgetc(a1: a3);
    if ( v7 == -1 )
      break;
    *v5++ = v7;
  }
  while ( (_BYTE)v7 != 10 );
  if ( v7 == -1 && (v5 == a1 || (*(_BYTE *)(a3 + 12) & 0x20) != 0) )
    v3 = nullptr;
  else
    *v5 = 0;
  *(_DWORD *)(a3 + 12) |= v8;
  return v3;
}
