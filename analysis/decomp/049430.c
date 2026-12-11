// sub_49430  @0x49430-0x494FE
// Hex-Rays decompilation, verbatim.
void __cdecl sub_49430(int *a1, const void *a2)
{
  int v2; // eax
  _WORD *v3; // ebx
  int i; // eax
  int v5; // eax
  _WORD v6[18]; // [esp+0h] [ebp-24h]

  qmemcpy(v6, a2, 24);
  v2 = *(_DWORD *)(*a1 + 12);
  if ( *(_WORD *)(v2 + 16) != 0 )
  {
    v3 = (_WORD *)(16 * HIWORD(*(_DWORD *)(v2 + 12)) + (unsigned __int16)*(_DWORD *)(v2 + 12));
    if ( v6[0] < 1 )
      v6[0] = *v3;
    if ( v6[1] < 1 )
      v6[1] = *(_WORD *)(16 * HIWORD(*(_DWORD *)(v2 + 12)) + (unsigned __int16)*(_DWORD *)(v2 + 12) + 2);
    if ( v6[2] < 1 )
      v6[2] = *(_WORD *)(16 * HIWORD(*(_DWORD *)(v2 + 12)) + (unsigned __int16)*(_DWORD *)(v2 + 12) + 4);
    if ( v6[3] < 1 )
      v6[3] = *(_WORD *)(16 * HIWORD(*(_DWORD *)(v2 + 12)) + (unsigned __int16)*(_DWORD *)(v2 + 12) + 6);
    for ( i = 0; i != 8; i += 2 )
    {
      if ( *(int *)&v6[i + 4] < 1 )
        *(_DWORD *)&v6[i + 4] = *(_DWORD *)&v3[i + 4];
    }
  }
  v5 = *a1;
  qmemcpy((void *)(*(_DWORD *)(*a1 + 12) + 22), v6, 24);
  sub_3DA33(a1: v5, a2: *a1, a3: 772, a4: 0, a5: 0);
}
