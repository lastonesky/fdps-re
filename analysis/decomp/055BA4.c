// unknown_libname_1  @0x55BA4-0x55C34
// Hex-Rays decompilation, verbatim.
// Watcom v9-*1.5  32bit DOS runtime
int __fastcall unknown_libname_1(int *a1, int *a2)
{
  int v3; // edx
  int *v4; // ebp
  unsigned int v6; // ecx
  int result; // eax
  unsigned int v8; // ecx
  _BOOL1 v9; // cf
  unsigned __int8 v10; // cl
  int v11; // eax
  int v12; // edx
  int v13; // edx
  int v14; // [esp-4h] [ebp-18h]

  v3 = a1[1];
  v4 = a2;
  *v4 = *a1;
  v4[1] = v3;
  v6 = v3 & 0x7FF00000;
  if ( (v3 & 0x7FF00000) == 0 )
    goto LABEL_4;
  if ( v6 >= 0x43300000 )
  {
    v4 = a1;
LABEL_4:
    v4[1] = 0;
    *v4 = 0;
    return 0;
  }
  v8 = v6 >> 20;
  v9 = (unsigned __int16)v8 < 0x3FFu;
  v10 = v8 + 1;
  if ( v9 )
    goto LABEL_4;
  v14 = v3;
  v11 = 0;
  if ( v10 <= 0x14u )
  {
    v12 = -1048576 >> v10;
  }
  else
  {
    v12 = -1;
    v11 = __CFSHR__(-1048576, 21) << 31 >> (v10 - 21);
  }
  v4[1] &= v12;
  *v4 &= v11;
  result = sub_55C7F(a1: *a1 & ~v11, a2: a1[1] & ~v12);
  if ( v13 != 0 )
    v13 |= v14 & 0x80000000;
  a1[1] = v13;
  *a1 = result;
  return result;
}
