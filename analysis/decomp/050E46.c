// sub_50E46  @0x50E46-0x50EED
// Hex-Rays decompilation, verbatim.
char __usercall sub_50E46@<al>(int a1@<eax>, int a2@<ebp>, int a3@<edi>)
{
  unsigned __int16 v4; // dx
  char v5; // al
  char v6; // dh
  __int16 v7; // ax
  __int16 v8; // ax
  _BOOL1 v9; // zf
  char result; // al
  __int16 v11; // dx

  v4 = *(_WORD *)((char *)&dword_4E5B4[19] + a3 + 2);
  if ( (*(_WORD *)(a2 + 8) & v4) == v4 )
  {
    v5 = 65;
    v6 = 0;
  }
  else
  {
    *(_WORD *)(a2 + 8) &= ~v4;
    v7 = *(_WORD *)(a1 + 8);
    v6 = 2 * __ROL1__(HIBYTE(v7) & 0x80, 1);
    v8 = v7 & 0x7FFF;
    if ( v8 != 0 )
    {
      if ( v8 == 0x7FFF )
      {
        *(_WORD *)(a2 + 8) |= *(_WORD *)((char *)&dword_4E5B4[19] + a3);
        v9 = *(_DWORD *)a1 == 0;
        if ( *(_DWORD *)a1 == 0 )
          v9 = *(_DWORD *)(a1 + 4) == 0x80000000;
        v5 = 1;
        if ( v9 )
          v5 = 5;
      }
      else
      {
        v5 = 4;
        if ( *(char *)(a1 + 7) >= 0 )
        {
          *(_WORD *)(a2 + 8) |= *(_WORD *)((char *)&dword_4E5B4[19] + a3);
          v5 = 68;
        }
      }
    }
    else
    {
      v5 = 68;
      if ( *(_QWORD *)a1 == 0 )
      {
        *(_WORD *)(a2 + 8) |= *(_WORD *)((char *)&dword_4E5B4[18] + a3);
        v5 = 64;
      }
    }
  }
  result = v6 | v5;
  v11 = *(_WORD *)(a2 + 4) & 0xB8FF;
  HIBYTE(v11) |= result;
  *(_WORD *)(a2 + 4) = v11;
  return result;
}
