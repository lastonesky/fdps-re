// write  @0x43824-0x439F2
// Hex-Rays decompilation, verbatim.
int __usercall write@<eax>(int a1@<ebx>, int a2, char *a3, unsigned int a4)
{
  int v7; // esi
  unsigned int v8; // ebx
  int v9; // edi
  int v10; // eax
  int v11; // esi
  void *v12; // esp
  int v16; // eax
  int v17; // esi
  unsigned int v19; // ecx
  char v20; // dl
  int v22; // eax
  int v24; // eax
  int v25; // edi
  unsigned int v26; // [esp+0h] [ebp-18h] BYREF
  int v27; // [esp+4h] [ebp-14h]
  char *v28; // [esp+8h] [ebp-10h]
  int *v29; // [esp+Ch] [ebp-Ch]
  int v30; // [esp+10h] [ebp-8h]
  unsigned int v31; // [esp+14h] [ebp-4h]

  _RAX = _IOMode(a1: a2);
  v27 = _RAX;
  if ( (_DWORD)_RAX == 0 )
  {
    _set_errno(a1: 4);
    return -1;
  }
  if ( (_RAX & 2) == 0 )
  {
    _set_errno(a1: 6);
    return -1;
  }
  if ( (_RAX & 0x80u) != 0LL )
  {
    a1 = a2;
    LOWORD(_RAX) = 16898;
    WORD2(_RAX) = 0;
    __asm
    {
      int     21h; DOS - 2+ - MOVE FILE READ/WRITE POINTER (LSEEK)
      rcl     dx, 1
    }
    HIDWORD(_RAX) = (unsigned __int16)__ROR2__(WORD2(_RAX), 1) << 16;
    WORD2(_RAX) = 16898;
    v30 = HIDWORD(_RAX);
    if ( _RAX < 0 )
      return _set_errno_dos(a1: (unsigned __int16)v30);
  }
  if ( (v27 & 0x40) != 0 )
  {
    BYTE1(_RAX) = 64;
    __asm
    {
      int     21h; DOS - 2+ - WRITE TO FILE WITH HANDLE
      rcl     eax, 1
    }
    LODWORD(_RAX) = __ROR4__(_EAX, 1);
    v7 = _RAX;
    v30 = _RAX;
    if ( (int)_RAX >= 0 )
    {
      if ( (_DWORD)_RAX != a4 )
      {
        _set_errno(a1: 12);
        return v7;
      }
      return a4;
    }
  }
  else
  {
    v8 = sub_4E402(a1: _RAX, a2: HIDWORD(_RAX), a3: a1);
    if ( v8 < 0xB0 )
      _STKOVERFLOW(a1: v26, a2: v27, a3: (int)v28, a4: (int)v29);
    v9 = 512;
    if ( v8 < 0x230 )
      v9 = 128;
    v10 = v9 + 3;
    LOBYTE(v10) = (v9 + 3) & 0xFC;
    v11 = 0;
    v12 = alloca(v10);
    v31 = 0;
    v26 = 0;
    v29 = (int *)&v26;
    v28 = a3;
    while ( 1 )
    {
      _EAX = v31;
      if ( v31 >= a4 )
        break;
      if ( *v28 == 10 )
      {
        _EAX = (int)v29;
        *((_BYTE *)v29 + v11) = 13;
        if ( ++v11 == v9 )
        {
          BYTE1(_EAX) = 64;
          __asm
          {
            int     21h; DOS - 2+ - WRITE TO FILE WITH HANDLE
            rcl     eax, 1
          }
          v16 = __ROR4__(_EAX, 1);
          v17 = v16;
          v30 = v16;
          if ( v16 < 0 )
            return _set_errno_dos(a1: (unsigned __int16)v30);
          if ( v16 != v9 )
            goto LABEL_24;
          v11 = v9 ^ v16;
          v26 = v31;
        }
      }
      _EAX = (int)v29;
      v19 = v31 + 1;
      v20 = *v28++;
      *((_BYTE *)v29 + v11++) = v20;
      v31 = v19;
      if ( v11 == v9 )
      {
        BYTE1(_EAX) = 64;
        __asm
        {
          int     21h; DOS - 2+ - WRITE TO FILE WITH HANDLE
          rcl     eax, 1
        }
        v22 = __ROR4__(_EAX, 1);
        v17 = v22;
        v30 = v22;
        if ( v22 < 0 )
          return _set_errno_dos(a1: (unsigned __int16)v30);
        if ( v22 != v9 )
        {
LABEL_24:
          _set_errno(a1: 12);
          return v17 + v26;
        }
        v11 = v9 ^ v22;
        v26 = v31;
      }
    }
    if ( v11 == 0 )
      return a4;
    BYTE1(_EAX) = 64;
    __asm
    {
      int     21h; DOS - 2+ - WRITE TO FILE WITH HANDLE
      rcl     eax, 1
    }
    v24 = __ROR4__(_EAX, 1);
    v25 = v24;
    v30 = v24;
    if ( v24 >= 0 )
    {
      if ( v24 != v11 )
      {
        _set_errno(a1: 12);
        return v25 + v26;
      }
      return a4;
    }
  }
  return _set_errno_dos(a1: (unsigned __int16)v30);
}
