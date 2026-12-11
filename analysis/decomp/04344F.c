// read  @0x4344F-0x43568
// Hex-Rays decompilation, verbatim.
int __cdecl read(int a1, _BYTE *a2, int a3)
{
  int v7; // esi
  int v8; // eax
  int v10; // ebx
  int v11; // esi
  __int16 v12; // di
  int v13; // edx
  int v14; // ebx
  int v15; // esi
  char v16; // [esp+1h] [ebp-23h]
  int v17; // [esp+4h] [ebp-20h]
  __int16 v18; // [esp+8h] [ebp-1Ch]
  unsigned int v19; // [esp+Ch] [ebp-18h]

  _EAX = (_BYTE *)_IOMode(a1);
  v16 = BYTE1(_EAX);
  if ( _EAX == nullptr )
  {
    _set_errno(a1: 4);
    return -1;
  }
  if ( ((unsigned __int8)_EAX & 1) == 0 )
  {
    _set_errno(a1: 6);
    return -1;
  }
  if ( ((unsigned __int8)_EAX & 0x40) != 0 )
  {
    BYTE1(_EAX) = 63;
    __asm
    {
      int     21h; DOS - 2+ - READ FROM FILE WITH HANDLE
      rcl     eax, 1
    }
    v7 = __ROR4__(_EAX, 1);
    v17 = v7;
    if ( v7 >= 0 )
      return v17;
    v8 = (unsigned __int16)v7;
  }
  else
  {
    v17 = 0;
    while ( 1 )
    {
      BYTE1(_EAX) = 63;
      __asm
      {
        int     21h; DOS - 2+ - READ FROM FILE WITH HANDLE
        rcl     eax, 1
      }
      v8 = __ROR4__(_EAX, 1);
      v10 = v8;
      v18 = v8;
      if ( v8 < 0 )
        break;
      if ( v8 != 0 )
      {
        v11 = v17;
        _EAX = a2;
        v12 = 0;
        v13 = 0;
        v19 = (unsigned int)&a2[v10];
        while ( (unsigned int)_EAX < v19 )
        {
          if ( *_EAX == 26 )
          {
            lseek(_EAX: a1, a2: a1, a3: v12 - v18 + 1, a4: 1);
            return v11;
          }
          if ( *_EAX != 13 )
          {
            v14 = v13;
            ++v11;
            ++v13;
            a2[v14] = *_EAX;
          }
          ++_EAX;
          ++v12;
        }
        v17 = v11;
        v15 = a3 - v13;
        a2 += v13;
        a3 -= v13;
        if ( (v16 & 0x20) == 0 && v15 != 0 )
          continue;
      }
      return v17;
    }
    v8 = (unsigned __int16)v8;
  }
  return _set_errno_dos(a1: v8);
}
