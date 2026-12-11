// sub_45047  @0x45047-0x450F4
// Hex-Rays decompilation, verbatim.
int __cdecl sub_45047(const char *a1, int a2, _DWORD *a3)
{
  unsigned int i; // edi
  int v4; // ebx
  int j; // ebx
  int v6; // esi
  int v8; // [esp+0h] [ebp-14h]
  int v9; // [esp+4h] [ebp-10h]

  v8 = 0;
  v9 = 1;
  for ( i = 0; i < strlen(a1); ++i )
  {
    v4 = (unsigned __int8)a1[i];
    if ( v4 == 45 )
    {
      v9 = -v9;
    }
    else if ( (IsTable[(unsigned __int8)(v4 + 1)] & 2) == 0 )
    {
      for ( j = 0; j < a2; ++j )
      {
        v6 = (unsigned __int8)byte_6311C[j];
        if ( toupper(a1: (unsigned __int8)a1[i]) == v6 )
        {
          v8 = j + a2 * v8;
          break;
        }
      }
      if ( j == a2 )
        break;
    }
  }
  if ( a3 != nullptr )
    *a3 = &a1[i];
  return v9 * v8;
}
