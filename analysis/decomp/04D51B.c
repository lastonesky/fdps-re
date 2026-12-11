// report_scan  @0x4D51B-0x4D586
// Hex-Rays decompilation, verbatim.
int *__cdecl report_scan(int a1, int *a2, int a3)
{
  int *result; // eax
  char v4; // bl
  int v5; // esi
  int v6; // ecx
  int v7; // ebx

  result = a2;
  v4 = *(_BYTE *)(a1 + 16);
  if ( (v4 & 1) != 0 )
  {
    if ( (v4 & 4) != 0 )
    {
      v5 = *a2 + 8;
      *a2 = v5;
      result = *(int **)(v5 - 8);
      __ES__ = *(_WORD *)(v5 - 8 + 4);
    }
    else if ( (v4 & 8) != 0 )
    {
      v6 = *a2 + 4;
      *a2 = v6;
      __ES__ = __DS__;
      result = *(int **)(v6 - 4);
    }
    else
    {
      v7 = *a2 + 4;
      *a2 = v7;
      __ES__ = __DS__;
      result = *(int **)(v7 - 4);
    }
    if ( (*(_BYTE *)(a1 + 16) & 0x10) != 0 )
      *(_WORD *)result = a3;
    else
      *result = a3;
  }
  return result;
}
