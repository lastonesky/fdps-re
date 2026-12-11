// sub_2F460  @0x2F460-0x2F907
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2F460(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9)
{
  int i; // [esp+0h] [ebp-10h]
  int j; // [esp+0h] [ebp-10h]
  int k; // [esp+0h] [ebp-10h]
  int m; // [esp+0h] [ebp-10h]
  int n; // [esp+0h] [ebp-10h]
  int ii; // [esp+0h] [ebp-10h]
  int jj; // [esp+0h] [ebp-10h]
  int kk; // [esp+0h] [ebp-10h]
  int v18; // [esp+8h] [ebp-8h]
  int v19; // [esp+Ch] [ebp-4h]

  v18 = malloc(a1: a6 * a5);
  v19 = malloc(a1: a6 * a5);
  sub_2F080(a1: a3, a2: a4, a3: v19, a4: a5, a5, a6);
  switch ( a9 )
  {
    case 0:
      for ( i = a7; i < a6; i += a7 )
      {
        sub_2F080(a1: a1 + a2 * (a6 - i), a2, a3, a4, a5, a6: i);
        j___delay(a1: a8);
      }
      break;
    case 1:
      for ( j = a7; j < a6; j += a7 )
      {
        sub_2F080(a1: a1 + a2 * (a6 - j), a2, a3: v18 + a5 * (a6 - j), a4: a5, a5, a6: j);
        sub_2F080(a1: v19 + a5 * j, a2: a5, a3: v18, a4: a5, a5, a6: a6 - j);
        sub_2F080(a1: v18, a2: a5, a3, a4, a5, a6);
        j___delay(a1: a8);
      }
      break;
    case 2:
      for ( k = a7; k < a6; k += a7 )
      {
        sub_2F080(a1, a2, a3: a3 + a4 * (a6 - k), a4, a5, a6: k);
        j___delay(a1: a8);
      }
      break;
    case 3:
      for ( m = a7; m < a6; m += a7 )
      {
        sub_2F080(a1, a2, a3: v18, a4: a5, a5, a6: m);
        sub_2F080(a1: v19, a2: a5, a3: v18 + a5 * m, a4: a5, a5, a6: a6 - m);
        sub_2F080(a1: v18, a2: a5, a3, a4, a5, a6);
        j___delay(a1: a8);
      }
      break;
    case 4:
      for ( n = a7; n < a5; n += a7 )
      {
        sub_2F080(a1: a5 + a1 - n, a2, a3, a4, a5: n, a6);
        j___delay(a1: a8);
      }
      break;
    case 5:
      for ( ii = a7; ii < a5; ii += a7 )
      {
        sub_2F080(a1: a5 - ii + a1, a2, a3: a5 - ii + v18, a4: a5, a5: ii, a6);
        sub_2F080(a1: ii + v19, a2: a5, a3: v18, a4: a5, a5: a5 - ii, a6);
        sub_2F080(a1: v18, a2: a5, a3, a4, a5, a6);
        j___delay(a1: a8);
      }
      break;
    case 6:
      for ( jj = a7; jj < a5; jj += a7 )
      {
        sub_2F080(a1, a2, a3: a6 + a3 - jj, a4, a5: jj, a6);
        j___delay(a1: a8);
      }
      break;
    case 7:
      for ( kk = a7; kk < a5; kk += a7 )
      {
        sub_2F080(a1, a2, a3: v18, a4: a5, a5: kk, a6);
        sub_2F080(a1: v19, a2: a5, a3: kk + v18, a4: a5, a5: a5 - kk, a6);
        sub_2F080(a1: v18, a2: a5, a3, a4, a5, a6);
        j___delay(a1: a8);
      }
      break;
    default:
      break;
  }
  sub_2F080(a1, a2, a3, a4, a5, a6);
  free(a1: v18);
  return free(a1: v19);
}
