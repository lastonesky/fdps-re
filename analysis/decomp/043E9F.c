// RationalAlloc  @0x43E9F-0x43F71
// Hex-Rays decompilation, verbatim.
_DWORD *__usercall RationalAlloc@<eax>(__int16 a1@<dx>, __int16 a2@<di>, __int16 a3@<si>, unsigned int a4)
{
  _DWORD *result; // eax
  int v8; // esi
  int v10; // edi
  unsigned int v12; // eax

  _FreeDPMIBlocks();
  __asm { int     31h; DPMI Services   ax=func xxxxh }
  _EAX = 1 - __CFSHR__(a4, 16);
  if ( (a4 & 0x8000) == 0 )
  {
    LOWORD(_EAX) = HIWORD(a4);
    _EAX <<= 16;
    LOWORD(_EAX) = a4;
    *(_WORD *)_EAX = a2;
    *(_WORD *)(_EAX + 2) = a3;
  }
  if ( _EAX != 0 )
  {
    *(_DWORD *)(_EAX + 8) = a4 - 8;
    *(_DWORD *)(_EAX + 4) = 0;
    return (_DWORD *)(_EAX + 8);
  }
  else
  {
    if ( (word_6A306 & 0xFFF0) != 0 )
      unk_6A304 = 0xFFFFF;
    if ( a4 > (unsigned int)sub_10000 )
      return nullptr;
    BYTE1(_EAX) = 72;
    __asm
    {
      int     21h; DOS - 2+ - ALLOCATE MEMORY
      rcl     eax, 1
    }
    _EAX = __ROR4__(_EAX, 1);
    v8 = _EAX;
    if ( _EAX < 0 )
      return nullptr;
    BYTE1(_EAX) = 72;
    __asm
    {
      int     21h; DOS - 2+ - ALLOCATE MEMORY
      rcl     eax, 1
    }
    v10 = __ROR4__(_EAX, 1);
    _EAX = v8;
    BYTE1(_EAX) = 73;
    __asm
    {
      int     21h; DOS - 2+ - FREE MEMORY
      rcl     eax, 1
    }
    if ( v10 < 0 )
    {
      return nullptr;
    }
    else
    {
      __asm { int     31h; DPMI Services   ax=func xxxxh }
      v12 = a4 << 16;
      LOWORD(v12) = a1;
      result = (_DWORD *)(v12 + 8);
      *(result - 1) = v10;
      *result = a4 - 8;
    }
  }
  return result;
}
