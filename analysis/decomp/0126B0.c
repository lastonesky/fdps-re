// sub_126B0  @0x126B0-0x127C0
// Hex-Rays decompilation, verbatim.
int __cdecl sub_126B0(int a1, int a2)
{
  unsigned __int8 *v3; // [esp+0h] [ebp-28h]
  int v4; // [esp+4h] [ebp-24h]
  int v6; // [esp+Ch] [ebp-1Ch]
  int v7; // [esp+10h] [ebp-18h]
  int v8; // [esp+14h] [ebp-14h]
  int v9; // [esp+18h] [ebp-10h]
  int v10; // [esp+1Ch] [ebp-Ch]
  unsigned __int8 v11; // [esp+24h] [ebp-4h] BYREF
  unsigned __int8 v12; // [esp+25h] [ebp-3h]

  v10 = 0;
  v3 = (unsigned __int8 *)sub_2CFA0(a1);
  v6 = *v3;
  v7 = v3[1];
  v4 = sub_18B60(a1: v3[32]);
  sub_10DE0(a1: v4, a2: v6, a3: v7, a4: 100);
  if ( sub_11460(a1: v6, a2: v7, a3: &v11, a4: 0, a5: 0, a6: 2) == -1 )
  {
    sub_10B20();
    return 0;
  }
  else
  {
    sub_10B20();
    v8 = v11;
    v9 = v12;
    if ( v11 != v6 || v12 != v7 )
    {
      dword_69CD0 = 0;
      sub_2D7E0(a1);
      if ( sub_119E0(a1: v8, a2: v9, a3: a1, a4: a2) != 0 )
        v10 = 1;
      dword_69CD0 = 1;
    }
    return v10;
  }
}
