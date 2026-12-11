// sub_56608  @0x56608-0x56627
// Hex-Rays decompilation, verbatim.
int __cdecl sub_56608(_BYTE *a1, int a2)
{
  int v3; // ecx
  int v4; // ebx
  int v5; // eax

  v3 = a2 - 4;
  v4 = 0;
  v5 = 0;
  do
  {
    LOBYTE(v5) = *a1++;
    v4 += v5;
    --v3;
  }
  while ( v3 != 0 );
  return v4;
}
