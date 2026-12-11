// sub_300F0  @0x300F0-0x30230
// Hex-Rays decompilation, verbatim.
int __cdecl sub_300F0(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11)
{
  int result; // eax
  int i; // [esp+0h] [ebp-20h]
  int j; // [esp+4h] [ebp-1Ch]
  int v14; // [esp+8h] [ebp-18h]
  int v15; // [esp+Ch] [ebp-14h]
  int v16; // [esp+10h] [ebp-10h]
  int v17; // [esp+18h] [ebp-8h]
  int v18; // [esp+1Ch] [ebp-4h]

  v16 = a2;
  v18 = a1;
  if ( a11 > 8 )
  {
    v17 = a1;
    a1 = a3;
    a3 = v17;
    v14 = a2;
    a2 = a4;
    a4 = v14;
    a11 = 16 - a11;
  }
  for ( i = 0; ; ++i )
  {
    result = i;
    if ( i >= a8 )
      break;
    for ( j = 0; j < a7; ++j )
    {
      if ( *(_BYTE *)(j + v18) != 0 )
      {
        v15 = ((*(_DWORD *)((a11 << 10) + a9 + 4 * *(unsigned __int8 *)(j + a3) + 9216)
              + *(_DWORD *)((a11 << 10) + a9 + 4 * *(unsigned __int8 *)(j + a1))) >> 4)
            & 0xF0F0F;
        *(_BYTE *)(j + a5) = *(_BYTE *)(((v15 >> 12) | (unsigned __int16)v15) + a10);
      }
    }
    a1 += a2;
    a3 += a4;
    v18 += v16;
    a5 += a6;
  }
  return result;
}
