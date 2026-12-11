// IF@SIN  @0x429B4-0x429BE
// Hex-Rays decompilation, verbatim.
long double __usercall IF_SIN@<st0>(long double result@<st0>)
{
  char v1; // cf

  do
  {
    result = sin(result);
    sub_429BE();
  }
  while ( !v1 );
  return result;
}
