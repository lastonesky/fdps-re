// sub_23800  @0x23800-0x23915
// Hex-Rays decompilation, verbatim.
int __cdecl sub_23800(int a1, int a2, char a3)
{
  _BYTE v4[20]; // [esp+0h] [ebp-24h] BYREF
  _DWORD *v5; // [esp+14h] [ebp-10h]
  int v6; // [esp+18h] [ebp-Ch]
  int i; // [esp+1Ch] [ebp-8h]
  int v8; // [esp+20h] [ebp-4h]

  v6 = fopen(a1: &aIconCel[1], a2: &aRb_2[1]);
  v5 = sub_39820(a1: (int)aFieldVfs);
  if ( v5 == nullptr )
  {
    printf(a1: "file not found: '%s'\n", aFieldVfs);
    sub_56510();
  }
  sprintf(a1: v4, a2: "map%02d.cod", a1);
  sub_293D0(a1: v5, a2: v4, a3: &dword_60140);
  for ( i = 0; *(unsigned __int8 *)(dword_6013C + 2) > i; ++i )
  {
    v8 = dword_6013C + 26 * i + 131;
    if ( *(unsigned __int8 *)(dword_6013C + 26 * i + 152) == a2 )
      sub_23280(a1: i, a2: v6, a3);
  }
  fclose(a1: v6);
  free(a1: dword_60140);
  dword_60140 = 0;
  return free(a1: v5);
}
