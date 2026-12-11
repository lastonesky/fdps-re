// sub_24620  @0x24620-0x247F9
// Hex-Rays decompilation, verbatim.
int __cdecl sub_24620(int a1, int *a2)
{
  int v2; // eax
  int v3; // eax
  unsigned int v5; // [esp+0h] [ebp-1Ch]
  int v6; // [esp+4h] [ebp-18h]
  unsigned int v7; // [esp+8h] [ebp-14h]
  int v8; // [esp+Ch] [ebp-10h]
  int v9; // [esp+10h] [ebp-Ch]
  int v10; // [esp+14h] [ebp-8h]

  v8 = 0;
  v2 = sub_2A110(a1: aMiscVfs, a2: &aSLoadkonCel[3]);
  v10 = v2;
  while ( v8 == 0 )
  {
    v5 = (unsigned __int8)sub_5652E(a1: v2);
    if ( v5 < 0x7F )
    {
      switch ( v5 )
      {
        case 0x48u:
        case 0x4Bu:
          *a2 = (*a2 + 2) % 3;
          sub_2A1C0(a1: aBeepWav);
          break;
        case 0x4Du:
        case 0x50u:
          *a2 = (*a2 + 1) % 3;
          sub_2A1C0(a1: aBeepWav);
          break;
        case 1u:
          v8 = -1;
          break;
        default:
          if ( (v5 == 57 || v5 == 28) && (dword_64104 == 0 || dword_640F8[*a2] != 0) )
          {
            v8 = 1;
            sub_2A1C0(a1: &aMorsureWav[3]);
          }
          break;
      }
    }
    v9 = malloc(a1: 64000);
    memmove(a1: v9, a2: a1, a3: 64000);
    v7 = ((unsigned int)dword_69D64 >> 2) & 3;
    if ( v7 == 3 )
      v7 = 1;
    v3 = sub_2D930(a1: v10, a2: v7, a3: v9, a4: 320, a5: 10, a6: 52 * *a2 + 25, a7: 0, a8: 0);
    sub_15BD0(a1: v3);
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    memmove(a1: 655360, a2: v9, a3: 64000);
    while ( v6 == dword_69D64 )
      ;
    v6 = dword_69D64;
    v2 = free(a1: v9);
  }
  free(a1: v10);
  return v8;
}
