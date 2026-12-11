// sub_5170C  @0x5170C-0x5172C
// Hex-Rays decompilation, verbatim.
__int64 __fastcall sub_5170C(int a1, int a2, int a3)
{
  __int16 v3; // si
  __int64 result; // rax

  v3 = *(_WORD *)(a1 + 8);
  result = sub_5172C(a1: *(_DWORD *)a1, a2: *(_DWORD *)(a1 + 4), a3, a4: a2);
  *(_QWORD *)a1 = result;
  *(_WORD *)(a1 + 8) = v3;
  return result;
}
