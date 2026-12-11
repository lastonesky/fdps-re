// sub_44244  @0x44244-0x4430F
// Hex-Rays decompilation, verbatim.
__int16 __fastcall sub_44244(int a1, __int16 a2)
{
  _DWORD *v2; // ebx
  int v3; // eax
  int v4; // edx
  int v5; // ecx
  __int16 result; // ax
  int v7; // edx
  int v8; // ecx
  _BYTE v9[2]; // [esp+0h] [ebp-8h] BYREF
  _WORD v10[3]; // [esp+2h] [ebp-6h]

  byte_60394 = 3;
  byte_60418 = 1;
  __asm { smsw    word_60416 }
  word_60416 &= 6u;
  __sidt(v9);
  v2 = (_DWORD *)(*(_DWORD *)v10 + 56);
  if ( byte_60450 != 0 )
  {
    v3 = sub_4430F(a1, a2, a3: v2);
    __ES__ = word_603B2;
    *MK_FP(word_603B2, v2) = v4;
    v2[1] = v5;
    return sub_44379(a1: v3);
  }
  else if ( byte_6044E != 0 )
  {
    if ( byte_6044E == 9 )
    {
      sub_4430F(a1, a2, a3: v2);
      *v2 = v7;
      v2[1] = v8;
      return (*(int (__fastcall **)(int))(dword_603AC + 48))(a1: 3586);
    }
    else if ( byte_6044E == 1 )
    {
      return _hook387(a1: 0, a2: word_603B0, a3: v2);
    }
    else
    {
      result = _hook387(a1: 0, a2: 0, a3: v2);
      if ( (_BYTE)result != 1 )
        return sub_4432C();
    }
  }
  else
  {
    *(_DWORD *)&v10[1] = (unsigned __int16)__DS__;
    __asm { int     21h; DOS - SET INTERRUPT VECTOR }
    __asm { int     21h; DOS - Novell Advanced NetWare 2.0+ - FILE SERVER FILE COPY }
    return -3324;
  }
  return result;
}
