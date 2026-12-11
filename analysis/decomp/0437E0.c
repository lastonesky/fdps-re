// filelength  @0x437E0-0x43824
// Hex-Rays decompilation, verbatim.
int __usercall filelength@<eax>(int a1@<eax>, int a2)
{
  int result; // eax
  __int16 v3; // bx
  int v4; // esi

  result = lseek(_EAX: a1, a2, a3: 0, a4: 1);
  v3 = result;
  if ( result != -1 )
  {
    v4 = lseek(_EAX: result, a2, a3: 0, a4: 2);
    lseek(_EAX: v4, a2, a3: v3, a4: 0);
    return v4;
  }
  return result;
}
