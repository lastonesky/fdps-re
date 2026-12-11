// sub_4A460  @0x4A460-0x4A4E0
// Hex-Rays decompilation, verbatim.
int __cdecl sub_4A460(_DWORD *a1, int a2, int a3)
{
  int v3; // ecx
  int result; // eax
  signed int v5; // ecx

  if ( a1 != nullptr )
  {
    ++*(_DWORD *)(*a1 + 20);
    a1[14] = a2;
    v3 = a1[14];
    if ( a1[13] == v3 )
    {
      result = *a1;
      --*(_DWORD *)(*a1 + 20);
    }
    else
    {
      if ( a3 != 0 )
      {
        v5 = abs32(a1[13] - v3);
        a1[15] = 0;
        a1[16] = 1000 * a3 / v5;
      }
      else
      {
        a1[13] = v3;
      }
      sub_48CC0((int)a1);
      result = *a1;
      --*(_DWORD *)(*a1 + 20);
    }
  }
  return result;
}
