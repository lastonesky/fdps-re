// _nrealloc  @0x42E11-0x42ED0
// Hex-Rays decompilation, verbatim.
int __cdecl nrealloc(char *a1, unsigned int a2)
{
  unsigned int v3; // ebp
  int v4; // eax
  char *v5; // eax
  void *v6; // [esp+0h] [ebp-14h]

  if ( a1 == nullptr )
    return nmalloc(a1: a2);
  if ( a2 == 0 )
  {
    nfree((unsigned int)a1);
    return 0;
  }
  v3 = nmsize(a1);
  v6 = (void *)nexpand(a1, a2);
  if ( v6 == nullptr )
  {
    if ( byte_6044E == 1 )
    {
      v4 = _ReAllocDPMIBlock(a1: a1 - 4, a2: a2 + 4);
      if ( v4 != 0 )
        return v4 + 4;
    }
    v5 = (char *)nmalloc(a1: a2);
    v6 = v5;
    if ( v5 != nullptr )
    {
      qmemcpy(v5, a1, v3);
      nfree((unsigned int)a1);
    }
    else
    {
      nexpand(a1, a2: v3);
    }
  }
  return (int)v6;
}
