// __ccmdline  @0x55EDE-0x55F4B
// Hex-Rays decompilation, verbatim.
char __cdecl _ccmdline(int a1, _DWORD *a2, _BYTE *a3, int a4)
{
  _BYTE *v4; // eax
  _DWORD *v5; // ebx
  _BYTE *v6; // eax
  char result; // al
  __int64 v8; // [esp-8h] [ebp-Ch]
  _BYTE *v9; // [esp+0h] [ebp-4h]

  if ( a4 != 0 )
    v4 = a3;
  else
    v4 = a3 + 1;
  v9 = v4;
  if ( *a2 != 0 )
  {
    v5 = a2 + 1;
    if ( a2[1] != 0 )
    {
      while ( 1 )
      {
        HIDWORD(v8) = *v5;
        LODWORD(v8) = v9;
        v6 = (_BYTE *)stpcpy(a1: v8);
        ++v5;
        v9 = v6;
        if ( *v5 == 0 )
          break;
        *v6 = 32;
        v9 = v6 + 1;
      }
    }
  }
  result = (char)v9;
  if ( a4 != 0 )
  {
    *v9 = 0;
  }
  else
  {
    *v9 = 13;
    result = (_BYTE)v9 - (_BYTE)a3 - 1;
    *a3 = result;
  }
  return result;
}
