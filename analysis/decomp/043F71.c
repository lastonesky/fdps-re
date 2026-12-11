// __CreateNewNHeap  @0x43F71-0x44040
// Hex-Rays decompilation, verbatim.
int __usercall _CreateNewNHeap@<eax>(__int16 a1@<dx>, __int16 a2@<di>, unsigned int a3)
{
  int result; // eax
  unsigned int *v4; // eax
  int *v5; // ebx
  unsigned int v6; // eax
  int *v7; // edx
  int v8; // eax
  int v9; // ebp

  if ( dword_613C0 != 0 && dword_60420 != -2 )
  {
    result = _AdjustAmount(a1: &a3);
    if ( result == 0 )
      return result;
    if ( byte_6044E == 1 )
    {
      v4 = RationalAlloc(a1, a2, a3, a4: a3);
      v5 = (int *)v4;
      if ( v4 != nullptr )
        a3 = *v4;
    }
    else
    {
      __asm { int     21h; DOS - 2+ - ALLOCATE MEMORY }
      v5 = byte_6044E == 0 ? nullptr : (int *)0x80004800;
      a3 -= 4;
    }
    if ( v5 != nullptr )
    {
      v6 = a3 - 4;
      if ( a3 >= 4 )
      {
        a3 -= 4;
        if ( v6 >= 0x38 )
        {
          *v5 = v6;
          v7 = _LinkUpNewMHeap(a1: v5);
          v8 = *v7;
          a3 = v8;
          LOBYTE(v8) = v8 | 1;
          *v7 = v8;
          v9 = v5[6];
          v5[5] = -1;
          v5[6] = v9 + 1;
          nfree(a1: (unsigned int)(v7 + 1));
          return 1;
        }
      }
    }
  }
  return 0;
}
