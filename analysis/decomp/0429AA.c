// IF@COS  @0x429AA-0x429B4
// Hex-Rays decompilation, verbatim.
long double __usercall IF_COS@<st0>(long double result@<st0>)
{
  char v1; // cf

  do
  {
    result = cos(result);
    sub_429BE();
  }
  while ( !v1 );
  return result;
}
