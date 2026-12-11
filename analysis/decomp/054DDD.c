// DoEFormat  @0x54DDD-0x54E80
// Hex-Rays decompilation, verbatim.
int __cdecl DoEFormat(char *a1, int a2, int a3, int a4)
{
  char *v4; // esi
  int v5; // ebx
  int v6; // eax
  char v7; // dl
  int v8; // ecx
  int v9; // edi
  int v10; // ebp

  v4 = a1;
  v5 = a2;
  v6 = a3;
  if ( a2 >= 0 )
  {
    v7 = 43;
  }
  else
  {
    v7 = 45;
    v5 = -a2;
  }
  v8 = 100;
  v9 = 3;
  if ( v5 < 100 )
  {
    v8 = 10;
    v9 = 2;
    if ( v5 < 10 )
    {
      v9 = 1;
      v8 = 1;
    }
  }
  if ( a3 == 0 )
  {
    v6 = 2;
    if ( v9 == 3 )
      v6 = 3;
  }
  v10 = v6 + 1;
  if ( v6 + 1 <= a4 )
  {
    if ( v9 > v6 )
    {
      return v9 + 1;
    }
    else
    {
      *a1 = v7;
      while ( 1 )
      {
        ++v4;
        if ( v6 <= v9 )
          break;
        --v6;
        *v4 = 48;
      }
      do
      {
        *v4 = v5 / v8 + 48;
        v5 %= v8;
        ++v4;
        v8 /= 10;
      }
      while ( v8 != 0 );
    }
  }
  return v10;
}
