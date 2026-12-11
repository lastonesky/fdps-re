// __Bin2String  @0x56359-0x563C3
// Hex-Rays decompilation, verbatim.
// Watcom v9-*1.5  32bit DOS runtime
unsigned int __fastcall _Bin2String(int *a1, int a2, int a3)
{
  int v3; // ecx
  unsigned int v4; // eax
  _BYTE *v5; // ebp
  unsigned int v7; // et0
  int v8; // eax
  unsigned __int64 v9; // rt2
  int v10; // ebx
  int v11; // ebx
  int v12; // ebx
  unsigned int v14; // [esp-4h] [ebp-14h]

  v3 = *a1;
  v4 = a1[1];
  v5 = (_BYTE *)(a3 + a2);
  *(_BYTE *)(a3 + a2) = 0;
  v14 = v4;
  do
  {
    _RAX = v14;
    if ( v14 != 0 )
    {
      LODWORD(_RAX) = v14 / 0x2710;
      HIDWORD(_RAX) = v14 % 0x2710;
    }
    else if ( v3 == 0 )
    {
      goto LABEL_7;
    }
    v7 = _RAX;
    LODWORD(_RAX) = v3;
    v9 = _RAX % 0x2710;
    v8 = _RAX / 0x2710;
    HIDWORD(_RAX) = v9;
    v3 = v8;
    v14 = v7;
    WORD1(_RAX) = WORD1(v9);
    BYTE4(_RAX) = (unsigned __int16)v9 % 0x64u;
    LOWORD(_RAX) = (unsigned __int8)((unsigned __int16)v9 / 0x64u);
    __asm { aam }
    LOWORD(v9) = _RAX;
    LODWORD(_RAX) = HIDWORD(_RAX);
    WORD2(_RAX) = v9;
    BYTE1(_RAX) = 0;
    __asm { aam }
LABEL_7:
    LOWORD(_RAX) = _RAX + 12336;
    WORD2(_RAX) += 12336;
    v5 -= 4;
    v5[3] = _RAX;
    v10 = a3 - 1;
    if ( v10 == 0 )
      break;
    v5[2] = BYTE1(_RAX);
    v11 = v10 - 1;
    if ( v11 == 0 )
      break;
    v5[1] = BYTE4(_RAX);
    v12 = v11 - 1;
    if ( v12 == 0 )
      break;
    *v5 = BYTE5(_RAX);
    a3 = v12 - 1;
  }
  while ( a3 != 0 );
  return v14;
}
