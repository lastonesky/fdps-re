// _makepath  @0x5612F-0x5621C
// Hex-Rays decompilation, verbatim.
char __cdecl makepath(char *a1, char *a2, char *a3, char *a4, char *a5)
{
  char *v5; // ebx
  char result; // al
  char *v7; // ebp
  char *v8; // edi
  char *v9; // esi
  char v10; // dh
  char v11; // [esp-8h] [ebp-1Ch]
  _BYTE v12[20]; // [esp+0h] [ebp-14h] BYREF

  v5 = a1;
  result = (char)a2;
  v7 = a3;
  v8 = a4;
  v9 = a5;
  v12[0] = 0;
  if ( a2 != nullptr && *a2 != 0 )
  {
    *a1 = *a2;
    a1[1] = 58;
    v5 = a1 + 2;
  }
  *v5 = 0;
  if ( a3 != nullptr && *a3 != 0 )
  {
    do
    {
      v11 = *v7++;
      result = pickup(a1: v11, a2: (int)v12);
      *v5++ = result;
    }
    while ( *v7 != 0 );
    if ( v12[0] == 0 )
      v12[0] = 92;
    if ( v12[0] == *(v5 - 1) )
      --v5;
    else
      *v5 = v12[0];
  }
  if ( v12[0] == 0 )
    v12[0] = 92;
  if ( a4 != nullptr )
  {
    result = pickup(a1: *a4, a2: (int)v12);
    if ( result != v12[0] && v12[0] == *v5 )
      ++v5;
    while ( 1 )
    {
      v10 = *v8;
      if ( *v8 == 0 )
        break;
      ++v8;
      result = pickup(a1: v10, a2: (int)v12);
      *v5++ = result;
    }
  }
  else if ( v12[0] == *v5 )
  {
    ++v5;
  }
  if ( a5 != nullptr && *a5 != 0 )
  {
    if ( *a5 == 46 )
      goto LABEL_27;
    for ( *v5 = 46; ; *v5 = result )
    {
      ++v5;
LABEL_27:
      result = *v9;
      if ( *v9 == 0 )
        break;
      ++v9;
    }
  }
  *v5 = 0;
  return result;
}
