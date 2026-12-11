// sub_3C931  @0x3C931-0x3CA68
// Hex-Rays decompilation, verbatim.
int __cdecl sub_3C931(int a1, char a2)
{
  int v2; // edi
  int v3; // ebp
  int v5; // eax
  unsigned int i; // esi
  char v7[64]; // [esp+0h] [ebp-D8h] BYREF
  int v8; // [esp+40h] [ebp-98h]
  unsigned int v9; // [esp+44h] [ebp-94h]
  _DWORD v10[6]; // [esp+ACh] [ebp-2Ch] BYREF
  int v11; // [esp+C4h] [ebp-14h] BYREF
  _DWORD v12[4]; // [esp+C8h] [ebp-10h] BYREF

  v12[0] = 8224;
  v2 = 0;
  if ( (a2 & 1) != 0 )
  {
    v3 = a1;
  }
  else
  {
    v3 = open(a1, a2: 512, a3: v7[0]);
    if ( v3 == -1 )
      return 0;
  }
  sub_3C6F4(a1: v3, a2: 60, a3: a2, a4: (int)&v11, a5: 4);
  sub_3C6F4(a1: v3, a2: v11, a3: a2, a4: (int)v12, a5: 2);
  if ( strcmp(a1: v12, a2: aLx) != 0 )
  {
    close(a1: v3);
    return 0;
  }
  sub_3C6F4(a1: v3, a2: v11, a3: a2, a4: (int)v7, a5: 172);
  v5 = v8 + v11;
  for ( i = 0; i < v9; ++i )
  {
    v5 = sub_3C6F4(a1: v3, a2: v5, a3: a2, a4: (int)v10, a5: 24);
    v2 += v10[0];
  }
  if ( (a2 & 1) == 0 )
    close(a1: v3);
  return v2 + 15 * v9;
}
