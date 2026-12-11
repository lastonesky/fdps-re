// sub_3C871  @0x3C871-0x3C8DE
// Hex-Rays decompilation, verbatim.
bool __cdecl sub_3C871(unsigned int a1, unsigned int a2)
{
  unsigned int v2; // edx
  unsigned int v3; // eax
  unsigned int v4; // edx
  _DWORD v6[7]; // [esp+0h] [ebp-38h] BYREF
  _BYTE v7[24]; // [esp+1Ch] [ebp-1Ch] BYREF
  int v8; // [esp+34h] [ebp-4h]

  v2 = a1;
  if ( a1 >= a2 )
    v3 = a2;
  else
    v3 = a1;
  if ( a1 < a2 )
    v2 = a2;
  v4 = v2 - v3 + 1;
  v6[0] = 1536;
  v6[1] = HIWORD(v3);
  v6[2] = (unsigned __int16)v3;
  v6[4] = HIWORD(v4);
  v6[5] = (unsigned __int16)v4;
  int386(a1: 49, a2: v6, a3: v7);
  return v8 == 0;
}
