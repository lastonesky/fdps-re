// sub_48930  @0x48930-0x489E0
// Hex-Rays decompilation, verbatim.
void __cdecl sub_48930(int a1, int a2)
{
  int v2; // esi
  int v3; // esi
  _BYTE v4[4]; // [esp+0h] [ebp-18h] BYREF
  __int16 v5; // [esp+4h] [ebp-14h]

  v2 = a1;
  do
  {
    if ( a2 == *(_DWORD *)(v2 + 1300) )
    {
      sub_48410(a1, a2: *(_DWORD *)(v2 + 1300) | 0x80, a3: *(_DWORD *)(v2 + 1428), a4: 0, a5: 0);
      *(_DWORD *)(v2 + 1300) = -1;
    }
    v2 += 4;
  }
  while ( v2 != a1 + 128 );
  v3 = *(_DWORD *)a1;
  if ( *(int *)(*(_DWORD *)a1 + 424) > 0 )
  {
    v5 = *(_WORD *)(v3 + 424);
    sub_3DA33(a1: (int)v4, a2: *(_DWORD *)v3, a3: 1282, a4: (int)v4, a5: 0);
    *(_DWORD *)(v3 + 424) = 0;
    *(_DWORD *)(v3 + 428) = 0;
  }
}
