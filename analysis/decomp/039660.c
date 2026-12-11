// sub_39660  @0x39660-0x396CE
// Hex-Rays decompilation, verbatim.
int __cdecl sub_39660(int a1)
{
  int v2; // [esp+0h] [ebp-Ch]
  int v3; // [esp+4h] [ebp-8h] BYREF

  v3 = 0;
  v2 = fopen(a1, a2: aRb_0);
  if ( v2 != 0 )
  {
    fseek(a1: v2, a2: 7, a3: 0);
    fread(a1: &v3, a2: 4, a3: 1, a4: v2);
    fclose(a1: v2);
  }
  return v3;
}
