// vfscanf  @0x42F77-0x42FB3
// Hex-Rays decompilation, verbatim.
int __cdecl vfscanf(int a1, int a2, int a3)
{
  _DWORD v4[7]; // [esp+0h] [ebp-1Ch] BYREF

  v4[2] = a1;
  v4[0] = cget_file;
  v4[1] = uncget_file;
  return _scnf(a1: v4, a2, a3);
}
