// _Scale  @0x55858-0x558B0
// Hex-Rays decompilation, verbatim.
int __cdecl Scale(int a1, double a2, int a3, int a4)
{
  int v4; // esi
  int v5; // ebx
  double v6; // rax

  v4 = a3;
  v5 = a4;
  HIDWORD(v6) = a1;
  if ( a3 != a1 )
  {
    LODWORD(v6) = Scale10V(a1: a2, a2: a3 - a1);
    a2 = v6;
  }
  _Rnd2Int(a1: &a2, a2: v5);
  return _CmpBigInt(a1: v4, a2: v5);
}
