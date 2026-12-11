// sub_450F4  @0x450F4-0x453F1
// Hex-Rays decompilation, verbatim.
int __usercall sub_450F4@<eax>(int a1@<ebx>, void *a2, int a3)
{
  int result; // eax
  int v4; // ebp
  signed int i; // esi
  unsigned int j; // esi
  char *v7; // ebx
  _WORD v8[140]; // [esp+0h] [ebp-178h] BYREF
  char v9[80]; // [esp+118h] [ebp-60h] BYREF
  char *v10; // [esp+168h] [ebp-10h]

  memset(a1, a2: (int)v8, a3: 0, a4: 280);
  memset(a1, a2: (int)&v8[128], a3: -1, a4: 24);
  result = fopen(a1: a3, a2: (unsigned __int8 *)aRt);
  v4 = result;
  if ( result != 0 )
  {
    while ( fgets(a1: v9, a2: 80, a3: v4) != 0 && (*(_BYTE *)(v4 + 12) & 0x10) == 0 )
    {
      for ( i = strlen(a1: v9) - 1; i >= 0 && (IsTable[(unsigned __int8)(v9[i] + 1)] & 2) != 0; --i )
        v9[i] = 0;
      for ( j = 0; j < strlen(a1: v9) && (IsTable[(unsigned __int8)(v9[j] + 1)] & 2) != 0; ++j )
        ;
      v7 = &v9[j];
      while ( j < strlen(a1: v9) && (IsTable[(unsigned __int8)(v9[j] + 1)] & 2) == 0 )
        ++j;
      v10 = &v9[j];
      while ( j < strlen(a1: v9) && (IsTable[(unsigned __int8)(v9[j] + 1)] & 2) != 0 )
        ++j;
      if ( j < strlen(a1: v9) )
      {
        *v10 = 0;
        if ( *v7 != 59 )
        {
          if ( strnicmp(a1: v7, a2: aDriver, a3: 7) == 0 )
          {
            strcpy(a1: (char *)&v8[64], a2: &v9[j]);
          }
          else if ( strnicmp(a1: v7, a2: aDevice, a3: 7) == 0 )
          {
            strcpy(a1: (char *)v8, a2: &v9[j]);
          }
          else if ( strnicmp(a1: v7, a2: aIoAddr, a3: 8) == 0 )
          {
            v8[128] = sub_45047(a1: &v9[j], a2: 16, a3: nullptr);
          }
          else if ( strnicmp(a1: v7, a2: aIrq, a3: 4) == 0 )
          {
            v8[129] = sub_45047(a1: &v9[j], a2: 10, a3: nullptr);
          }
          else if ( strnicmp(a1: v7, a2: aDma8Bit, a3: 10) == 0 )
          {
            v8[130] = sub_45047(a1: &v9[j], a2: 10, a3: nullptr);
          }
          else if ( strnicmp(a1: v7, a2: aDma16Bit, a3: 11) == 0 )
          {
            v8[131] = sub_45047(a1: &v9[j], a2: 10, a3: nullptr);
          }
        }
      }
    }
    fclose(a1: v4);
    if ( strlen(a1: (const char *)&v8[64]) != 0 && strlen(a1: (const char *)v8) != 0 )
    {
      qmemcpy(a2, v8, 280);
      return 1;
    }
    else
    {
      strcpy(&byte_69EF0, "Corrupted .INI file\n");
      return 0;
    }
  }
  return result;
}
