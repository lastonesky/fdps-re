// sub_544D5  @0x544D5-0x54567
// Hex-Rays decompilation, verbatim.
int __cdecl sub_544D5(_DWORD *a1, int a2)
{
  int v2; // eax
  int *v3; // esi
  int v4; // ecx
  _BYTE *v5; // edi

  v2 = a1[7] & 0xF;
  if ( a1[6] == 2 || a1[6] == 3 )
    v2 |= 0x10u;
  if ( a1[6] == 1 || a1[6] == 3 )
    v2 |= 0x20u;
  if ( a1[25] != 0 )
    v2 |= 0x40u;
  dword_614F8 = v2;
  v3 = (int *)a1[20];
  v4 = a1[18];
  if ( (a1[7] & 0x20) != 0 )
  {
    dword_614F8 |= 8u;
    v5 = (_BYTE *)(a2 * (a1[4] >> 1) + a1[11]);
  }
  else
  {
    v5 = (_BYTE *)a1[a2 + 11];
  }
  return ((int (__usercall *)@<eax>(int@<ecx>, _BYTE *@<edi>, int *@<esi>))off_525CC[dword_614F8])(
           a1: v4,
           a2: v5,
           a3: v3);
}
