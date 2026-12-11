// parse_time  @0x51CF6-0x51D20
// Hex-Rays decompilation, verbatim.
int __cdecl parse_time(unsigned int a1, _DWORD *a2)
{
  __int64 i; // rax

  for ( i = a1; *(_BYTE *)i >= 0x30u && *(_BYTE *)i <= 0x39u; HIDWORD(i) -= 48 )
  {
    HIDWORD(i) = *(unsigned __int8 *)i + 10 * HIDWORD(i);
    LODWORD(i) = i + 1;
  }
  *a2 = HIDWORD(i);
  return i;
}
