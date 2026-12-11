// sub_465B0  @0x465B0-0x466A9
// Hex-Rays decompilation, verbatim.
void __cdecl sub_465B0(int *a1, const void *a2)
{
  int v2; // eax
  _WORD *v3; // ebx
  int i; // eax
  int v5; // ebx
  _WORD v6[12]; // [esp+0h] [ebp-30h]
  _BYTE v7[6]; // [esp+18h] [ebp-18h] BYREF
  __int16 v8; // [esp+1Eh] [ebp-12h]

  qmemcpy(v6, a2, sizeof(v6));
  v2 = *(_DWORD *)(*a1 + 12);
  if ( *(_WORD *)(v2 + 16) != 0 )
  {
    v3 = (_WORD *)((unsigned __int16)*(_DWORD *)(v2 + 12) + 16 * HIWORD(*(_DWORD *)(v2 + 12)));
    if ( v6[0] < 0 )
      v6[0] = *v3;
    if ( v6[1] < 0 )
      v6[1] = *(_WORD *)((unsigned __int16)*(_DWORD *)(v2 + 12) + 16 * HIWORD(*(_DWORD *)(v2 + 12)) + 2);
    if ( v6[2] < 0 )
      v6[2] = *(_WORD *)((unsigned __int16)*(_DWORD *)(v2 + 12) + 16 * HIWORD(*(_DWORD *)(v2 + 12)) + 4);
    if ( v6[3] < 0 )
      v6[3] = *(_WORD *)((unsigned __int16)*(_DWORD *)(v2 + 12) + 16 * HIWORD(*(_DWORD *)(v2 + 12)) + 6);
    for ( i = 0; i != 8; i += 2 )
    {
      if ( *(int *)&v6[i + 4] < 0 )
        *(_DWORD *)&v6[i + 4] = *(_DWORD *)&v3[i + 4];
    }
  }
  v5 = dword_6A014;
  qmemcpy((void *)(*(_DWORD *)(*a1 + 12) + 22), v6, 24);
  if ( v5 != 0 )
    v8 = 3;
  else
    v8 = 1;
  sub_3DA33(a1: (int)v7, a2: *a1, a3: 772, a4: (int)v7, a5: 0);
}
