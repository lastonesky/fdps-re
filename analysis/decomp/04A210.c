// sub_4A210  @0x4A210-0x4A243
// Hex-Rays decompilation, verbatim.
int __usercall sub_4A210@<eax>(int result@<eax>, _DWORD *a2)
{
  int v2; // eax

  if ( a2 != nullptr && a2[1] != 1 )
  {
    sub_406A5(a1: result, (int)a2);
    sub_48BF0(a1: a2);
    v2 = a2[4];
    a2[1] = 4;
    result = v2 + 8;
    a2[5] = result;
  }
  return result;
}
