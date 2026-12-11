// sub_4ACB0  @0x4ACB0-0x4AD5B
// Hex-Rays decompilation, verbatim.
void __cdecl sub_4ACB0(int a1, int a2, int a3, unsigned int a4, int a5)
{
  _BYTE v5[4]; // [esp+0h] [ebp-18h] BYREF
  __int16 v6; // [esp+4h] [ebp-14h]

  ++*(_DWORD *)(a1 + 20);
  if ( a2 != 0 )
  {
    sub_48410(a1: a2, a2: a3, a3: a4, a4: a5, a5: 0);
  }
  else if ( *(_DWORD *)(a1 + 416) == 0
         || (*(int (__cdecl **)(int, _DWORD, int, unsigned int, int))(a1 + 416))(a1, a2: 0, a3, a4, a5) == 0 )
  {
    sub_47D50(a1, a2: a3, a3: a4, a4: a5);
  }
  if ( *(int *)(a1 + 424) > 0 )
  {
    v6 = *(_WORD *)(a1 + 424);
    sub_3DA33(a1: (int)v5, a2: *(_DWORD *)a1, a3: 1282, a4: (int)v5, a5: 0);
    *(_DWORD *)(a1 + 424) = 0;
    *(_DWORD *)(a1 + 428) = 0;
  }
  --*(_DWORD *)(a1 + 20);
}
