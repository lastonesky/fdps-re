// sub_49C10  @0x49C10-0x49C88
// Hex-Rays decompilation, verbatim.
int __cdecl sub_49C10(int a1, const void *a2)
{
  int result; // eax
  int v3; // esi
  int v4; // eax
  int v5; // eax
  int v6; // edi
  int *v7; // esi

  result = sub_3CF42(a1, a2: 0);
  v3 = result;
  if ( result != 0 )
  {
    v4 = sub_3CEED(a1);
    sub_3E675(a1: v4, a2: v3, a3: v4);
    v6 = v5;
    off_60384(a1: v3);
    if ( v6 != 0 )
    {
      v7 = sub_49560(a1: v6, a2);
      if ( v7 == nullptr )
        sub_3E768(a1: 0, a2: v6);
      return (int)v7;
    }
    else
    {
      return 0;
    }
  }
  else
  {
    strcpy(&byte_69EF0, "Driver file not found\n");
  }
  return result;
}
