// __sys_init_387_emulator  @0x44214-0x44244
// Hex-Rays decompilation, verbatim.
int __usercall _sys_init_387_emulator@<eax>(int result@<eax>, int a2@<ebp>)
{
  __asm { fninit }
  if ( BYTE1(result) != 3 )
    ++a2;
  if ( a2 != 0 )
    result = sub_44244();
  __asm { finit }
  return result;
}
