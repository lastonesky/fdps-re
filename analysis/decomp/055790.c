// __Nan_Inf  @0x55790-0x55813
// Hex-Rays decompilation, verbatim.
int __cdecl _Nan_Inf(int a1, int a2, int *a3)
{
  int *v3; // eax
  int v4; // edx

  if ( (HIWORD(a2) & 0x7FF0) != 0x7FF0 )
    return 0;
  v3 = a3;
  if ( a2 < 0 )
  {
    v3 = (int *)((char *)a3 + 1);
    *(_BYTE *)a3 = 45;
  }
  if ( (BYTE2(a2) & 0xF | (unsigned __int16)a2 | HIWORD(a1) | (unsigned __int16)a1) != 0 )
    v4 = dword_636F0;
  else
    v4 = dword_636EC;
  *v3 = v4;
  return 1;
}
