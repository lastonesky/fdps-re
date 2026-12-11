// sub_4AD60  @0x4AD60-0x4ADE6
// Hex-Rays decompilation, verbatim.
int __cdecl sub_4AD60(_DWORD *a1, char *a2)
{
  int v2; // eax
  unsigned int v3; // ebp
  int result; // eax
  char *v5; // [esp+0h] [ebp-14h] BYREF
  char *v6; // [esp+4h] [ebp-10h]

  ++a1[5];
  v5 = a2 + 1;
  v2 = sub_47F40(a1: &v5);
  v6 = a2;
  v3 = v2 + v5 - a2;
  sub_47D00((int)a1);
  if ( v3 > 0x200 )
    v3 = 512;
  memmove(a1: (char *)(a1[2] + 256), a2: v6, a3: v3);
  ++a1[106];
  sub_47D00((int)a1);
  result = a1[5] - 1;
  a1[5] = result;
  return result;
}
