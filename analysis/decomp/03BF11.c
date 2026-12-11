// sub_3BF11  @0x3BF11-0x3BF87
// Hex-Rays decompilation, verbatim.
int __cdecl sub_3BF11(unsigned __int8 a1)
{
  int v1; // ebx
  int v3; // [esp+0h] [ebp-Ch]
  __int16 v4; // [esp+4h] [ebp-8h]

  sub_3BD15();
  v4 = word_69DFF;
  sub_3BE38(a1);
  v3 = dword_69E01;
  if ( a1 >= (unsigned __int8)byte_69E07 )
  {
    v1 = dword_69E0B;
  }
  else
  {
    sub_3BE38(a1: a1 + 1);
    v1 = dword_69E01;
  }
  sub_3BE38(a1: v4);
  return v1 - v3;
}
