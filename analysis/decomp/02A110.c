// sub_2A110  @0x2A110-0x2A1B7
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2A110(const char *a1, const char *a2)
{
  _DWORD *v3; // [esp+18h] [ebp-Ch]
  int v4; // [esp+1Ch] [ebp-8h] BYREF

  v3 = sub_39820((int)a1);
  if ( v3 == nullptr )
  {
    printf(a1: "file not found: '%s'\n", a1);
    exit(status: 1);
  }
  v4 = sub_39940(a1: a2, a2: (int)v3);
  if ( v4 == 0 )
  {
    sub_56510(a1: v3, a2, a3: &v4);
    exit(status: 1);
  }
  free(a1: v3);
  return v4;
}
