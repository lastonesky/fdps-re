// __doserror_  @0x564F6-0x56509
// Hex-Rays decompilation, verbatim.
int __usercall _doserror@<eax>(char a1@<cf>, unsigned __int16 a2@<ax>)
{
  int v3; // [esp-4h] [ebp-4h]

  if ( !a1 )
    return 0;
  _set_errno_dos(a1: a2);
  return v3;
}
