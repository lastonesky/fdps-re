// scan_string  @0x4D402-0x4D51B
// Hex-Rays decompilation, verbatim.
void __usercall scan_string(_BYTE *a1@<esi>, int a2, int *a3)
{
  char v3; // dh
  int v4; // esi
  int v5; // eoff
  int v6; // ecx
  int v7; // edx
  int i; // edi
  int v9; // eax
  int v10; // [esp+0h] [ebp-1Ch]
  unsigned __int8 v11; // [esp+4h] [ebp-18h]

  if ( (*(_BYTE *)(a2 + 16) & 0x20) != 0 )
    v11 = 2;
  else
    v11 = 1;
  v3 = *(_BYTE *)(a2 + 16);
  if ( (v3 & 1) != 0 )
  {
    if ( (v3 & 4) != 0 )
    {
      v4 = *a3 + 8;
      *a3 = v4;
      v5 = v4 - 8;
      a1 = *(_BYTE **)(v4 - 8);
      __ES__ = *(_WORD *)(v5 + 4);
    }
    else if ( (v3 & 8) != 0 )
    {
      v6 = *a3 + 4;
      *a3 = v6;
      __ES__ = __DS__;
      a1 = *(_BYTE **)(v6 - 4);
    }
    else
    {
      v7 = *a3 + 4;
      *a3 = v7;
      __ES__ = __DS__;
      a1 = *(_BYTE **)(v7 - 4);
    }
  }
  for ( i = 0; ; ++i )
  {
    v10 = (*(int (__cdecl **)(int))a2)(a1: a2);
    if ( (IsTable[(unsigned __int8)(v10 + 1)] & 2) == 0 )
      break;
  }
  if ( (*(_BYTE *)(a2 + 16) & 2) != 0 )
  {
    i = 0;
  }
  else
  {
    v9 = *(_DWORD *)(a2 + 12);
    *(_DWORD *)(a2 + 12) = v9 - 1;
    if ( v9 != 0 )
    {
      while ( 1 )
      {
        ++i;
        if ( (*(_BYTE *)(a2 + 16) & 1) != 0 )
        {
          if ( v11 == 1 )
            *a1 = v10;
          else
            *(_WORD *)a1 = v10;
          a1 += v11;
        }
        v10 = cgetw(a1: a2);
        if ( v10 == -1 )
          break;
        if ( (IsTable[(unsigned __int8)(v10 + 1)] & 2) != 0 )
          goto LABEL_23;
      }
    }
    else
    {
LABEL_23:
      (*(void (__cdecl **)(int, int))(a2 + 4))(a1: v10, a2);
    }
  }
  if ( (*(_BYTE *)(a2 + 16) & 1) != 0 && i > 0 )
  {
    if ( v11 == 1 )
      *a1 = 0;
    else
      *(_WORD *)a1 = 0;
  }
  JUMPOUT(0x4D3FC);
}
