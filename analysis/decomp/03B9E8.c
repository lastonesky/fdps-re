// sub_3B9E8  @0x3B9E8-0x3BA52
// Hex-Rays decompilation, verbatim.
int __cdecl sub_3B9E8(int a1)
{
  _BYTE v2[4]; // [esp+0h] [ebp-10h] BYREF
  _BYTE v3[4]; // [esp+4h] [ebp-Ch] BYREF
  _BYTE v4[8]; // [esp+8h] [ebp-8h] BYREF

  sub_3B9AF(a1, a2: v2, a3: v4, a4: v3);
  return 75 * v4[0] + 4500 * v2[0] + v3[0] - 150;
}
