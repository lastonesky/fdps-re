// sub_44D54  @0x44D54-0x44D78
// Hex-Rays decompilation, verbatim.
int sub_44D54()
{
  int v0; // eax
  int v1; // esi
  _BOOL1 v2; // sf
  _BOOL1 v3; // of

  v0 = sub_3D7B4();
  v1 = 56;
  do
  {
    sub_3E4C1(a1: v0, a2: v1);
    v3 = __OFSUB__(v1, 4);
    v2 = v1 - 4 < 0;
    v1 -= 4;
  }
  while ( v2 == v3 );
  return sub_3D7B9(a1: v0);
}
