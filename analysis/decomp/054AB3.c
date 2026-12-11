// __cnvs2d  @0x54AB3-0x54ADF
// Hex-Rays decompilation, verbatim.
_QWORD *__cdecl _cnvs2d(int a1, _QWORD *a2)
{
  __int64 v2; // rax
  __int64 v4; // [esp+0h] [ebp-8h]

  v2 = strtod(a1, a2: 0);
  v4 = v2;
  *a2 = __PAIR64__(HIDWORD(v2), v4);
  return a2;
}
