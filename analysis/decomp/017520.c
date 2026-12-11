// sub_17520  @0x17520-0x176D6
// Hex-Rays decompilation, verbatim.
unsigned int __cdecl sub_17520(int a1, int a2, int a3, int a4, char a5)
{
  unsigned int result; // eax
  _BYTE v6[20]; // [esp+0h] [ebp-40h] BYREF
  _WORD v7[10]; // [esp+14h] [ebp-2Ch] BYREF
  char v8[8]; // [esp+28h] [ebp-18h] BYREF
  int v9; // [esp+30h] [ebp-10h]
  int v10; // [esp+34h] [ebp-Ch]
  signed int i; // [esp+38h] [ebp-8h]
  int v12; // [esp+3Ch] [ebp-4h]

  strcpy(v8, "%.3d");
  v9 = 1;
  if ( a4 != 0 )
  {
    for ( i = 0; i < a4; ++i )
      v9 *= 10;
    if ( a3 < v9 )
    {
      v8[2] = a4 + 48;
      sprintf(a1: v7, a2: v8, a3);
    }
    else
    {
      for ( i = 0; i < a4; ++i )
        *((_BYTE *)v7 + i) = 63;
      *((_BYTE *)v7 + a4) = 0;
    }
  }
  else
  {
    sprintf(a1: v7, a2: "%d", a3);
  }
  if ( a5 != 0 && a3 >= 0 )
  {
    strcpy(a1: v6, a2: v7);
    v7[0] = word_615AC;
    strcat(a1: v7, a2: v6);
  }
  for ( i = 0; ; ++i )
  {
    result = strlen(a1: v7);
    if ( result <= i )
      break;
    v12 = *((unsigned __int8 *)v7 + i);
    if ( (unsigned int)v12 >= 0x30 && v12 <= 57 )
    {
      v12 -= 48;
    }
    else
    {
      switch ( v12 )
      {
        case '-':
          v12 = 11;
          break;
        case '+':
          v12 = 10;
          break;
        case '?':
          v12 = 12;
          break;
        default:
          v12 = 0;
          break;
      }
    }
    v10 = dword_643DC + *(_DWORD *)(dword_643DC + 4 * (v12 + 13 * dword_6000C) + 15);
    sub_5664B(a1: v10, a2: a1 + 6 * i, a3: 6, a4: 8, a5: a2, a6: 0, a7: 0);
  }
  return result;
}
