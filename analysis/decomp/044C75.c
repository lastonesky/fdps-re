// sub_44C75  @0x44C75-0x44CB2
// Hex-Rays decompilation, verbatim.
unsigned __int8 __cdecl sub_44C75(int a1)
{
  unsigned __int8 result; // al
  unsigned __int16 v2; // dx
  int i; // ecx
  unsigned __int8 v4; // al

  result = MEMORY[0x463];
  v2 = MEMORY[0x463] + 6;
  for ( i = a1; i != 0; --i )
  {
    do
      v4 = __inbyte(v2);
    while ( (v4 & 8) == 0 );
    do
      result = __inbyte(v2);
    while ( (result & 8) != 0 );
  }
  return result;
}
