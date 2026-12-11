// sub_33CF0  @0x33CF0-0x33D63
// Hex-Rays decompilation, verbatim.
void __cdecl __spoils<> sub_33CF0(int a1)
{
  int v1; // [esp+0h] [ebp-4h]

  v1 = 0;
  while ( v1 != -1 )
  {
    sub_322E0(a1, a2: 0);
    v1 = sub_33440();
    sub_322E0(a1, a2: 1);
    if ( v1 != -1 )
    {
      memmove(a1: 655360, a2: a1, a3: 64000);
      sub_16A90(a1: v1);
    }
  }
}
