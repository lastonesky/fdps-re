// tell  @0x4CD26-0x4CD38
// Hex-Rays decompilation, verbatim.
int __usercall tell@<eax>(int a1@<eax>, int a2)
{
  return lseek(_EAX: a1, a2, a3: 0, a4: 1);
}
