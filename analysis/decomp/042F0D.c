// cget_file  @0x42F0D-0x42F5F
// Hex-Rays decompilation, verbatim.
int __cdecl cget_file(int a1)
{
  char **v1; // eax
  char v2; // cl
  int result; // eax
  _DWORD *v4; // eax
  unsigned __int8 *v5; // edx

  v1 = *(char ***)(a1 + 8);
  if ( (int)v1[1] <= 0 || ((_BYTE)v1[3] & 4) != 0 || (v2 = **v1) == 13 || v2 == 26 )
  {
    result = fgetc(a1: *(_DWORD *)(a1 + 8));
  }
  else
  {
    --v1[1];
    v4 = *(_DWORD **)(a1 + 8);
    v5 = (unsigned __int8 *)(*v4)++;
    result = *v5;
  }
  if ( result == -1 )
    *(_BYTE *)(a1 + 16) |= 2u;
  return result;
}
