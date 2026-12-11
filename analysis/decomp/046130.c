// sub_46130  @0x46130-0x465AD
// Hex-Rays decompilation, verbatim.
int __usercall sub_46130@<eax>(int a1@<edi>, int a2)
{
  int v2; // eax
  int v3; // ebx
  int v4; // ecx
  int v5; // eax
  int v6; // ebx
  int v7; // eax
  int v8; // ecx
  unsigned __int16 v9; // ax
  int v10; // ebx
  int v11; // ebp
  int v12; // ebp
  signed int v14; // ebx
  int i; // ecx
  int v16; // ebx
  unsigned int v17; // eax
  _DWORD *v18; // eax
  int v19; // edx
  int v20; // eax
  int v21; // ecx
  int v22; // eax
  int v23; // [esp+0h] [ebp-34h]
  int v24; // [esp+4h] [ebp-30h]
  int v25; // [esp+8h] [ebp-2Ch]
  int v26; // [esp+Ch] [ebp-28h]
  char v27[4]; // [esp+10h] [ebp-24h] BYREF
  __int16 v28; // [esp+14h] [ebp-20h]
  __int16 v29; // [esp+16h] [ebp-1Eh]
  int v30; // [esp+1Ch] [ebp-18h]
  int v31; // [esp+20h] [ebp-14h]
  signed int v32; // [esp+24h] [ebp-10h]

  v2 = *(_DWORD *)(a2 + 84);
  v30 = v2;
  if ( v2 != 0 )
  {
    v3 = 0;
    if ( *(int *)(a2 + 96) > 0 )
    {
      v2 = 0;
      do
      {
        *(_DWORD *)(*(_DWORD *)(a2 + 92) + v2 + 2192) = *(_DWORD *)(*(_DWORD *)(a2 + 92) + v2 + 4);
        v4 = v2 + *(_DWORD *)(a2 + 92);
        if ( *(_DWORD *)(v4 + 4) == 4 )
          *(_DWORD *)(v4 + 4) = 8;
        ++v3;
        v2 += 2196;
      }
      while ( v3 < *(_DWORD *)(a2 + 96) );
    }
    if ( *(_DWORD *)(a2 + 84) != 0 )
    {
      sub_3DA33(a1: v2, a2: *(_DWORD *)a2, a3: 1026, a4: 0, a5: 0);
      *(_DWORD *)(a2 + 84) = 0;
    }
    sub_54567(a1: a2);
    sub_544D5(a1: a2, a2: 0);
    sub_544D5(a1: a2, a2: 1);
  }
  switch ( dword_6A010 | (2 * dword_6A00C) )
  {
    case 0:
      v23 = 0;
      v24 = 1;
      v25 = 2;
      v26 = 3;
      break;
    case 1:
      v23 = 1;
      v24 = 0;
      v25 = 3;
      v26 = 2;
      break;
    case 2:
      v23 = 2;
      v24 = 3;
      v25 = 0;
      v26 = 1;
      break;
    case 3:
      v23 = 3;
      v24 = 2;
      v25 = 1;
      v26 = 0;
      break;
    default:
      break;
  }
  v5 = 0;
  while ( 1 )
  {
    v6 = *(int *)((char *)&v23 + v5);
    if ( *(_BYTE *)(*(_DWORD *)(a2 + 4) + v6) != 0 )
      break;
    v5 += 4;
    if ( v5 >= 16 )
      goto LABEL_19;
  }
  *(_DWORD *)(a2 + 24) = v6;
LABEL_19:
  *(_DWORD *)(a2 + 28) = *(_DWORD *)(*(_DWORD *)(a2 + 4) + 14 * *(_DWORD *)(a2 + 24) + 26);
  if ( dword_69FF4 != 0 )
  {
    if ( (unsigned int)dword_69FF4 <= 1 )
    {
      v7 = *(unsigned __int16 *)(*(_DWORD *)(a2 + 4) + 14 * *(_DWORD *)(a2 + 24) + 18);
    }
    else if ( dword_69FF4 == 2 )
    {
      v7 = *(unsigned __int16 *)(*(_DWORD *)(a2 + 4) + 14 * *(_DWORD *)(a2 + 24) + 20);
    }
    else
    {
      v23 = *(unsigned __int16 *)(14 * *(_DWORD *)(a2 + 24) + *(_DWORD *)(a2 + 4) + 16);
      v24 = *(unsigned __int16 *)(14 * *(_DWORD *)(a2 + 24) + *(_DWORD *)(a2 + 4) + 18);
      v8 = 0;
      v9 = *(_WORD *)(14 * *(_DWORD *)(a2 + 24) + *(_DWORD *)(a2 + 4) + 20);
      v32 = 0x7FFFFFFF;
      v25 = v9;
      v10 = 0;
      do
      {
        if ( (int)abs32(dword_69FF4 - *(int *)((char *)&v23 + v10)) <= v32 )
        {
          v32 = abs32(dword_69FF4 - *(int *)((char *)&v23 + v10));
          a1 = v8;
        }
        ++v8;
        v10 += 4;
      }
      while ( v8 < 3 );
      v7 = *(&v23 + a1);
    }
  }
  else
  {
    v7 = *(unsigned __int16 *)(*(_DWORD *)(a2 + 4) + 14 * *(_DWORD *)(a2 + 24) + 16);
  }
  *(_DWORD *)(a2 + 20) = v7;
  switch ( *(_DWORD *)(a2 + 24) )
  {
    case 0:
      *(_DWORD *)(a2 + 60) = 1;
      *(_DWORD *)(a2 + 64) = 1;
      break;
    case 1:
      *(_DWORD *)(a2 + 60) = 1;
      goto LABEL_35;
    case 2:
      *(_DWORD *)(a2 + 60) = 2;
      *(_DWORD *)(a2 + 64) = 1;
      break;
    case 3:
      *(_DWORD *)(a2 + 60) = 2;
LABEL_35:
      *(_DWORD *)(a2 + 64) = 2;
      break;
    default:
      break;
  }
  *(_DWORD *)(a2 + 16) = *(_DWORD *)(a2 + 60) * dword_69FFC * *(_DWORD *)(a2 + 20) / 1000 * *(_DWORD *)(a2 + 64);
  v11 = 14 * *(_DWORD *)(a2 + 24) + *(_DWORD *)(a2 + 4);
  v31 = *(unsigned __int16 *)(v11 + 22);
  v12 = *(unsigned __int16 *)(v11 + 24);
  if ( dword_6A034 == 0 )
    goto LABEL_41;
  if ( v12 > 2048 )
    v12 = 2048;
  if ( v31 > 2048 )
  {
    strcpy(&byte_69EF0, "Minimum DMA buffer size too large for VDM\n");
    return 0;
  }
  else
  {
LABEL_41:
    v14 = 0x7FFFFFFF;
    for ( i = 8; i <= dword_69FF8 / 2; i *= 2 )
    {
      if ( (int)abs32(i - *(_DWORD *)(a2 + 16)) <= v14 )
      {
        a1 = i;
        v14 = abs32(i - *(_DWORD *)(a2 + 16));
      }
    }
    v16 = v31;
    *(_DWORD *)(a2 + 16) = a1;
    if ( a1 < v16 )
      *(_DWORD *)(a2 + 16) = v16;
    if ( v12 < *(_DWORD *)(a2 + 16) )
      *(_DWORD *)(a2 + 16) = v12;
    v17 = *(_DWORD *)(a2 + 32);
    if ( dword_6A034 != 0 )
      v17 = (((v17 >> 12) + 4095) & 0xFF000) << 12;
    **(_DWORD **)(a2 + 8) = v17;
    *(_DWORD *)(*(_DWORD *)(a2 + 8) + 4) = *(_DWORD *)(a2 + 16) + v17;
    v18 = *(_DWORD **)(a2 + 8);
    *(_DWORD *)(a2 + 44) = (unsigned __int16)*v18 + 16 * HIWORD(*v18);
    v19 = (unsigned __int16)v18[1] + 16 * HIWORD(v18[1]);
    v20 = v30;
    *(_DWORD *)(a2 + 48) = v19;
    if ( v20 != 0 )
    {
      v21 = 0;
      if ( *(int *)(a2 + 96) > 0 )
      {
        v22 = 0;
        do
        {
          *(_DWORD *)(*(_DWORD *)(a2 + 92) + v22 + 4) = *(_DWORD *)(*(_DWORD *)(a2 + 92) + v22 + 2192);
          ++v21;
          v22 += 2196;
        }
        while ( v21 < *(_DWORD *)(a2 + 96) );
      }
      sub_54567(a1: a2);
      sub_544D5(a1: a2, a2: 0);
      sub_544D5(a1: a2, a2: 1);
      if ( *(_DWORD *)(a2 + 84) == 0 )
      {
        v29 = *(_WORD *)(a2 + 24);
        v28 = *(_WORD *)(a2 + 20);
        sub_3DA33(a1: *(_DWORD *)a2, a2: *(_DWORD *)a2, a3: 1025, a4: (int)v27, a5: 0);
        *(_DWORD *)(a2 + 84) = 1;
      }
    }
    return 1;
  }
}
