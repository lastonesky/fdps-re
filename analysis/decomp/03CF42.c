// sub_3CF42  @0x3CF42-0x3CFEF
// Hex-Rays decompilation, verbatim.
int __cdecl sub_3CF42(int a1, int a2)
{
  int v2; // eax
  int v3; // edi
  int v5; // ebx
  int v6; // eax
  int v7; // esi

  dword_6037C = 0;
  v2 = sub_3CEED(a1);
  v3 = v2;
  if ( v2 == -1 )
    goto LABEL_2;
  if ( a2 != 0 )
    v5 = a2;
  else
    v5 = off_60380(a1: v2);
  if ( v5 == 0 )
  {
    dword_6037C = 2;
    return 0;
  }
  v6 = open(a1, a2: 512);
  v7 = v6;
  if ( v6 == -1 )
  {
    off_60384(a1: v5);
LABEL_2:
    dword_6037C = 3;
    return 0;
  }
  if ( read(a1: v6, a2: v5, a3: v3) != v3 )
  {
    off_60384(a1: v5);
    dword_6037C = 5;
    return 0;
  }
  close(a1: v7);
  return v5;
}
