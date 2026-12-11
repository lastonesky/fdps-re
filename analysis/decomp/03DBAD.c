// sub_3DBAD  @0x3DBAD-0x3DF06
// Hex-Rays decompilation, verbatim.
int __usercall sub_3DBAD@<eax>(int a1@<eax>, int a2, const char *a3)
{
  int v3; // edx
  int v5; // eax
  int v6; // edi
  unsigned int i; // ebx
  unsigned int j; // ebx
  unsigned int k; // ebx
  unsigned int m; // ebx
  unsigned int n; // ebx
  unsigned int ii; // ebx
  unsigned int jj; // ebx
  unsigned int kk; // ebx
  unsigned int mm; // ebx
  unsigned int nn; // ebx
  unsigned int i1; // ebx
  unsigned int i2; // ebx
  unsigned int i3; // ebx
  unsigned int i4; // ebx

  v3 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v3 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_API_read_INI(0x%X,%s)\n", a2, a3);
  v5 = sub_450F4(a1: a2, a2: a3);
  v6 = v5;
  if ( v5 != 0 )
  {
    if ( dword_69E80 != 0 && (dword_69E6C == 1 || dword_69E84 != 0) && sub_44CB2(a1: v5) == 0 )
    {
      for ( i = 0; i < 0xE; ++i )
        fprintf(a1: dword_69E7C, a2: " ");
      for ( j = 1; j < dword_69E6C; ++j )
        fprintf(a1: dword_69E7C, a2: &unk_62279);
      fprintf(a1: dword_69E7C, a2: "Driver = %s\n", (const char *)(a2 + 128));
      for ( k = 0; k < 0xE; ++k )
        fprintf(a1: dword_69E7C, a2: " ");
      for ( m = 1; m < dword_69E6C; ++m )
        fprintf(a1: dword_69E7C, a2: &unk_62279);
      fprintf(a1: dword_69E7C, a2: "Device = %s\n", (const char *)a2);
      for ( n = 0; n < 0xE; ++n )
        fprintf(a1: dword_69E7C, a2: " ");
      for ( ii = 1; ii < dword_69E6C; ++ii )
        fprintf(a1: dword_69E7C, a2: &unk_62279);
      fprintf(a1: dword_69E7C, a2: "IO     = %X\n", *(__int16 *)(a2 + 256));
      for ( jj = 0; jj < 0xE; ++jj )
        fprintf(a1: dword_69E7C, a2: " ");
      for ( kk = 1; kk < dword_69E6C; ++kk )
        fprintf(a1: dword_69E7C, a2: &unk_62279);
      fprintf(a1: dword_69E7C, a2: "IRQ    = %d\n", *(__int16 *)(a2 + 258));
      for ( mm = 0; mm < 0xE; ++mm )
        fprintf(a1: dword_69E7C, a2: " ");
      for ( nn = 1; nn < dword_69E6C; ++nn )
        fprintf(a1: dword_69E7C, a2: &unk_62279);
      fprintf(a1: dword_69E7C, a2: "DMA_8  = %d\n", *(__int16 *)(a2 + 260));
      for ( i1 = 0; i1 < 0xE; ++i1 )
        fprintf(a1: dword_69E7C, a2: " ");
      for ( i2 = 1; i2 < dword_69E6C; ++i2 )
        fprintf(a1: dword_69E7C, a2: &unk_62279);
      fprintf(a1: dword_69E7C, a2: "DMA_16 = %d\n", *(__int16 *)(a2 + 262));
    }
  }
  else if ( dword_69E80 != 0 && (dword_69E6C == 1 || dword_69E84 != 0) && sub_44CB2(a1: 0) == 0 )
  {
    for ( i3 = 0; i3 < 0xE; ++i3 )
      fprintf(a1: dword_69E7C, a2: " ");
    for ( i4 = 1; i4 < dword_69E6C; ++i4 )
      fprintf(a1: dword_69E7C, a2: &unk_62279);
    fprintf(a1: dword_69E7C, a2: "Result = %u\n", 0);
  }
  --dword_69E6C;
  return v6;
}
