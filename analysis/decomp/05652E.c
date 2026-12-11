// sub_5652E  @0x5652E-0x56560
// Hex-Rays decompilation, verbatim.
char sub_5652E()
{
  char result; // al

  result = -1;
  if ( dword_70019 != dword_7001D )
  {
    result = byte_7000F[dword_70019++];
    if ( dword_70019 == 10 )
      dword_70019 = 0;
  }
  return result;
}
