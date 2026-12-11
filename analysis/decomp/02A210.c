// sub_2A210  @0x2A210-0x2A277
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2A210(const char *a1)
{
  _BYTE v2[4]; // [esp+0h] [ebp-8h] BYREF

  dword_643EC = sub_39A60(a1: dword_643BC, a2: a1, a3: v2);
  if ( dword_643EC == 0 )
  {
    printf(a1: "File not found: %s\n", a1);
    exit(status: 1);
  }
  return dword_643EC;
}
