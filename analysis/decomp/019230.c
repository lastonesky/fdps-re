// sub_19230  @0x19230-0x192A0
// Hex-Rays decompilation, verbatim.
int __cdecl sub_19230(int a1, int a2, int a3, int a4)
{
  int result; // eax
  int v5; // [esp+0h] [ebp-4h]

  result = 625 * a3;
  v5 = 625 * a3 + dword_64000;
  if ( a4 < 0 )
    a4 = 0;
  if ( a3 < 2 )
  {
    v5 += 125 - a4;
    result = 125 - a4;
    a1 += 125 - a4;
  }
  if ( a4 <= 125 )
    return sub_2F120(a1: v5, a2: 125, a3: a1, a4: a2, a5: a4, a6: 5);
  return result;
}
