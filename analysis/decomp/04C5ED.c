// far_strlen  @0x4C5ED-0x4C613
// Hex-Rays decompilation, verbatim.
int __cdecl far_strlen(int a1, __int16 a2, int a3)
{
  int result; // eax
  char v5; // cl

  for ( result = 0; ; ++result )
  {
    v5 = *MK_FP(a2, a1++);
    if ( v5 == 0 || result == a3 )
      break;
  }
  return result;
}
