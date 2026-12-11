// __brktime  @0x51FDF-0x5211F
// Hex-Rays decompilation, verbatim.
unsigned int *__cdecl _brktime(int a1, unsigned int a2, int a3, unsigned int *a4)
{
  unsigned int v4; // ebx
  unsigned int v5; // ebp
  unsigned int v6; // ebx
  unsigned int v7; // esi
  unsigned int v8; // ebx
  unsigned int i; // eax
  unsigned int v10; // eax
  char *v12; // [esp+0h] [ebp-14h]

  if ( a2 >= 0xA8C0 || a3 <= 0 )
  {
    v4 = a2 - a3;
    v5 = (a2 - a3) / 0x15180 + a1;
  }
  else
  {
    v4 = a2 + 86400 - a3;
    v5 = v4 / 0x15180 + a1 - 1;
  }
  v6 = v4 % 0x15180;
  a4[2] = v6 / 0xE10;
  v6 %= 0xE10u;
  a4[1] = v6 / 0x3C;
  *a4 = v6 % 0x3C;
  v7 = v5 / 0x16E;
  v8 = v5 - 365 * (v5 / 0x16E);
  if ( v5 / 0x16E != 0 )
    v8 -= (v7 - 1) >> 2;
  for ( i = _leapyear(a1: v7 + 1900) + 365; v8 >= i; v8 -= i )
    ++v7;
  a4[5] = v7;
  a4[7] = v8;
  v12 = (char *)&dword_63842 + 2;
  if ( _leapyear(a1: v7 + 1900) != 0 )
    v12 = (char *)&dword_6385C + 2;
  v10 = v8 / 0x1F;
  if ( v8 >= *(int *)&v12[2 * (v8 / 0x1F)] >> 16 )
    ++v10;
  a4[4] = v10;
  a4[3] = v8 - *(__int16 *)&v12[2 * v10] + 1;
  a4[6] = (v5 + 1) % 7;
  return a4;
}
