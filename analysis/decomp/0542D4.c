// sub_542D4  @0x542D4-0x544D5
// Hex-Rays decompilation, verbatim.
int __cdecl sub_542D4(int a1)
{
  int v1; // ecx
  _DWORD *v2; // edi
  int v3; // eax
  unsigned __int64 v4; // rax
  int v5; // eax
  char *v6; // edx
  unsigned int v7; // eax
  int v8; // ebx
  _DWORD *v9; // edi
  int v10; // ebx
  unsigned int v11; // esi
  int v12; // ebx
  int result; // eax
  int v14; // ebx

  v1 = a1;
  v2 = *(_DWORD **)a1;
  v3 = 0;
  if ( *(_DWORD *)(*(_DWORD *)a1 + 24) == 2 || v2[6] == 3 )
    v3 = 1;
  if ( *(_DWORD *)(a1 + 52) == 2 || *(_DWORD *)(a1 + 52) == 3 )
  {
    v3 |= 2u;
    if ( (*(_DWORD *)(a1 + 56) & 2) != 0 )
      v3 |= 4u;
  }
  if ( *(_DWORD *)(a1 + 52) == 1 || *(_DWORD *)(a1 + 52) == 3 )
    v3 |= 8u;
  if ( *(_DWORD *)(a1 + 64) == 127 && *(_DWORD *)(a1 + 68) == 64 )
  {
    if ( (*(_DWORD *)(a1 + 56) & 1) != 0 )
      v3 |= 0x10u;
  }
  else
  {
    v3 |= 0x40u;
  }
  dword_614F8 = v3;
  LODWORD(v4) = 0;
  HIDWORD(v4) = *(_DWORD *)(a1 + 60);
  if ( SHIDWORD(v4) <= 0 )
    HIDWORD(v4) = 1;
  v5 = v4 / (unsigned int)(v2[5] << 16);
  v6 = (char *)(v5 - (_DWORD)sub_10000);
  if ( v5 <= (int)sub_10000 )
    v6 = (char *)sub_10000 - v5;
  if ( (unsigned int)v6 > dword_6A008 )
  {
    LODWORD(qword_6150C) = v5 << 16;
    v7 = HIWORD(v5);
    v8 = v7 + 1;
    if ( (dword_614F8 & 2) != 0 )
    {
      v7 *= 2;
      v8 *= 2;
    }
    if ( (dword_614F8 & 8) != 0 )
    {
      v7 *= 2;
      v8 *= 2;
    }
    HIDWORD(qword_6150C) = v7;
    dword_61514 = v8;
    dword_614F8 |= 0x20u;
  }
  dword_61504 = v2[20];
  dword_61508 = v2[19] + dword_61504;
  v9 = (_DWORD *)dword_61504;
  do
  {
    v10 = *(_DWORD *)(v1 + 40);
    dword_614FC = *(_DWORD *)(v1 + 4 * v10 + 24) + *(_DWORD *)(v1 + 4 * v10 + 8);
    dword_61500 = *(_DWORD *)(v1 + 4 * v10 + 16) + *(_DWORD *)(v1 + 4 * v10 + 8);
    if ( *(_DWORD *)(v1 + 2120) != 0 )
      (*(void (__stdcall **)(int))(v1 + 2120))(a1: v1);
    v11 = dword_614FC;
    ((void (__usercall *)(int@<eax>, _DWORD *@<edi>, _BYTE *@<esi>))funcs_54410[dword_614F8])(
      result: 0,
      a2: v9,
      a3: (_BYTE *)dword_614FC);
    v1 = a1;
    v12 = *(_DWORD *)(a1 + 40);
    result = v11 - *(_DWORD *)(a1 + 4 * v12 + 8);
    *(_DWORD *)(a1 + 4 * v12 + 24) = result;
    if ( v11 < dword_61500 )
      break;
    if ( *(_DWORD *)(a1 + 2124) != 0 )
      result = (*(int (__stdcall **)(int))(a1 + 2124))(a1);
    if ( *(_DWORD *)(a1 + 48) != 0 )
    {
      if ( *(_DWORD *)(a1 + 48) == 1 )
      {
        v14 = *(_DWORD *)(a1 + 40) ^ 1;
        if ( *(_DWORD *)(a1 + 4 * v14 + 32) != 0 )
        {
          *(_DWORD *)(a1 + 4) = 2;
          if ( *(_DWORD *)(a1 + 2128) != 0 )
            return (*(int (__stdcall **)(int))(a1 + 2128))(a1);
          return result;
        }
        if ( *(_DWORD *)(a1 + 4 * v14 + 16) == 0 || *(_DWORD *)(a1 + 4 * v14 + 24) != 0 )
          return result;
        *(_DWORD *)(a1 + 40) = v14;
      }
      else
      {
        --*(_DWORD *)(a1 + 48);
      }
    }
    *(_DWORD *)(a1 + 4 * *(_DWORD *)(a1 + 40) + 24) = 0;
  }
  while ( (unsigned int)v9 < dword_61508 );
  return result;
}
