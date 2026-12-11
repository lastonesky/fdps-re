// sub_177C0  @0x177C0-0x178D1
// Hex-Rays decompilation, verbatim.
void __cdecl __spoils<> sub_177C0(int a1, int a2, int a3)
{
  int v3; // [esp+0h] [ebp-10h] BYREF
  int v4; // [esp+4h] [ebp-Ch]
  int v5; // [esp+8h] [ebp-8h]
  int v6; // [esp+Ch] [ebp-4h]

  if ( dword_60120 != 0 )
    free(a1: dword_60120);
  dword_60120 = 0;
  if ( a3 != -1 )
  {
    v5 = fopen(a1: aFaceCel, a2: &unk_6157C);
    if ( v5 == 0 )
    {
      printf(a1: "File not found: 'FACE.CEL'\n");
      exit(status: 1);
    }
    fseek(a1: v5, a2: 4 * a3 + 15, a3: 0);
    fread(a1: &v3, a2: 1, a3: 8, a4: v5);
    v6 = v4 - v3;
    dword_60120 = malloc(a1: v4 - v3);
    fseek(a1: v5, a2: v3, a3: 0);
    fread(a1: dword_60120, a2: 1, a3: v6, a4: v5);
    fclose(a1: v5);
    sub_5664B(a1: dword_60120, a2: a1, a3: 125, a4: 100, a5: a2, a6: 0, a7: 0);
  }
}
