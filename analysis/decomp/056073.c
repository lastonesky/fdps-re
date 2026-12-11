// _splitpath2  @0x56073-0x56111
// Hex-Rays decompilation, verbatim.
int __cdecl splitpath2(char *a1, _BYTE *a2, _DWORD *a3, _DWORD *a4, _DWORD *a5, _DWORD *a6)
{
  char *v6; // ebx
  void *v7; // eax
  char v8; // dl
  char *v9; // edi
  char *v10; // ecx
  char *v11; // esi
  char v12; // dl
  void *v13; // eax
  void *v14; // eax

  v6 = a1;
  v7 = a2;
  if ( *a1 != 0 && a1[1] == 58 )
  {
    if ( a3 != nullptr )
    {
      *a3 = a2;
      v8 = *a1;
      a2[2] = 0;
      *a2 = v8;
      a2[1] = 58;
      v7 = a2 + 3;
    }
    v6 = a1 + 2;
  }
  else if ( a3 != nullptr )
  {
    *a3 = a2;
    *a2 = 0;
    v7 = a2 + 1;
  }
  v9 = v6;
  v10 = v6;
LABEL_9:
  v11 = nullptr;
  while ( 1 )
  {
    v12 = *v6;
    if ( *v6 == 0 )
      break;
    if ( v12 == 46 )
    {
      v11 = v6++;
    }
    else
    {
      ++v6;
      if ( v12 == 92 || v12 == 47 )
      {
        v9 = v6;
        goto LABEL_9;
      }
    }
  }
  v13 = (void *)pcopy(a1: a4, a2: v7, a3: v10, a4: (int)v9);
  if ( v11 == nullptr )
    v11 = v6;
  v14 = (void *)pcopy(a1: a5, a2: v13, a3: v9, a4: (int)v11);
  return pcopy(a1: a6, a2: v14, a3: v11, a4: (int)v6);
}
