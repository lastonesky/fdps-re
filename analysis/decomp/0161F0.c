// sub_161F0  @0x161F0-0x162ED
// Hex-Rays decompilation, verbatim.
int __usercall sub_161F0@<eax>(int a1@<eax>, int a2, _DWORD *a3, int *a4)
{
  int v5; // [esp+0h] [ebp-Ch]
  int v6; // [esp+4h] [ebp-8h]

  v6 = 0;
  while ( v6 == 0 )
  {
    v5 = (unsigned __int8)sub_5652E(a1);
    if ( v5 == 1 || v5 == 83 )
    {
      v6 = -1;
    }
    else if ( v5 == 57 || v5 == 28 )
    {
      v6 = 1;
    }
    else if ( v5 == 72 && *a3 == 0 )
    {
      *a4 = 0;
    }
    else if ( v5 == 80 && a3[3] == 0 )
    {
      *a4 = 3;
    }
    else if ( v5 == 75 && a3[1] == 0 )
    {
      *a4 = 1;
    }
    else if ( v5 == 77 && a3[2] == 0 )
    {
      *a4 = 2;
    }
    sub_2E840();
    sub_15BD0();
    a1 = sub_15850(a1: a2, a2: (int)a3, a3: 24, a4: *a4);
  }
  return v6;
}
