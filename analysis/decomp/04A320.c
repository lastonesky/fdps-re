// sub_4A320  @0x4A320-0x4A3AE
// Hex-Rays decompilation, verbatim.
void __usercall sub_4A320(int a1@<edx>, int a2@<ebx>, int *a3)
{
  int *v3; // edi
  int v4; // eax
  int v5; // esi
  int v6; // eax
  int i; // esi
  int v8; // [esp+0h] [ebp-10h]

  if ( a3 != nullptr && a3[1] == 8 )
  {
    v3 = a3;
    v4 = *a3;
    v5 = 0;
    v8 = *a3;
    do
    {
      if ( v3[100] >= 64 )
      {
        sub_41C25(a1: v4, a2: a1, a3: a2, a4: v8, a5: v8);
        v4 = v6 - 1;
        if ( v4 == -1 )
          v4 = v5;
        v3[36] = v4;
      }
      ++v5;
      ++v3;
    }
    while ( v5 < 16 );
    for ( i = 0; i < 16; ++i )
      sub_489E0(a1: (int)a3, a2: i);
    a3[1] = 4;
  }
}
