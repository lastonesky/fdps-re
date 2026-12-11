// sub_38250  @0x38250-0x38612
// Hex-Rays decompilation, verbatim.
void sub_38250()
{
  int v0; // [esp+0h] [ebp-40h]
  int mm; // [esp+4h] [ebp-3Ch]
  int kk; // [esp+38h] [ebp-8h]
  int v3; // [esp+3Ch] [ebp-4h]
  int i; // [esp+54h] [ebp+14h]
  int j; // [esp+54h] [ebp+14h]
  int k; // [esp+54h] [ebp+14h]
  int m; // [esp+54h] [ebp+14h]
  int n; // [esp+54h] [ebp+14h]
  int ii; // [esp+54h] [ebp+14h]
  int jj; // [esp+54h] [ebp+14h]

  switch ( dword_69CE8 )
  {
    case 1:
      sub_1FF30(a1: dword_60124, a2: 12, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_23800(a1: dword_69CF4, a2: 1, a3: 0);
      break;
    case 3:
      sub_1FF30(a1: dword_60124, a2: 13, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_23800(a1: dword_69CF4, a2: 2, a3: 0);
      break;
    case 5:
      sub_1FF30(a1: dword_60124, a2: 14, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_23800(a1: dword_69CF4, a2: 3, a3: 0);
      dword_69CD0 = 0;
      sub_2D550(a1: 0, a2: 96);
      for ( i = 0; i < 12; ++i )
        sub_2BC40();
      sub_2D550(a1: 432, a2: 96);
      for ( j = 0; j < 12; ++j )
        sub_2BC40();
      dword_69CD0 = 1;
      sub_1FF30(a1: dword_60124, a2: 15, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_23800(a1: dword_69CF4, a2: 5, a3: 0);
      dword_69CD0 = 0;
      sub_2D550(a1: 0, a2: 96);
      for ( k = 0; k < 12; ++k )
        sub_2BC40();
      sub_2D550(a1: 432, a2: 96);
      for ( m = 0; m < 12; ++m )
        sub_2BC40();
      dword_69CD0 = 1;
      sub_1FF30(a1: dword_60124, a2: 16, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      break;
    case 8:
      sub_1FF30(a1: dword_60124, a2: 17, a3: 655360, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_23800(a1: dword_69CF4, a2: 4, a3: 0);
      dword_69CD0 = 0;
      sub_2D550(a1: 0, a2: 96);
      for ( n = 0; n < 12; ++n )
        sub_2BC40();
      sub_2D550(a1: 432, a2: 96);
      for ( ii = 0; ii < 12; ++ii )
        sub_2BC40();
      sub_2D550(a1: 432, a2: 504);
      for ( jj = 0; jj < 12; ++jj )
        sub_2BC40();
      dword_69CD0 = 1;
      break;
    case 9:
      for ( kk = 11; kk <= 11; ++kk )
      {
        v3 = sub_2CFA0(a1: kk);
        *(_BYTE *)(v3 + 52) = *(_BYTE *)(v3 + 52) & 0xF0 | 0xB;
      }
      for ( mm = 12; mm <= 65; ++mm )
      {
        v0 = sub_2CFA0(a1: mm);
        *(_BYTE *)(v0 + 52) &= 0xF0u;
      }
      break;
    default:
      break;
  }
}
