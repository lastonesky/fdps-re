// sub_39A60  @0x39A60-0x39B0D
// Hex-Rays decompilation, verbatim.
int __cdecl sub_39A60(int a1, int a2, _DWORD *a3)
{
  int v3; // eax
  _BYTE v5[13]; // [esp+0h] [ebp-4Ch] BYREF
  int v6; // [esp+Dh] [ebp-3Fh]
  int v7; // [esp+16h] [ebp-36h]
  _BYTE v8[16]; // [esp+1Ch] [ebp-30h] BYREF
  _BYTE v9[5]; // [esp+2Ch] [ebp-20h] BYREF
  unsigned __int16 v10; // [esp+31h] [ebp-1Bh]
  unsigned int v11; // [esp+33h] [ebp-19h]
  unsigned int i; // [esp+40h] [ebp-Ch]
  int v13; // [esp+44h] [ebp-8h]

  v13 = 0;
  memmove(a1: v9, a2: a1, a3: 11);
  for ( i = 0; i < v11; ++i )
  {
    memmove(a1: v5, a2: a1 + 26 * i + v10, a3: 26);
    memmove(a1: v8, a2: v5, a3: 13);
    v3 = strupr(a1: a2);
    if ( strcmp(a1: v8, a2: v3) == 0 )
    {
      *a3 = v6;
      return v7 + a1;
    }
  }
  return v13;
}
