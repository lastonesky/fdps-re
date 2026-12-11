// far_other_strlen  @0x4C613-0x4C644
// Hex-Rays decompilation, verbatim.
void __cdecl far_other_strlen(int a1, __int16 a2, int a3)
{
  int i; // eax
  __int16 v5; // di

  for ( i = 0; ; ++i )
  {
    v5 = *MK_FP(a2, a1);
    a1 += 2;
    if ( v5 == 0 || i == a3 )
      break;
  }
  JUMPOUT(0x4C445);
}
