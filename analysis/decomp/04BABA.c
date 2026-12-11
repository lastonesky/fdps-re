// __set_errno_dos  @0x4BABA-0x4BB2A
// Hex-Rays decompilation, verbatim.
int __cdecl _set_errno_dos(unsigned int a1)
{
  unsigned __int8 v1; // bl
  int v2; // eax

  v1 = a1;
  _set_doserrno((unsigned __int8)a1);
  if ( a1 >= 0x100 )
  {
    v2 = BYTE1(a1);
  }
  else
  {
    if ( (unsigned __int8)word_60457 >= 3u )
    {
      if ( (_BYTE)a1 == 80 )
      {
        v1 = 14;
      }
      else if ( (unsigned __int8)a1 < 0x22u )
      {
        if ( (unsigned __int8)a1 >= 0x20u )
          v1 = 5;
      }
      else
      {
        v1 = 19;
      }
    }
    if ( v1 > 0x13u )
      v1 = 19;
    v2 = *(int *)((char *)&dword_61138 + v1 + 1) >> 24;
  }
  _set_errno(a1: v2);
  return -1;
}
