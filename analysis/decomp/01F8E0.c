// sub_1F8E0  @0x1F8E0-0x1F9FB
// Hex-Rays decompilation, verbatim.
void __cdecl sub_1F8E0(int a1, int a2, int a3)
{
  int v3; // [esp+0h] [ebp-14h]
  int i; // [esp+4h] [ebp-10h]
  int v5; // [esp+8h] [ebp-Ch]
  int j; // [esp+Ch] [ebp-8h]
  char v7; // [esp+10h] [ebp-4h]
  int v8; // [esp+30h] [ebp+1Ch]

  v8 = a3 << 8;
  for ( i = 0; i < 8; ++i )
  {
    v3 = malloc(a1: 86400);
    sub_2BCF0(a1: v3);
    if ( ((i / 2) & 1) != 0 )
      v7 = 3;
    else
      v7 = 0;
    for ( j = 0; j < a1; ++j )
      sub_1EDE0(a1: v3, a2: *(unsigned __int8 *)(j + a2), a3: v8, a4: v7);
    while ( (inp(a1: 986) & 8) == 0 )
      ;
    while ( (inp(a1: 986) & 8) != 0 )
      ;
    sub_2F080(a1: v3 + 8664, a2: 360, a3: 656644, a4: 320, a5: 312, a6: 192);
    while ( v5 == dword_69D64 )
      ;
    v5 = dword_69D64;
    free(a1: v3);
  }
}
