// sub_34190  @0x34190-0x34287
// Hex-Rays decompilation, verbatim.
int __cdecl sub_34190(int a1)
{
  int result; // eax
  int v2; // eax
  int v3; // [esp+0h] [ebp-8h]

  v3 = 0;
  result = sub_322E0(a1, a2: 1);
  while ( v3 != -1 )
  {
    v2 = sub_322E0(a1, a2: 0);
    result = sub_33440(a1: v2);
    v3 = result;
    if ( result != -1 )
    {
      if ( sub_25210(a1: result) != 0 )
      {
        sub_322E0(a1, a2: 1);
        memmove(a1: 655360, a2: a1, a3: 64000);
        result = sub_25D70(a1: v3);
      }
      else
      {
        sub_322E0(a1, a2: 0);
        dword_64030 = *(unsigned __int8 *)(sub_2CFA0(a1: v3) + 8) + 1;
        result = sub_1FF30(a1: dword_643D0, a2: 507, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
      }
    }
  }
  return result;
}
