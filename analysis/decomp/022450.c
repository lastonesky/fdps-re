// sub_22450  @0x22450-0x224BE
// Hex-Rays decompilation, verbatim.
void __cdecl __spoils<> sub_22450(int a1)
{
  int i; // [esp+0h] [ebp-4h]

  for ( i = 64; i >= 0; i -= 4 )
  {
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: -i, a5: -i, a6: -i);
    j___delay(a1);
  }
}
