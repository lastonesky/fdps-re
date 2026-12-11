// sub_47E70  @0x47E70-0x47F35
// Hex-Rays decompilation, verbatim.
void __cdecl sub_47E70(int a1, char *a2, unsigned int a3)
{
  unsigned int v3; // eax
  int v4; // ebp
  _BYTE v5[4]; // [esp+0h] [ebp-24h] BYREF
  __int16 v6; // [esp+4h] [ebp-20h]
  _BYTE v7[4]; // [esp+Ch] [ebp-18h] BYREF
  __int16 v8; // [esp+10h] [ebp-14h]

  if ( *(int *)(a1 + 424) > 0 )
  {
    v8 = *(_WORD *)(a1 + 424);
    sub_3DA33(a1: (int)v7, a2: *(_DWORD *)a1, a3: 1282, a4: (int)v7, a5: 0);
    *(_DWORD *)(a1 + 424) = 0;
    *(_DWORD *)(a1 + 428) = 0;
  }
  if ( a3 <= 0x200 )
    v3 = a3;
  else
    v3 = 512;
  memmove(a1: (char *)(*(_DWORD *)(a1 + 8) + 256), a2, a3: v3);
  v4 = *(_DWORD *)(a1 + 424) + 1;
  *(_DWORD *)(a1 + 424) = v4;
  if ( v4 > 0 )
  {
    v6 = *(_WORD *)(a1 + 424);
    sub_3DA33(a1: (int)v5, a2: *(_DWORD *)a1, a3: 1282, a4: (int)v5, a5: 0);
    *(_DWORD *)(a1 + 424) = 0;
    *(_DWORD *)(a1 + 428) = 0;
  }
}
