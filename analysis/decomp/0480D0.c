// sub_480D0  @0x480D0-0x48248
// Hex-Rays decompilation, verbatim.
int __cdecl sub_480D0(int a1, char a2, unsigned int a3)
{
  int v3; // ebx
  unsigned int v4; // ecx
  _DWORD *v5; // edx

  v3 = a2 & 0xF;
  v4 = a2 & 0xF0;
  v5 = (_DWORD *)(a1 + 4 * v3);
  if ( v4 >= 0xC0 )
  {
    if ( v4 <= 0xC0 )
      return *v5;
    if ( v4 == 224 )
      return v5[16] | (v5[32] << 7);
    return -1;
  }
  if ( v4 != 176 )
    return -1;
  if ( a3 < 0x5B )
  {
    if ( a3 < 7 )
    {
      if ( a3 == 0 )
        return -1;
      if ( a3 <= 1 )
      {
        return *(_DWORD *)(a1 + 4 * v3 + 576);
      }
      else if ( a3 == 6 )
      {
        return *(_DWORD *)(a1 + 4 * v3 + 1024);
      }
      else
      {
        return -1;
      }
    }
    else if ( a3 <= 7 )
    {
      return *(_DWORD *)(a1 + 4 * v3 + 640);
    }
    else if ( a3 < 0xB )
    {
      if ( a3 == 10 )
        return *(_DWORD *)(a1 + 4 * v3 + 704);
      else
        return -1;
    }
    else if ( a3 <= 0xB )
    {
      return *(_DWORD *)(a1 + 4 * v3 + 768);
    }
    else if ( a3 == 64 )
    {
      return v5[208];
    }
    else
    {
      return -1;
    }
  }
  else if ( a3 <= 0x5B )
  {
    return v5[224];
  }
  else if ( a3 < 0x70 )
  {
    if ( a3 < 0x6E )
    {
      if ( a3 == 93 )
        return v5[240];
      else
        return -1;
    }
    else if ( a3 <= 0x6E )
    {
      return v5[48];
    }
    else
    {
      return v5[64];
    }
  }
  else if ( a3 <= 0x70 )
  {
    return v5[80];
  }
  else if ( a3 < 0x73 )
  {
    if ( a3 == 114 )
      return v5[96];
    else
      return -1;
  }
  else if ( a3 <= 0x73 )
  {
    return v5[112];
  }
  else if ( a3 == 119 )
  {
    return v5[128];
  }
  else
  {
    return -1;
  }
}
