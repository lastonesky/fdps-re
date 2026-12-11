// sub_293D0  @0x293D0-0x2940D
// Hex-Rays decompilation, verbatim.
int *__cdecl sub_293D0(int a1, const char *a2, int *a3)
{
  int *result; // eax

  *a3 = sub_39940(a1: a2, a2: a1);
  result = a3;
  if ( *a3 == 0 )
  {
    sub_56510();
    exit(status: 1);
  }
  return result;
}
