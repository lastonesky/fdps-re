// sub_49E60  @0x49E60-0x4A20D
// Hex-Rays decompilation, verbatim.
unsigned int __cdecl sub_49E60(int *a1, int a2, int a3)
{
  unsigned int result; // eax
  unsigned int v4; // ebx
  unsigned int v5; // edi
  unsigned int v6; // esi
  int v7; // eax
  char *v8; // ebp
  int v9; // eax
  char *v10; // edi
  unsigned int v11; // esi
  unsigned int v12; // edx
  char *v13; // eax
  int v14; // esi
  __int16 v15; // [esp+0h] [ebp-24h] BYREF
  int v16; // [esp+2h] [ebp-22h]
  char v17[4]; // [esp+Ch] [ebp-18h] BYREF
  __int16 v18; // [esp+10h] [ebp-14h]

  if ( a1 == nullptr )
    return 0;
  a1[1] = 2;
  result = sub_47FB0(a1: a2, a2: a3);
  if ( result == 0 )
  {
    strcpy(&byte_69EF0, "Invalid XMIDI sequence\n");
    return result;
  }
  v4 = ((*(_DWORD *)(result + 4) & 0xFF000000) >> 24)
     + ((*(_DWORD *)(result + 4) & 0xFF00) << 8)
     + ((unsigned __int8)*(_DWORD *)(result + 4) << 24)
     + ((*(_DWORD *)(result + 4) & 0xFF0000u) >> 8)
     + 8;
  a1[2] = 0;
  v5 = result + v4;
  a1[3] = 0;
  v6 = result + 12;
  for ( a1[4] = 0;
        v6 < v5;
        v6 += ((*(_DWORD *)(v6 + 4) & 0xFF000000) >> 24)
            + ((unsigned __int8)*(_DWORD *)(v6 + 4) << 24)
            + ((*(_DWORD *)(v6 + 4) & 0xFF00) << 8)
            + ((*(_DWORD *)(v6 + 4) & 0xFF0000u) >> 8)
            + 8 )
  {
    if ( strncmp(a1: v6, a2: aTimb, a3: 4) == 0 )
      a1[2] = v6;
    if ( strncmp(a1: v6, a2: &aPucrbrn[3], a3: 4) == 0 )
      a1[3] = v6;
    if ( strncmp(a1: v6, a2: &aNotevnt[3], a3: 4) == 0 )
      a1[4] = v6;
  }
  if ( a1[4] == 0 )
  {
    strcpy(&byte_69EF0, "Invalid XMIDI sequence\n");
    return 0;
  }
  a1[6] = 0;
  a1[7] = 0;
  a1[8] = 0;
  a1[9] = 0;
  a1[10] = 1;
  sub_48BF0(a1);
  a1[5] = a1[4] + 8;
  v7 = dword_6A020;
  a1[13] = dword_6A020;
  a1[14] = v7;
  a1[16] = 0;
  a1[15] = 0;
  a1[17] = 100;
  a1[18] = 100;
  a1[20] = 0;
  a1[19] = 0;
  v8 = (char *)a1[2];
  a1[21] = 0;
  if ( v8 == nullptr )
    return 1;
  memmove(a1: byte_6A0FC, a2: v8, a3: 0x200u);
  v9 = *a1;
  if ( *(_DWORD *)(*a1 + 420) != 0 )
  {
    v10 = byte_6A0FC;
    v11 = 0;
    while ( 1 )
    {
      v9 = *(unsigned __int16 *)&byte_6A0FC[8];
      if ( v11 >= *(unsigned __int16 *)&byte_6A0FC[8] )
        break;
      if ( (*(int (__cdecl **)(int, int, _DWORD))(*a1 + 420))(
             a1: *a1,
             a2: (unsigned __int16)(*((_WORD *)v10 + 5) & 0xFF00) >> 8,
             a3: (unsigned __int8)*((_WORD *)v10 + 5)) != 0 )
      {
        v12 = v11 + 1;
        v13 = &byte_6A0FC[2 * v11 + 2];
        while ( v12 < *(unsigned __int16 *)&byte_6A0FC[8] )
        {
          v13 += 2;
          ++v12;
          *((_WORD *)v13 + 3) = *((_WORD *)v13 + 4);
        }
        --*(_WORD *)&byte_6A0FC[8];
        if ( (unsigned __int8)byte_6A0FC[5] >= 2u )
        {
          byte_6A0FC[5] -= 2;
        }
        else
        {
          byte_6A0FC[5] -= 2;
          --byte_6A0FC[4];
        }
      }
      else
      {
        v10 += 2;
        ++v11;
      }
    }
  }
  if ( *(_WORD *)&byte_6A0FC[8] == 0 )
    return 1;
  if ( sub_3DBA8(a1: v9) != 0 )
  {
    strcpy(&byte_69EF0, "No timbres loaded\n");
    return -1;
  }
  ++*(_DWORD *)(*a1 + 20);
  v14 = *a1;
  if ( *(int *)(*a1 + 424) > 0 )
  {
    v18 = *(_WORD *)(v14 + 424);
    sub_3DA33(a1: *(_DWORD *)v14, a2: *(_DWORD *)v14, a3: 1282, a4: (int)v17, a5: 0);
    *(_DWORD *)(v14 + 424) = 0;
    *(_DWORD *)(v14 + 428) = 0;
  }
  memmove(a1: (char *)(*(_DWORD *)(*a1 + 8) + 256), a2: byte_6A0FC, a3: 0x200u);
  sub_3DA33(a1: *a1, a2: *(_DWORD *)*a1, a3: 1283, a4: 0, a5: (int)&v15);
  --*(_DWORD *)(*a1 + 20);
  if ( v15 != 0 )
    return 1;
  sprintf(
    a1: (int)&byte_69EF0,
    a2: "Driver could not install timbre bank %u, patch %u\n",
    (__int16)v16 >> 8,
    (unsigned __int8)v16);
  return -1;
}
