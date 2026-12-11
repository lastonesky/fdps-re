// sub_127C0  @0x127C0-0x12951
// Hex-Rays decompilation, verbatim.
int __cdecl sub_127C0(int a1, int a2)
{
  int v2; // ebx
  int i; // [esp+10h] [ebp-30h]
  int v5; // [esp+14h] [ebp-2Ch]
  int v6; // [esp+18h] [ebp-28h]
  int v7; // [esp+1Ch] [ebp-24h]
  int v8; // [esp+20h] [ebp-20h]
  int v9; // [esp+24h] [ebp-1Ch]
  int v10; // [esp+28h] [ebp-18h]
  int v11; // [esp+2Ch] [ebp-14h]
  int v12; // [esp+30h] [ebp-10h]
  int v13; // [esp+34h] [ebp-Ch]
  unsigned __int8 *v14; // [esp+38h] [ebp-8h]
  unsigned __int8 *v15; // [esp+38h] [ebp-8h]

  v7 = 0xFFFF;
  v11 = -1;
  v13 = 0;
  v14 = (unsigned __int8 *)sub_2CFA0(a1);
  v5 = *v14;
  v6 = v14[1];
  for ( i = 0; i < dword_60150; ++i )
  {
    v15 = (unsigned __int8 *)sub_2CFA0(a1: i);
    if ( (a2 == 0 && v15[6] != 0 || a2 != 0 && v15[6] == 0) && (*(_BYTE *)(sub_2CFA0(a1: i) + 5) & 1) == 0 )
    {
      v9 = *v15;
      v10 = v15[1];
      v2 = abs(a1: v5 - v9);
      v8 = abs(a1: v6 - v10) + v2;
      if ( v8 < v7 )
      {
        v11 = v9;
        v12 = v10;
        v7 = v8;
      }
    }
  }
  if ( v11 == -1 )
    return 0;
  if ( v11 != v5 || v12 != v6 )
  {
    dword_69CD0 = 0;
    sub_2D7E0(a1);
    if ( sub_119E0(a1: v11, a2: v12, a3: a1, a4: a2) != 0 )
      v13 = 1;
    dword_69CD0 = 1;
  }
  return v13;
}
