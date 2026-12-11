// __LinkUpNewMHeap  @0x43DE0-0x43E54
// Hex-Rays decompilation, verbatim.
int *__cdecl _LinkUpNewMHeap(int *a1)
{
  unsigned int v1; // eax
  unsigned int v2; // ebx
  int v3; // eax

  v1 = dword_60388;
  v2 = 0;
  while ( v1 != 0 && (unsigned int)a1 >= v1 )
  {
    v2 = v1;
    v1 = *(_DWORD *)(v1 + 8);
  }
  a1[1] = v2;
  a1[2] = v1;
  if ( v2 != 0 )
    *(_DWORD *)(v2 + 8) = a1;
  else
    dword_60388 = (int)a1;
  if ( v1 != 0 )
    *(_DWORD *)(v1 + 4) = a1;
  v3 = *a1;
  a1[8] = 0;
  a1[4] = 0;
  a1[6] = 0;
  a1[7] = 0;
  a1[9] = (int)(a1 + 8);
  a1[10] = (int)(a1 + 8);
  v3 -= 44;
  a1[3] = (int)(a1 + 8);
  a1[11] = v3;
  *(int *)((char *)a1 + v3 + 44) = -1;
  return a1 + 11;
}
