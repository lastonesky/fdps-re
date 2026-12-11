// sub_2C9B0  @0x2C9B0-0x2CA60
// Hex-Rays decompilation, verbatim.
int __cdecl sub_2C9B0(int a1, int a2, int a3, int a4)
{
  int result; // eax

  result = a1;
  if ( a1 >= dword_69CE4 )
  {
    result = dword_69CE4 + 312;
    if ( dword_69CE4 + 312 > a1 )
    {
      result = a2;
      if ( a2 >= dword_69CE0 )
      {
        result = dword_69CE0 + 192;
        if ( dword_69CE0 + 192 > a2 )
          return sub_5664B(
                   a1: dword_643C8 + *(_DWORD *)(dword_643C8 + 4 * a3 + 15),
                   a2: a1 + 360 * (a2 - dword_69CE0 + 24) - dword_69CE4 + 24 + a4,
                   a3: 24,
                   a4: 24,
                   a5: 360,
                   a6: 0,
                   a7: 0);
      }
    }
  }
  return result;
}
