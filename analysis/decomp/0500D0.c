// sub_500D0  @0x500D0-0x500FA
// Hex-Rays decompilation, verbatim.
__int64 __fastcall sub_500D0(int a1, _DWORD *a2)
{
  int v2; // ebx
  __int16 v3; // si
  __int64 result; // rax

  v2 = *a2;
  v3 = *(_WORD *)(a1 + 8);
  result = sub_5012A(a1: *(_DWORD *)a1, a2: *(_DWORD *)(a1 + 4), a3: *a2, a4: a2[1]);
  *(_QWORD *)v2 = result;
  *(_WORD *)(v2 + 8) = v3;
  return result;
}
