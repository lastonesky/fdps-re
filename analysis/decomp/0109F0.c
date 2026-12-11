// sub_109F0  @0x109F0-0x10B1B
// Hex-Rays decompilation, verbatim.
int __cdecl sub_109F0(int a1, int a2, int a3, int a4, int a5)
{
  int v5; // ebx
  int i; // [esp+0h] [ebp-1Ch]
  int v8; // [esp+8h] [ebp-14h]
  int v9; // [esp+Ch] [ebp-10h]
  int v10; // [esp+10h] [ebp-Ch]
  unsigned __int8 *v11; // [esp+14h] [ebp-8h]

  v10 = 0;
  for ( i = 0; i < dword_60150; ++i )
  {
    v11 = (unsigned __int8 *)(80 * i + dword_69CD8);
    v8 = v11[1];
    v5 = abs(a1: (unsigned int)*v11 - a1);
    v9 = abs(a1: v8 - a2) + v5;
    if ( (v11[5] & 1) == 0
      && v9 < a3
      && (a5 == 0 && v11[6] == 0
       || a5 == 1 && v11[6] != 0
       || a5 == 2 && v11[6] == 2 && (v11[5] & 0x80) != 0
       || a5 == 3 && v11[6] == 2) )
    {
      if ( a4 != 0 )
        *(_BYTE *)(v10 + a4) = i;
      ++v10;
    }
  }
  return v10;
}
