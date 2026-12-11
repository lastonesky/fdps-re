// sub_5032F  @0x5032F-0x50359
// Hex-Rays decompilation, verbatim.
__int64 __fastcall sub_5032F(int a1, _DWORD *a2)
{
  int v2; // ebx
  __int16 v3; // si
  __int64 result; // rax

  v2 = *a2;
  v3 = *(_WORD *)(a1 + 8);
  result = sub_50359(a1: *(_DWORD *)a1, a2: *(_DWORD *)(a1 + 4), a3: *a2, a4: a2[1]);
  *(_QWORD *)v2 = result;
  *(_WORD *)(v2 + 8) = v3;
  return result;
}
