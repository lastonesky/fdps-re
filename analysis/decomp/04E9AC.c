// sub_4E9AC  @0x4E9AC-0x4EAE0
// Hex-Rays decompilation, verbatim.
char __cdecl sub_4E9AC(
        int a1,
        __int16 a2,
        int a3,
        int a4,
        int a5,
        int a6,
        int a7,
        int a8,
        int a9,
        int a10,
        int a11,
        int a12,
        int a13,
        int a14,
        __int16 a15)
{
  int v15; // esi
  char result; // al
  _BOOL1 i; // zf
  unsigned __int8 v18; // ah
  __int16 v19; // bx
  int v20; // ebx
  __int64 v21; // rax

  v15 = a14;
  result = *MK_FP(a15, a14);
  for ( i = *MK_FP(a15, a14) == 0x9B; *MK_FP(a15, v15) <= 0x9Bu; i = *MK_FP(a15, v15) == 0x9B )
  {
    if ( !i )
    {
      switch ( result )
      {
        case '&':
        case '.':
        case '6':
        case '>':
        case 'd':
        case 'e':
          ++v15;
          goto LABEL_5;
        default:
          break;
      }
      if ( result != 102 && result != 103 )
        break;
    }
    ++v15;
LABEL_5:
    result = *MK_FP(a15, v15);
  }
  if ( (result & 0xF8) == 0xD8 )
  {
    v18 = *MK_FP(a15, v15 + 1);
    if ( v18 < 0xC0u )
    {
      LOBYTE(v19) = *MK_FP(a15, v15 + 1);
      HIBYTE(v19) = v18 >> 3;
      v20 = v19 & 0x1807;
      LOWORD(v20) = (unsigned __int8)(BYTE1(v20) | v20);
      v21 = ((__int64 (*)(void))funcs_4E9F6[v20])();
      ((void (__fastcall __noreturn *)(_DWORD, _DWORD, int))_GETDS)(
        a1: v21,
        a2: HIDWORD(v21),
        a3: (unsigned __int8)v21 | BYTE1(v21) & 0x38);
    }
    ((void (__noreturn *)(void))_GETDS)();
  }
  return result;
}
