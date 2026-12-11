// sub_50F4D  @0x50F4D-0x50F90
// Hex-Rays decompilation, verbatim.
int __usercall sub_50F4D@<eax>(int a1@<eax>, int a2@<edx>, int a3@<esi>)
{
  int v3; // eax
  int v4; // esi
  int result; // eax
  int v6; // edx

  sub_50F90();
  v3 = a1;
  sub_50504(a1: v3, (_DWORD *)a2);
  LOWORD(a3) = *(_WORD *)(a2 + 8);
  v4 = a3 << 16;
  LOWORD(v4) = 0x3FFF;
  result = sub_5052E(a1: 0xB8AA3B295C17F0BDLL, a2: *(_DWORD *)(a2 + 4), a3: *(_DWORD *)a2, a4: v4);
  *(_DWORD *)a2 = result;
  *(_DWORD *)(a2 + 4) = v6;
  *(_WORD *)(a2 + 8) = 0x3FFF;
  return result;
}
