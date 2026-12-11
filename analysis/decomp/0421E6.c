// __open_flags  @0x421E6-0x4229C
// Hex-Rays decompilation, verbatim.
int __cdecl _open_flags(unsigned __int8 *a1)
{
  int v1; // ebx
  char v2; // al
  char v3; // cl
  int v5; // eax
  unsigned __int8 v6; // dl
  _BOOL1 v7; // zf
  unsigned __int8 v8; // ch
  int v9; // edx

  v1 = 0;
  v2 = tolower(a1: *a1);
  v3 = v2;
  if ( v2 != 114 && v2 != 119 && v2 != 97 )
  {
    _set_errno(a1: 9);
    return 0;
  }
  v5 = 3;
  if ( a1[1] == 43 )
  {
    v1 = 3;
    v6 = a1[2];
    LOBYTE(v5) = 67;
    if ( v6 == 98 )
    {
LABEL_10:
      v1 = v5;
      goto LABEL_18;
    }
    if ( v6 == 116 )
      goto LABEL_18;
    v7 = dword_61359 == 512;
LABEL_9:
    if ( !v7 )
      goto LABEL_18;
    goto LABEL_10;
  }
  v8 = a1[1];
  v9 = 64;
  if ( v8 == 98 )
  {
    v1 = 64;
    if ( a1[2] != 43 )
      goto LABEL_18;
    LOBYTE(v9) = 67;
    goto LABEL_17;
  }
  if ( v8 == 116 )
  {
    v7 = a1[2] == 43;
    goto LABEL_9;
  }
  if ( dword_61359 == 512 )
LABEL_17:
    v1 = v9;
LABEL_18:
  if ( v3 == 119 )
  {
    LOBYTE(v1) = v1 | 2;
    return v1;
  }
  else
  {
    if ( v3 == 97 )
      LOBYTE(v1) = v1 | 0x82;
    else
      LOBYTE(v1) = v1 | 1;
    return v1;
  }
}
