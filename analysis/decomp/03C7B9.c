// sub_3C7B9  @0x3C7B9-0x3C842
// Hex-Rays decompilation, verbatim.
int __cdecl sub_3C7B9(int a1, _DWORD *a2, _DWORD *a3, _DWORD *a4)
{
  int v4; // esi
  _DWORD v6[7]; // [esp+0h] [ebp-3Ch] BYREF
  _DWORD v7[3]; // [esp+1Ch] [ebp-20h] BYREF
  int v8; // [esp+28h] [ebp-14h]
  int v9; // [esp+34h] [ebp-8h]

  v6[0] = 256;
  v6[1] = a1;
  int386(a1: 49, a2: v6, a3: v7);
  if ( v9 != 0 )
  {
    v4 = 0;
  }
  else
  {
    *a3 = v7[0] << 16;
    *a2 = 16 * LOWORD(v7[0]);
    *a4 = (unsigned __int16)v8;
    v4 = 1;
  }
  if ( v4 != 0 )
    sub_3C871(a1: *a3 >> 12, a2: (*a3 >> 12) + 16 * a1 - 1);
  return v4;
}
