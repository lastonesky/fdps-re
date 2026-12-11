// sub_47959  @0x47959-0x47A86
// Hex-Rays decompilation, verbatim.
void __cdecl sub_47959(int a1, int a2, int a3)
{
  int v3; // ecx
  int v4; // ebp
  int v5; // eax
  _DWORD *v6; // esi
  int v7; // edi
  int v8; // eax
  bool v9; // eax

  sub_47564();
  if ( strnicmp(a1: a2, a2: aCreative, a3: 8) == 0 )
  {
    v4 = 0;
  }
  else
  {
    if ( strnicmp(a1: a2 + 8, a2: aWave, a3: 4) != 0 )
    {
      strcpy(&byte_69EF0, "Unrecognized digital audio file type\n");
      return;
    }
    v4 = 1;
  }
  sub_3EA1A(a1: 0, a2, a3: a1, a4: v3, a5: a1);
  v6 = (_DWORD *)v5;
  v7 = v5;
  if ( v5 != 0 )
  {
    sub_3EC6B(a1: v5, a2: v5);
    v6[541] = 0;
    if ( v4 != 0 )
    {
      v6[547] = 1;
      sub_3FD8E(a1: v8, a2: (int)v6, a3: (int)sub_47596);
      sub_47871(a1: a2, a2: (int)v6);
    }
    else
    {
      v6[542] = *(unsigned __int16 *)(a2 + 20) + a2;
      v6[545] = a3;
      v9 = a3 == -1;
      v6[546] = v9;
      v6[547] = 1;
      sub_3FD8E(a1: v9, a2: (int)v6, a3: (int)sub_47861);
      sub_475F4(a1: v6, a2: 0);
    }
    if ( *(_DWORD *)(v7 + 2188) == -1 )
      strcpy(&byte_69EF0, "Invalid or missing data block\n");
  }
}
