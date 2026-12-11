// sbrk  @0x4E41B-0x4E4DD
// Hex-Rays decompilation, verbatim.
__int16 __usercall sbrk@<ax>(int a1@<eax>, int a2@<edx>, int a3@<ebx>, __int16 a4@<di>, __int16 a5@<si>, int a6)
{
  int v6; // ecx
  int v7; // ebx
  unsigned int v8; // eax

  if ( byte_6044E == 1 && byte_6044F == 0 || (BYTE1(a2) = byte_6044E, byte_6044E == 9) )
  {
    if ( a6 <= 0 )
    {
      *(_DWORD *)sub_545F7(a1, a2, a3, a4: a6) = 9;
      goto LABEL_13;
    }
    v6 = a6 + 4095;
    LOWORD(v6) = (a6 + 4095) & 0xF000;
    if ( byte_6044E == 1 )
    {
      v7 = v6 >> 16;
      __asm { int     31h; DPMI Services   ax=func xxxxh }
      v8 = 1 - __CFSHR__(v6, 16);
      if ( (((_WORD)a6 + 4095) & 0x8000) == 0 )
      {
        LOWORD(v8) = HIWORD(v6);
        v8 <<= 16;
        LOWORD(v8) = (a6 + 4095) & 0xF000;
        *(_WORD *)v8 = a4;
        *(_WORD *)(v8 + 2) = a5;
      }
    }
    else
    {
      __asm { int     21h; DOS - 2+ - ALLOCATE MEMORY }
      v7 = (byte_6044E == 0) - 1;
      v8 = v7 & 0x80004800;
    }
    if ( v8 == 0 )
    {
      *(_DWORD *)sub_545F7(a1: 0, a2, a3: v7, a4: v6) = 5;
LABEL_13:
      LOWORD(v8) = -1;
    }
  }
  else
  {
    if ( (unsigned __int8)byte_6044E >= 2u && (unsigned __int8)byte_6044E <= 8u )
      dword_60420 = __segmentlimit(__DS__) + 1;
    LOWORD(v8) = _brk(a1: dword_60420 + a6);
  }
  return v8;
}
