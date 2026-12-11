// sub_37040  @0x37040-0x371A7
// Hex-Rays decompilation, verbatim.
void sub_37040()
{
  int i; // [esp+18h] [ebp-8h]
  int v1; // [esp+1Ch] [ebp-4h]

  switch ( dword_69CE8 )
  {
    case 1:
      sub_1FF30(a1: dword_60124, a2: 12, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      break;
    case 3:
      sub_21620(a1: (int)aIcon71Dat, a2: aIcon71Dat);
      break;
    case 4:
      sub_21620(a1: (int)aIcon72Dat, a2: aIcon72Dat);
      for ( i = 14; i <= 14; ++i )
      {
        v1 = sub_2CFA0(a1: i);
        *(_BYTE *)(v1 + 52) = *(_BYTE *)(v1 + 52) & 0xF0 | 3;
      }
      break;
    case 10:
      sub_23800(a1: dword_69CF4, a2: 2, a3: 0);
      sub_1FF30(a1: dword_60124, a2: 21, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      break;
    case 12:
      sub_23800(a1: dword_69CF4, a2: 3, a3: 0);
      sub_1FF30(a1: dword_60124, a2: 34, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      break;
    default:
      break;
  }
}
