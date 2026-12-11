// __InitRtns  @0x4DD16-0x4DD61
// Hex-Rays decompilation, verbatim.
unsigned __int8 __fastcall _InitRtns(unsigned __int8 a1)
{
  char *v2; // esi
  char *v3; // ebx
  unsigned __int8 result; // al
  void (*v5)(void); // eax

  while ( 1 )
  {
    v2 = (char *)&unk_638F0;
    v3 = byte_63920;
    result = a1;
    while ( v2 < byte_63920 )
    {
      if ( *v2 != 2 && (unsigned __int8)v2[1] <= result )
      {
        v3 = v2;
        result = v2[1];
      }
      v2 += 6;
    }
    if ( v3 == byte_63920 )
      break;
    v5 = *(void (**)(void))(v3 + 2);
    if ( v5 != nullptr )
      v5();
    *v3 = 2;
  }
  return result;
}
