// scan_float  @0x4D6D0-0x4DA13
// Hex-Rays decompilation, verbatim.
void __cdecl scan_float(int a1, int *a2)
{
  char *v2; // ebx
  int v3; // edi
  int i; // ebp
  int v5; // eax
  int v6; // ecx
  char *v7; // ecx
  char v8; // al
  int v9; // eax
  char v10; // ah
  int v11; // ecx
  int *v12; // ebx
  int v13; // ebx
  int v14; // edx
  char v15; // dh
  int v16; // eax
  char v17; // [esp+0h] [ebp-80h] BYREF
  _BYTE v18[3]; // [esp+1h] [ebp-7Fh] BYREF
  int v19; // [esp+50h] [ebp-30h]
  int v20; // [esp+54h] [ebp-2Ch]
  int v21; // [esp+58h] [ebp-28h]
  unsigned int j; // [esp+5Ch] [ebp-24h]
  int v23; // [esp+60h] [ebp-20h]
  int v24; // [esp+64h] [ebp-1Ch]
  int v25; // [esp+68h] [ebp-18h]

  v2 = &v17;
  v3 = 0;
  for ( i = 0; ; ++i )
  {
    v5 = (*(int (__cdecl **)(int))a1)(a1);
    v23 = v5;
    if ( (IsTable[(unsigned __int8)(v5 + 1)] & 2) == 0 )
      break;
  }
  if ( (*(_BYTE *)(a1 + 16) & 2) != 0 )
    goto LABEL_42;
  v6 = *(_DWORD *)(a1 + 12);
  *(_DWORD *)(a1 + 12) = v6 - 1;
  if ( v6 != 0 )
  {
    if ( v5 == 43 || v5 == 45 )
    {
      v17 = v23;
      v2 = v18;
      v23 = cgetw(a1);
      if ( v23 == -1 )
        goto LABEL_42;
    }
    if ( (IsTable[(unsigned __int8)(v23 + 1)] & 0x20) != 0 || v23 == 46 )
    {
      v21 = 0;
      v24 = 0;
      if ( (IsTable[(unsigned __int8)(v23 + 1)] & 0x20) != 0 )
      {
        v24 = 1;
        while ( 1 )
        {
          *v2++ = v23;
          if ( (*(_BYTE *)(a1 + 16) & 0x10) != 0 )
            HIWORD(v21) = v23 + 10 * HIWORD(v21) - 48;
          ++v3;
          v23 = cgetw(a1);
          if ( v23 == -1 )
            break;
          if ( (IsTable[(unsigned __int8)(v23 + 1)] & 0x20) == 0 )
            goto LABEL_17;
        }
LABEL_42:
        if ( v3 > 0 && (*(_BYTE *)(a1 + 16) & 1) != 0 )
        {
          *v2 = 0;
          if ( (*(_BYTE *)(a1 + 16) & 0x10) != 0 )
          {
            if ( v17 == 45 )
              v21 = -v21;
          }
          else
          {
            off_6151C();
          }
          v10 = *(_BYTE *)(a1 + 16);
          if ( (v10 & 4) != 0 )
          {
            v11 = *a2 + 8;
            *a2 = v11;
            v12 = *(int **)(v11 - 8);
            __ES__ = *(_WORD *)(v11 - 8 + 4);
          }
          else if ( (v10 & 8) != 0 )
          {
            v13 = *a2 + 4;
            *a2 = v13;
            __ES__ = __DS__;
            v12 = *(int **)(v13 - 4);
          }
          else
          {
            v14 = *a2 + 4;
            *a2 = v14;
            __ES__ = __DS__;
            v12 = *(int **)(v14 - 4);
          }
          v15 = *(_BYTE *)(a1 + 16);
          if ( (v15 & 0x10) != 0 )
          {
            v16 = v21;
          }
          else
          {
            if ( (v15 & 0x20) != 0 || (v15 & 0x40) != 0 )
            {
              *v12 = v19;
              v12[1] = v20;
              goto LABEL_60;
            }
            v16 = _FDFS(a1: v19, a2: v20, a3: v12);
          }
          *v12 = v16;
        }
LABEL_60:
        JUMPOUT(0x4D3FC);
      }
LABEL_17:
      if ( v23 == 46 )
      {
        *v2++ = 46;
        v23 = cgetw(a1);
        if ( v23 == -1 )
          goto LABEL_42;
        if ( v24 == 0 && (IsTable[(unsigned __int8)(v23 + 1)] & 0x20) == 0 )
          goto LABEL_41;
        ++v3;
        do
        {
          if ( (IsTable[(unsigned __int8)(v23 + 1)] & 0x20) == 0 )
            break;
          ++v3;
          *v2++ = v23;
          v23 = cgetw(a1);
        }
        while ( v23 != -1 );
        if ( (*(_BYTE *)(a1 + 16) & 0x10) != 0 )
        {
          v7 = v2;
          for ( j = 0; ; j /= 0xAu )
          {
            v8 = *--v7;
            if ( *v7 == 46 )
              break;
            v25 = 10;
            BYTE2(j) = v8 - 48;
          }
          LOWORD(v21) = j;
        }
        if ( v23 == -1 )
          goto LABEL_42;
      }
      if ( (*(_BYTE *)(a1 + 16) & 0x10) == 0 && (v23 == 101 || v23 == 69) )
      {
        ++v3;
        *v2 = v23;
        v9 = cgetw(a1);
        ++v2;
        v23 = v9;
        if ( v9 == -1 )
          goto LABEL_42;
        if ( v9 == 43 || v9 == 45 )
        {
          ++v3;
          *v2++ = v23;
          v23 = cgetw(a1);
          if ( v23 == -1 )
            goto LABEL_42;
        }
        if ( (IsTable[(unsigned __int8)(v23 + 1)] & 0x20) != 0 )
        {
          while ( 1 )
          {
            ++v3;
            *v2++ = v23;
            v23 = cgetw(a1);
            if ( v23 == -1 )
              goto LABEL_42;
            if ( (IsTable[(unsigned __int8)(v23 + 1)] & 0x20) == 0 )
              goto LABEL_41;
          }
        }
        v3 = 0;
      }
    }
  }
LABEL_41:
  (*(void (__cdecl **)(int, int))(a1 + 4))(a1: v23, a2: a1);
  goto LABEL_42;
}
