// __Init_Argv  @0x4DDB0-0x4DE74
// Hex-Rays decompilation, verbatim.
int _Init_Argv()
{
  int v0; // ebp
  unsigned int v1; // ebx
  void *v2; // eax
  int v3; // ebx
  int v5; // [esp+0h] [ebp-18h] BYREF
  int v6; // [esp+4h] [ebp-14h]

  v0 = SplitParms(a1: dword_60424, a2: 0, a3: &v5) + 1;
  v1 = v5 - dword_60424 + 1;
  v6 = 4 * v0;
  v2 = (void *)malloc(a1: v1 + 4 * v0 + 4);
  if ( v2 != nullptr )
  {
    dword_603B8 = (int)v2 + v1;
    qmemcpy(v2, (const void *)dword_60424, v1);
    v3 = dword_603B8;
    *(_DWORD *)dword_603B8 = dword_60428;
    SplitParms(a1: v2, a2: v3 + 4, a3: &v5);
    dword_603B4 = v0;
    *(_DWORD *)(v6 + dword_603B8) = 0;
  }
  else
  {
    dword_603B8 = 0;
    dword_603B4 = 0;
  }
  argc = v0;
  argv = (char **)dword_603B8;
  return dword_603B8;
}
