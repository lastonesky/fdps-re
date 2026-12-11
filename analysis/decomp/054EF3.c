// AdjField  @0x54EF3-0x54F63
// Hex-Rays decompilation, verbatim.
void __cdecl AdjField(char *a1, int a2, int a3)
{
  int v3; // esi
  int v4; // ebx
  char *v5; // edx
  char *v6; // eax
  char v7; // ah
  char v8; // [esp+4h] [ebp-10h]

  v3 = a2;
  v4 = a3;
  if ( a2 != a3 )
  {
    v5 = &a1[a3];
    v8 = a1[1];
    v6 = &a1[a2];
    do
    {
      --v6;
      --v5;
      --v3;
      *v5 = *v6;
      --v4;
    }
    while ( v6 != a1 );
    v7 = *a1;
    if ( *a1 == 46 )
    {
      a1[--v4] = 48;
    }
    else if ( (v7 == 43 || v7 == 45) && v8 == 46 )
    {
      a1[v4--] = 48;
      a1[v4] = *a1;
    }
    memset(a1: v4, a2: (int)a1, a3: 32, a4: v4);
  }
}
