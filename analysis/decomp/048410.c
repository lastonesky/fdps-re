// sub_48410  @0x48410-0x48852
// Hex-Rays decompilation, verbatim.
void __cdecl sub_48410(int a1, char a2, unsigned int a3, int a4, int a5)
{
  int v5; // ecx
  int v6; // edi
  int v7; // edx
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // eax
  int v12; // ett
  int v13; // eax
  int v14; // ebp
  int v15; // edx
  int i; // eax
  int v17; // eax
  int v18; // edx
  int v19; // eax
  int v20; // ecx
  int v21; // ebp
  int v22; // eax
  int v23; // edi
  int v24; // eax
  int v25; // [esp+0h] [ebp-20h]
  int v26; // [esp+4h] [ebp-1Ch]
  int v27; // [esp+Ch] [ebp-14h]
  int v28; // [esp+10h] [ebp-10h]

  v6 = a4;
  v27 = *(_DWORD *)a1;
  v7 = a2 & 0xF0;
  v28 = a2 & 0xF;
  v26 = *(_DWORD *)(a1 + 4 * v28 + 144);
  if ( v7 == 176 || v7 == 192 || v7 == 224 )
    sub_48250(a1: a1 + 208, a2: v28 | v7, a3, a4);
  if ( v7 != 176 )
    goto LABEL_31;
  if ( a5 != 0 )
  {
    v8 = a1 + 4 * v28;
    if ( *(_DWORD *)(v8 + 656) != -1 )
    {
      v6 = *(_DWORD *)(v8 + 656);
      *(_DWORD *)(v8 + 656) = -1;
    }
  }
  v25 = a1 + 4 * v28;
  v9 = v27 + 4 * v26;
  if ( a3 < 0x6F )
  {
    if ( a3 < 0x6C )
    {
      if ( a3 >= 6 )
      {
        if ( a3 <= 6 )
        {
          sub_48410(a1, a2: a2 & 0xF | 0xB0, a3: 100, a4: 0, a5: 0);
          sub_48410(a1, a2: a2 & 0xF | 0xB0, a3: 101, a4: 0, a5: 0);
          sub_48410(a1, a2: a2 & 0xF | 0xB0, a3: 38, a4: 0, a5: 0);
        }
        else if ( a3 == 7 )
        {
          v12 = v6 * *(_DWORD *)(a1 + 52);
          v6 = v12 / 127;
          if ( v12 / 127 > 127 )
            v6 = 127;
          if ( v6 < 0 )
            v6 = 0;
        }
      }
    }
    else
    {
      if ( a3 > 0x6C )
      {
        if ( a3 <= 0x6D )
        {
          sub_41529(a1: v9, a2: a1, a3: v6);
        }
        else
        {
          v21 = v28 + 1;
          if ( v6 < 64 )
          {
            if ( *(_DWORD *)(v9 + 32) == 1 )
            {
              sub_48930(a1, a2: v28);
              sub_41D0A(a1: v26 + 1, a2: v27, a3: v26 + 1);
              sub_41D80(a1: v24, a2: a1, a3: v21, a4: v21);
            }
          }
          else if ( *(_DWORD *)(v9 + 32) != 1 )
          {
            sub_41C25(a1: v9, a2: 4 * v28, a3: v27, a4: v5, a5: v27);
            v23 = v22;
            if ( v22 != 0 )
            {
              sub_41D80(a1: v22, a2: a1, a3: v21, a4: v22);
              *(_DWORD *)(v27 + 4 * v23 + 92) = a1;
            }
          }
        }
        return;
      }
      if ( *(_DWORD *)(a1 + 28) != 0 )
        *(_DWORD *)(v25 + 656) = (*(int (__cdecl **)(int, int, int))(a1 + 28))(a1, a2: v28, a3: v6);
    }
LABEL_31:
    v10 = v27 + 4 * v26;
    if ( *(_DWORD *)(v10 + 32) != 1 || a1 == *(_DWORD *)(v10 + 96) )
    {
      v11 = v27 + 4 * v26;
      if ( v7 == 144 )
      {
        ++*(_DWORD *)(v11 + 352);
      }
      else if ( v7 == 128 )
      {
        --*(_DWORD *)(v11 + 352);
      }
      *(_DWORD *)(v27 + 4 * v26 + 224) = a1;
      if ( *(_DWORD *)(v27 + 416) == 0
        || (*(int (__cdecl **)(int, int, int, unsigned int, int))(v27 + 416))(
             a1: v27,
             a2: a1,
             a3: v26 | v7,
             a4: a3,
             a5: v6) == 0 )
      {
        sub_47D50(a1: v27, a2: v26 | v7, a3, a4: v6);
      }
    }
    return;
  }
  if ( a3 <= 0x6F )
  {
    if ( *(_DWORD *)(v9 + 32) != 1 )
    {
      if ( v6 >= 64 )
        *(_DWORD *)(v9 + 32) = 2;
      else
        *(_DWORD *)(v9 + 32) = 0;
    }
    return;
  }
  if ( a3 < 0x75 )
  {
    if ( a3 >= 0x73 )
    {
      if ( a3 > 0x73 )
      {
        v15 = a1;
        for ( i = 0; i < 4; ++i )
        {
          if ( *(_DWORD *)(v15 + 128) == -1 )
            break;
          v15 += 4;
        }
        if ( i != 4 )
        {
          *(_DWORD *)(a1 + 4 * i + 128) = v6;
          *(_DWORD *)(a1 + 4 * i + 112) = *(_DWORD *)(a1 + 20);
        }
        return;
      }
      *(_DWORD *)(v25 + 656) = *(unsigned __int8 *)(v6 + *(_DWORD *)(a1 + 24));
    }
    goto LABEL_31;
  }
  if ( a3 <= 0x75 )
  {
    if ( v6 >= 64 )
    {
      v17 = 3;
      v18 = a1 + 12;
      do
      {
        if ( *(_DWORD *)(v18 + 128) != -1 )
          break;
        --v17;
        v18 -= 4;
      }
      while ( v17 >= 0 );
      if ( v17 != -1 )
      {
        v19 = a1 + 4 * v17;
        v20 = *(_DWORD *)(v19 + 128);
        if ( v20 != 0 )
        {
          *(_DWORD *)(v19 + 128) = v20 - 1;
          if ( v20 == 1 )
            *(_DWORD *)(v19 + 128) = -1;
          else
            *(_DWORD *)(a1 + 20) = *(_DWORD *)(v19 + 112);
        }
        else
        {
          *(_DWORD *)(a1 + 20) = *(_DWORD *)(v19 + 112);
        }
      }
    }
  }
  else
  {
    if ( a3 <= 0x76 )
    {
      *(_DWORD *)(a1 + 88) = 0;
      *(_DWORD *)(a1 + 104) = 0;
      v13 = *(_DWORD *)(a1 + 100);
      v14 = *(_DWORD *)(a1 + 104);
      *(_DWORD *)(a1 + 92) = 0;
      *(_DWORD *)(a1 + 104) = v14 - v13;
      return;
    }
    if ( a3 != 119 )
      goto LABEL_31;
    if ( *(_DWORD *)(a1 + 32) != 0 )
      (*(void (__cdecl **)(int, int, int))(a1 + 32))(a1, a2: v28, a3: v6);
  }
}
