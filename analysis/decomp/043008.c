// start  @0x43008-0x432DD
// Hex-Rays decompilation, verbatim.
// write access to const memory has been detected, the output may be wrong!
void __noreturn start()
{
  int v0; // edi
  _BYTE *v1; // edx
  _BOOL1 v2; // zf
  int v3; // ecx
  const void *v4; // esi
  _BYTE *v5; // edi
  __int16 v6; // dx
  unsigned int v7; // ecx
  _BYTE *v8; // edi
  int v9; // esi
  __int16 v10; // bp
  _BYTE *v11; // esi
  unsigned int v12; // ecx
  void *v13; // eax
  int inited; // eax
  int v15; // [esp-4h] [ebp-4h]
  _UNKNOWN *retaddr; // [esp+0h] [ebp+0h] BYREF

  _enable();
  dword_60434 = (int)&retaddr;
  dword_60420 = (int)&retaddr;
  LOWORD(dword_6042C) = 36;
  __asm { int     21h; DOS - GET DOS VERSION }
  word_60457 = 12288;
  v0 = 129;
  __asm { int     21h; DOS - DOS v??? - OEM FUNCTION }
  byte_6044E = 0;
  byte_6044F = 0;
  word_432DD = __DS__;
  dword_60451 = 0;
  word_60455 = 44;
  v1 = &unk_6A3CB;
  v2 = true;
  v3 = MEMORY[0x2C0];
  do
  {
    if ( v3 == 0 )
      break;
    v2 = *MK_FP(dword_6042C, v0++) == 32;
    --v3;
  }
  while ( v2 );
  v4 = (const void *)(v0 - 1);
  LOBYTE(v1) = (unsigned __int8)&unk_6A3CB & 0xF0;
  v5 = v1;
  v6 = __DS__;
  if ( !v2 )
  {
    v7 = v3 + 1;
    qmemcpy(v5, v4, v7);
    v5 += v7;
  }
  *v5 = 0;
  v8 = v5 + 1;
  *v8 = 0;
  v9 = 0;
  v15 = (int)v8;
  __DS__ = word_60455;
  v10 = 0;
  while ( 1 )
  {
    if ( (*MK_FP(word_60455, v9) | 0x20202020) == 0x37386F6E && *MK_FP(word_60455, v9 + 4) == 61 )
      ++v10;
    do
      v2 = *MK_FP(word_60455, v9++) == 0;
    while ( !v2 );
    if ( *MK_FP(word_60455, v9) == 0 )
    {
      v11 = (_BYTE *)(v9 + 3);
      do
      {
        v2 = *v11 == 0;
        *MK_FP(v6, v8++) = *v11++;
      }
      while ( !v2 );
      word_6044C = v10;
      dword_60430 = (int)v8;
      dword_6041C = (int)&retaddr;
      v12 = &unk_6A3BC - (_UNKNOWN *)&byte_63930;
      if ( byte_6044E == 1 && v12 > 0x1000 )
        v12 = 4096;
      memset(&byte_63930, 0, v12);
      v13 = &unk_6A3CB;
      LOBYTE(v13) = (unsigned __int8)&unk_6A3CB & 0xF0;
      dword_60424 = (int)v13;
      dword_60428 = v15;
      inited = _InitRtns(a1: 255);
      _CMain(a1: inited);
    }
  }
}
