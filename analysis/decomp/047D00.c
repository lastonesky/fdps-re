// sub_47D00  @0x47D00-0x47D4D
// Hex-Rays decompilation, verbatim.
void __cdecl sub_47D00(int a1)
{
  _BYTE v1[4]; // [esp+0h] [ebp-10h] BYREF
  __int16 v2; // [esp+4h] [ebp-Ch]

  if ( *(int *)(a1 + 424) > 0 )
  {
    v2 = *(_WORD *)(a1 + 424);
    sub_3DA33(a1: (int)v1, a2: *(_DWORD *)a1, a3: 1282, a4: (int)v1, a5: 0);
    *(_DWORD *)(a1 + 424) = 0;
    *(_DWORD *)(a1 + 428) = 0;
  }
}
