// sub_500FA  @0x500FA-0x5012A
// Hex-Rays decompilation, verbatim.
__int64 __fastcall sub_500FA(int a1, int a2, int a3, int a4, int a5, int a6, __int16 a7)
{
  __int16 v7; // si
  __int64 result; // rax

  v7 = *(_WORD *)(a1 + 8);
  result = sub_5012A(a1: *(_DWORD *)a1, a2: *(_DWORD *)(a1 + 4), a3: a5, a4: a6);
  *(_QWORD *)a5 = result;
  *(_WORD *)(a5 + 8) = v7;
  return result;
}
