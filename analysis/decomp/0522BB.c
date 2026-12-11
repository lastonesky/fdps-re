// __isindst  @0x522BB-0x52593
// Hex-Rays decompilation, verbatim.
int __cdecl _isindst(_DWORD *a1)
{
  int v1; // ebp
  _DWORD *v2; // edi
  _DWORD *v3; // esi
  int v4; // edx
  int v5; // eax
  int v6; // edx
  int v7; // eax
  int v8; // ecx
  int v9; // eax
  int v10; // eax
  int v11; // ecx
  int v12; // edx
  int v13; // edi
  int v14; // ecx
  int v15; // edx
  int v16; // eax
  int v17; // edi
  int v18; // edx
  int v20; // [esp+0h] [ebp-2Ch]
  int v21; // [esp+4h] [ebp-28h]
  bool v22; // [esp+8h] [ebp-24h]
  int v23; // [esp+Ch] [ebp-20h]
  int v24; // [esp+10h] [ebp-1Ch]
  int v25; // [esp+14h] [ebp-18h]
  int v26; // [esp+18h] [ebp-14h]

  v1 = 0;
  if ( *off_614F2 == 0 )
    goto LABEL_56;
  v22 = check_order(a1: dword_6145C, a2: dword_61480, a3: a1[5]);
  if ( v22 )
  {
    v2 = dword_61480;
    v3 = dword_6145C;
  }
  else
  {
    v2 = dword_6145C;
    v3 = dword_61480;
  }
  v25 = a1[4];
  if ( _leapyear(a1: a1[5] + 1900) )
  {
    v4 = *(int *)((char *)&dword_6385C + 2 * v25 + 2);
    v5 = *(int *)((char *)&dword_6385C + 2 * v25);
  }
  else
  {
    v4 = *(int *)((char *)&dword_63842 + 2 * v25 + 2);
    v5 = *(int *)((char *)&dword_63842 + 2 * v25);
  }
  v21 = (v4 >> 16) - (v5 >> 16);
  v23 = 0;
  if ( v2[8] != 0 )
  {
    v26 = v2[7];
    if ( v2[8] == 1 )
    {
      if ( _leapyear(a1: a1[5] + 1900) && dword_63846 >> 16 < v26 )
        ++v26;
      --v26;
    }
    v10 = a1[7];
    if ( v10 >= v26 )
    {
      v1 = 1;
      if ( v10 == v26 )
        goto LABEL_26;
    }
  }
  else
  {
    v6 = v2[4];
    if ( v25 > v6 )
    {
      v1 = 1;
      goto LABEL_27;
    }
    if ( v25 == v6 )
    {
      v20 = a1[3] - (a1[6] + 7 - v2[6]) % 7;
      v7 = v2[3];
      v8 = a1[3] - 1 - (a1[6] + 6 - v2[6]) % 7;
      if ( v7 == 5 )
      {
        if ( v21 - 7 < v20 )
        {
          v1 = 1;
          if ( v8 <= v21 - 7 )
LABEL_26:
            v23 = 1;
        }
      }
      else
      {
        v9 = 7 * (v7 - 1) + 1;
        if ( v9 <= v20 )
        {
          v1 = 1;
          if ( v8 < v9 )
            goto LABEL_26;
        }
      }
    }
  }
LABEL_27:
  if ( v23 != 0 )
    v1 = time_less(a1, a2: v2) == 0;
  if ( v1 == 0 )
  {
    if ( v22 )
      v1 = v22;
    goto LABEL_56;
  }
  v11 = v3[8];
  v24 = 0;
  if ( v11 != 0 )
  {
    v17 = v3[7];
    if ( v11 == 1 )
    {
      if ( _leapyear(a1: a1[5] + 1900) && v17 > dword_63846 >> 16 )
        ++v17;
      --v17;
    }
    v18 = a1[7];
    if ( v17 > v18 )
      goto LABEL_52;
    v1 = 0;
    if ( v17 != v18 )
      goto LABEL_52;
    goto LABEL_51;
  }
  v12 = v3[4];
  if ( v25 <= v12 )
  {
    if ( v25 != v12 )
      goto LABEL_52;
    v13 = a1[3] - (a1[6] + 7 - v3[6]) % 7;
    v14 = a1[3] - 1 - (a1[6] + 6 - v3[6]) % 7;
    v15 = v3[3];
    v1 = 0;
    if ( v15 == 5 )
    {
      if ( v13 <= v21 - 7 )
      {
LABEL_38:
        v1 = 1;
        goto LABEL_52;
      }
      if ( v14 > v21 - 7 )
        goto LABEL_52;
    }
    else
    {
      v16 = 7 * (v15 - 1) + 1;
      if ( v13 < v16 )
        goto LABEL_38;
      if ( v14 >= v16 )
        goto LABEL_52;
    }
LABEL_51:
    v24 = 1;
    goto LABEL_52;
  }
  v1 = 0;
LABEL_52:
  if ( v24 != 0 )
    v1 = time_less(a1, a2: v3);
  if ( v22 )
    v1 = v22 - v1;
LABEL_56:
  a1[8] = v1;
  return v1;
}
