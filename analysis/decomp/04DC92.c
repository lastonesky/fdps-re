// segread  @0x4DC92-0x4DCBC
// Hex-Rays decompilation, verbatim.
int __cdecl segread(_WORD *a1)
{
  a1[1] = __CS__;
  a1[3] = __DS__;
  *a1 = __ES__;
  a1[2] = __SS__;
  a1[4] = __FS__;
  a1[5] = __GS__;
  return __GS__;
}
