// scan_int  @0x4DA13-0x4DC3C
// Hex-Rays decompilation, verbatim.
void __cdecl scan_int(int a1, int *a2, int a3, int a4)
{
  int v4; // ebp
  int v5; // edi
  int v6; // esi
  int v7; // eax
  int v8; // edx
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // eax
  int v13; // eax
  int v14; // eax
  char v15; // ah
  int v16; // edx
  _WORD *v17; // eax
  int v18; // ebp
  int v19; // ecx
  int v20; // [esp+0h] [ebp-20h]
  int v21; // [esp+4h] [ebp-1Ch]
  int i; // [esp+8h] [ebp-18h]

  v4 = a3;
  v5 = 0;
  v6 = 0;
  for ( i = 0; ; ++i )
  {
    v7 = (*(int (__cdecl **)(int))a1)(a1);
    v21 = v7;
    if ( (IsTable[(unsigned __int8)(v7 + 1)] & 2) == 0 )
      break;
  }
  if ( (*(_BYTE *)(a1 + 16) & 2) != 0 )
    goto LABEL_34;
  v8 = *(_DWORD *)(a1 + 12);
  *(_DWORD *)(a1 + 12) = v8 - 1;
  if ( v8 != 0 )
  {
    v20 = 43;
    if ( a4 != 0 && (v7 == 43 || v7 == 45) )
    {
      v20 = v7;
      v21 = cgetw(a1);
      if ( v21 == -1 )
        goto LABEL_34;
    }
    if ( a3 == 0 )
    {
      if ( v21 != 48 )
      {
        v4 = 10;
        goto LABEL_26;
      }
      v9 = cgetw(a1);
      v6 = 1;
      v21 = v9;
      if ( v9 != -1 )
      {
        if ( v9 != 120 && v9 != 88 )
        {
          v4 = 8;
          goto LABEL_26;
        }
        v6 = 0;
        v21 = cgetw(a1);
        if ( v21 != -1 )
        {
          v4 = 16;
          goto LABEL_26;
        }
      }
      goto LABEL_34;
    }
    if ( a3 != 16 || v21 != 48 )
      goto LABEL_26;
    v10 = cgetw(a1);
    v6 = 1;
    v21 = v10;
    if ( v10 == -1 )
    {
LABEL_34:
      if ( v20 == 45 )
        v5 = -v5;
      if ( v6 > 0 )
      {
        v15 = *(_BYTE *)(a1 + 16);
        if ( (v15 & 1) != 0 )
        {
          if ( (v15 & 4) != 0 )
          {
            v16 = *a2 + 8;
            *a2 = v16;
            v17 = *(_WORD **)(v16 - 8);
            __ES__ = *(_WORD *)(v16 - 8 + 4);
          }
          else if ( (v15 & 8) != 0 )
          {
            v18 = *a2 + 4;
            *a2 = v18;
            __ES__ = __DS__;
            v17 = *(_WORD **)(v18 - 4);
          }
          else
          {
            v19 = *a2 + 4;
            *a2 = v19;
            __ES__ = __DS__;
            v17 = *(_WORD **)(v19 - 4);
          }
          if ( (*(_BYTE *)(a1 + 16) & 0x10) != 0 )
            *v17 = v5;
          else
            *(_DWORD *)v17 = v5;
        }
      }
      JUMPOUT(0x4D3FC);
    }
    if ( v10 == 120 || v10 == 88 )
    {
      v11 = cgetw(a1);
      v6 = 0;
      goto LABEL_25;
    }
LABEL_26:
    while ( 1 )
    {
      v12 = radix_value(a1: v21);
      if ( v12 >= v4 )
        break;
      v5 = v12 + v4 * v5;
      v11 = cgetw(a1);
      ++v6;
LABEL_25:
      v21 = v11;
      if ( v11 == -1 )
        goto LABEL_34;
    }
    if ( v21 == 58 && *(char *)(a1 + 16) < 0 )
    {
      while ( 1 )
      {
        v13 = cgetw(a1);
        ++v6;
        v21 = v13;
        if ( v13 == -1 )
          goto LABEL_34;
        v14 = radix_value(a1: v13);
        if ( v14 >= v4 )
          break;
        v5 = v14 + v4 * v5;
      }
    }
  }
  (*(void (__cdecl **)(int, int))(a1 + 4))(a1: v21, a2: a1);
  goto LABEL_34;
}
