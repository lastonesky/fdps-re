// sub_47D50  @0x47D50-0x47E68
// Hex-Rays decompilation, verbatim.
int __cdecl sub_47D50(int a1, char a2, char a3, char a4)
{
  unsigned int v4; // eax
  int v5; // eax
  int v6; // edi
  int v7; // eax
  int v8; // edx
  int result; // eax
  int v10; // edx
  int v11; // edx
  _BYTE v12[4]; // [esp+0h] [ebp-14h] BYREF
  __int16 v13; // [esp+4h] [ebp-10h]

  v4 = a2 & 0xF0;
  if ( v4 < 0xB0 )
  {
    if ( v4 < 0x90 )
    {
      if ( v4 != 128 )
      {
LABEL_16:
        v5 = 0;
        goto LABEL_17;
      }
    }
    else if ( v4 > 0x90 && v4 != 160 )
    {
      goto LABEL_16;
    }
    goto LABEL_14;
  }
  if ( v4 > 0xB0 )
  {
    if ( v4 < 0xD0 )
    {
      if ( v4 != 192 )
        goto LABEL_16;
    }
    else if ( v4 > 0xD0 )
    {
      if ( v4 != 224 )
        goto LABEL_16;
      goto LABEL_14;
    }
    v5 = 2;
    goto LABEL_17;
  }
LABEL_14:
  v5 = 3;
LABEL_17:
  v6 = v5;
  if ( (unsigned int)(*(_DWORD *)(a1 + 428) + v5) > 0x200 && *(int *)(a1 + 424) > 0 )
  {
    v13 = *(_WORD *)(a1 + 424);
    sub_3DA33(a1: (int)v12, a2: *(_DWORD *)a1, a3: 1282, a4: (int)v12, a5: 0);
    *(_DWORD *)(a1 + 424) = 0;
    *(_DWORD *)(a1 + 428) = 0;
  }
  v7 = *(_DWORD *)(a1 + 428);
  v8 = *(_DWORD *)(a1 + 8);
  *(_DWORD *)(a1 + 428) = v7 + 1;
  *(_BYTE *)(v8 + v7 + 256) = a2;
  result = *(_DWORD *)(a1 + 428);
  v10 = *(_DWORD *)(a1 + 8);
  *(_DWORD *)(a1 + 428) = result + 1;
  *(_BYTE *)(v10 + result + 256) = a3;
  if ( v6 == 3 )
  {
    result = *(_DWORD *)(a1 + 428);
    v11 = *(_DWORD *)(a1 + 8);
    *(_DWORD *)(a1 + 428) = result + 1;
    *(_BYTE *)(v11 + result + 256) = a4;
  }
  ++*(_DWORD *)(a1 + 424);
  return result;
}
