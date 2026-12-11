// sub_39790  @0x39790-0x3981A
// Hex-Rays decompilation, verbatim.
int __cdecl sub_39790(int a1, unsigned __int8 *a2)
{
  int v2; // eax
  _BYTE v4[16]; // [esp+0h] [ebp-20h] BYREF
  int v5; // [esp+10h] [ebp-10h]
  int v6; // [esp+14h] [ebp-Ch]
  int i; // [esp+18h] [ebp-8h]

  v6 = -1;
  v5 = *a2;
  for ( i = 0; i < v5; ++i )
  {
    memcpy(a1: v4, a2: &a2[26 * i + 17], a3: 13);
    v2 = strupr(a1);
    if ( strcmp(a1: v4, a2: v2) == 0 )
      return *(_DWORD *)&a2[26 * i + 30];
  }
  return v6;
}
