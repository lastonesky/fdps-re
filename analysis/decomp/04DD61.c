// __FiniRtns  @0x4DD61-0x4DDB0
// Hex-Rays decompilation, verbatim.
unsigned __int8 __fastcall _FiniRtns(unsigned __int8 a1, unsigned __int8 a2)
{
  char *v4; // esi
  char *v5; // ebx
  unsigned __int8 result; // al
  void (*v7)(void); // eax

  while ( 1 )
  {
    v4 = byte_63920;
    v5 = byte_6392C;
    result = a1;
    while ( v4 < byte_6392C )
    {
      if ( *v4 != 2 && result <= (unsigned __int8)v4[1] )
      {
        v5 = v4;
        result = v4[1];
      }
      v4 += 6;
    }
    if ( v5 == byte_6392C )
      break;
    if ( result <= a2 )
    {
      v7 = *(void (**)(void))(v5 + 2);
      if ( v7 != nullptr )
        v7();
    }
    *v5 = 2;
  }
  return result;
}
