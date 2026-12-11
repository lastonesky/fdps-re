// sub_5664B  @0x5664B-0x5677D
// Hex-Rays decompilation, verbatim.
int __cdecl sub_5664B(int a1, int a2, int a3, __int16 a4, int a5, int a6, char a7)
{
  int v7; // edx
  __int16 v8; // bx
  int result; // eax

  word_7002E = a5;
  v7 = a5 - a3;
  word_70024 = a3;
  LOBYTE(v8) = a4;
  word_70022 = a4;
  HIBYTE(v8) = a7;
  result = 0;
  switch ( a7 )
  {
    case 0:
      return sub_5677D(a1: 0, a2: v7, a3: v8, a4: 0);
    case 1:
      return sub_567FD(a1: 0, a2: v7, a3: v8, a4: 0);
    case 2:
      return sub_56895(a1: 0, a2: v7, a3: v8, a4: 0);
    case 3:
      return sub_56927(a1: 0, a2: v7, a3: v8, a4: 0);
    case 4:
      return sub_569CE(a1: 0, a2: v7, a3: v8, a4: 0);
    case 5:
      return sub_56B9A(a1: 0, a2: v7, a3: v8, a4: 0);
    case 6:
      return sub_56E84(a1: 0, a2: v7, a3: v8, a4: 0);
    case 7:
      return sub_572C1(a1: 0, a2: v7, a3: v8, a4: 0);
    case 8:
      return sub_5735D(a1: 0, a2: v7, a3: v8, a4: 0);
    case 9:
      return sub_5738B(a1: 0, a2: v7, a3: v8, a4: 0);
    case 10:
      return sub_57503(a1: 0, a2: v7, a3: v8, a4: 0);
    case 11:
      return sub_57686(a1: 0, a2: v7, a3: v8, a4: 0);
    case 12:
      return sub_577E4(a1: 0, a2: v7, a3: v8, a4: 0);
    default:
      return result;
  }
}
