// sub_28280  @0x28280-0x282E3
// Hex-Rays decompilation, verbatim.
int __cdecl sub_28280(int a1, int a2)
{
  int result; // eax
  _DWORD v3[2]; // [esp+0h] [ebp-14h]
  int v4; // [esp+8h] [ebp-Ch]
  int v5; // [esp+Ch] [ebp-8h]
  int v6; // [esp+10h] [ebp-4h]

  v3[0] = 134480385;
  v3[1] = dword_27630[1];
  v4 = sub_2CFA0(a1);
  v5 = (a2 - (__CFSHL__(a2 >> 31, 3) + 8 * (a2 >> 31))) >> 3;
  v6 = a2 % 8;
  result = v5 + v4;
  *(_BYTE *)(v5 + v4 + 26) |= *((_BYTE *)v3 + a2 % 8);
  return result;
}
