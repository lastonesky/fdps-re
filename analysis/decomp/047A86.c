// sub_47A86  @0x47A86-0x47B5E
// Hex-Rays decompilation, verbatim.
int __cdecl sub_47A86(_DWORD *a1, int a2, int a3)
{
  int v3; // eax

  v3 = strnicmp(a1: a2, a2: aCreative, a3: 8);
  if ( v3 != 0 )
  {
    if ( strnicmp(a1: a2 + 8, a2: aWave, a3: 4) != 0 )
    {
      strcpy(&byte_69EF0, "Unrecognized digital audio file type\n");
      return 0;
    }
    v3 = 1;
  }
  if ( v3 != 0 )
  {
    a1[547] = 0;
    sub_47871(a1: a2, a2: (int)a1);
  }
  else
  {
    a1[542] = *(unsigned __int16 *)(a2 + 20) + a2;
    a1[545] = a3;
    a1[546] = a3 == -1;
    a1[547] = 0;
    sub_475F4(a1, a2: 0);
  }
  if ( a1[547] == -1 )
  {
    strcpy(&byte_69EF0, "Invalid or missing data block\n");
    return 0;
  }
  return 1;
}
