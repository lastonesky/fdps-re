// sub_47F40  @0x47F40-0x47F6D
// Hex-Rays decompilation, verbatim.
int __cdecl sub_47F40(_DWORD *a1)
{
  int v1; // eax
  int v2; // ecx
  char v3; // bl

  v1 = 4;
  v2 = 0;
  do
  {
    v3 = *(_BYTE *)(*a1)++;
    v2 = v3 & 0x7F | (v2 << 7);
    if ( v3 >= 0 )
      break;
    --v1;
  }
  while ( v1 != 0 );
  return v2;
}
