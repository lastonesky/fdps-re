// sub_32150  @0x32150-0x32239
// Hex-Rays decompilation, verbatim.
int __cdecl sub_32150(int a1, int a2, int *a3)
{
  int v4; // [esp+0h] [ebp-Ch]
  int v5; // [esp+4h] [ebp-8h]

  v5 = 0;
  while ( v5 == 0 )
  {
    sub_309C0();
    v4 = sub_178E0();
    switch ( v4 )
    {
      case 1:
      case 83:
        *a3 = -1;
        v5 = 1;
        break;
      case 57:
      case 28:
        v5 = 1;
        break;
      case 72:
      case 77:
        *a3 = (*a3 + 1) % a2;
        sub_2A1C0(a1: (int)&a1beepWav[1]);
        break;
      case 75:
      case 80:
        *a3 = (a2 + *a3 - 1) % a2;
        sub_2A1C0(a1: (int)&a1beepWav[1]);
        break;
      default:
        break;
    }
    sub_32240(a1, a2, a3: *a3);
  }
  return v5;
}
