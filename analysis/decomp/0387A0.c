// sub_387A0  @0x387A0-0x388CB
// Hex-Rays decompilation, verbatim.
void sub_387A0()
{
  int i; // [esp+18h] [ebp-8h]
  int v1; // [esp+1Ch] [ebp-4h]

  if ( dword_69CE8 <= 5 )
    sub_23800(a1: dword_69CF4, a2: dword_69CE8 + 4, a3: 0);
  switch ( dword_69CE8 )
  {
    case 3:
      sub_1FF30(a1: dword_60124, a2: 21, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_23800(a1: dword_69CF4, a2: 3, a3: 0);
      break;
    case 7:
      sub_1FF30(a1: dword_60124, a2: 22, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_23800(a1: dword_69CF4, a2: 4, a3: 0);
      break;
    case 15:
      for ( i = 32; i <= 32; ++i )
      {
        v1 = sub_2CFA0(a1: i);
        *(_BYTE *)(v1 + 52) = *(_BYTE *)(v1 + 52) & 0xF0 | 0xB;
      }
      break;
    default:
      break;
  }
}
