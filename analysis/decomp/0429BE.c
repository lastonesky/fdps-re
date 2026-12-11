// sub_429BE  @0x429BE-0x429EA
// Hex-Rays decompilation, verbatim.
double __usercall sub_429BE@<st0>(double result@<st0>)
{
  char v1; // c2
  long double v2; // st6
  char v4; // c2

  if ( v1 != 0 )
  {
    v2 = result;
    do
      v2 = __FPREM__(v2, -8.87960937049345e43);
    while ( v4 != 0 );
    return v2;
  }
  return result;
}
