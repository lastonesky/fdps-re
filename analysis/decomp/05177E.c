// sub_5177E  @0x5177E-0x517C6
// Hex-Rays decompilation, verbatim.
int __usercall sub_5177E@<eax>(int a1@<eax>, int a2@<edx>, unsigned __int64 a3@<0:ebx, 4:esi>)
{
  int v4; // esi
  unsigned __int64 v5; // rax
  int v6; // esi
  int result; // eax
  int v8; // edx

  WORD2(a3) = *(_WORD *)(a1 + 8);
  v4 = HIDWORD(a3) << 16;
  WORD2(a3) = *(_WORD *)(a1 + 8);
  sub_5052E(a1: *(_QWORD *)a1, a2: *(_DWORD *)(a1 + 4), a3: *(_DWORD *)a1, a4: SHIDWORD(a3));
  LODWORD(v5) = sub_5172C(a1: a2, a3);
  HIWORD(v4) = __ROL4__(HIDWORD(a3), 16) >> 16;
  LOWORD(v4) = *(_WORD *)(a1 + 8);
  v6 = __ROL4__(v4, 16);
  result = sub_5052E(a1: v5, a2: *(_DWORD *)(a1 + 4), a3: *(_DWORD *)a1, a4: v6);
  *(_DWORD *)a1 = result;
  *(_DWORD *)(a1 + 4) = v8;
  *(_WORD *)(a1 + 8) = v6;
  return result;
}
