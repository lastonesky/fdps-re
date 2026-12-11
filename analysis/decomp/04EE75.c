// sub_4EE75  @0x4EE75-0x4EEB5
// Hex-Rays decompilation, verbatim.
char __usercall sub_4EE75@<al>(
        int ebp0@<ebp>,
        __int16 *esi0@<esi>,
        int a1,
        __int16 a2,
        int a3,
        int a4,
        int a5,
        int a6,
        int a7,
        int a8,
        int a9,
        int a10,
        int a11,
        int a12,
        int a13,
        int a14,
        __int16 a15)
{
  __int16 v17; // ax
  __int16 v18; // ax

  v17 = *esi0;
  *(_WORD *)ebp0 = *esi0;
  v18 = v17 & 0x300;
  if ( v18 == 768 )
  {
    *(_DWORD *)(ebp0 + 118) = sub_4E9AC;
  }
  else if ( v18 == 512 )
  {
    *(_DWORD *)(ebp0 + 118) = sub_4EB1C;
  }
  else
  {
    *(_DWORD *)(ebp0 + 118) = sub_4EAE0;
  }
  return sub_4E9AC(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15);
}
