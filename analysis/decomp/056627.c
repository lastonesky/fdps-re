// sub_56627  @0x56627-0x5664B
// Hex-Rays decompilation, verbatim.
char __cdecl sub_56627(char *a1, int a2)
{
  char *v2; // esi
  char *v3; // edi
  __int16 v5; // dx
  char v6; // al
  char result; // al

  v2 = a1;
  v3 = a1;
  v5 = 165;
  do
  {
    v6 = *v2++;
    v5 = __ROL2__(v5 - 28652, 3);
    result = v5 ^ v6;
    *v3++ = result;
    --a2;
  }
  while ( a2 != 0 );
  return result;
}
