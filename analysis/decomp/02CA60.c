// sub_2CA60  @0x2CA60-0x2CB2E
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2CA60(int a1, int a2)
{
  _BYTE v3[8]; // [esp+0h] [ebp-18h] BYREF
  int v4; // [esp+8h] [ebp-10h]
  int i; // [esp+Ch] [ebp-Ch]
  int v6; // [esp+10h] [ebp-8h]
  int v8; // [esp+30h] [ebp+18h]

  v6 = 0;
  qmemcpy(v3, "#\"$%'", 5);
  v4 = 80 * a1 + dword_69CD8;
  for ( i = 0; i < 5; ++i )
  {
    if ( *(_BYTE *)(v4 + (unsigned __int8)v3[i]) != 0 )
      ++v6;
  }
  if ( v6 == 0 )
    return -1;
  v8 = a2 % v6 + 1;
  for ( i = 0; ; ++i )
  {
    if ( i >= 5 )
      return -1;
    if ( *(_BYTE *)(v4 + (unsigned __int8)v3[i]) != 0 && --v8 == 0 )
      break;
  }
  return i;
}
