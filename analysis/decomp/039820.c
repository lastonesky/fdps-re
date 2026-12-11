// sub_39820  @0x39820-0x3993A
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl sub_39820(int a1)
{
  int v1; // eax
  int v3; // [esp+0h] [ebp-14h]
  int v4; // [esp+4h] [ebp-10h] BYREF
  _DWORD *v5; // [esp+Ch] [ebp-8h]
  __int16 v6; // [esp+10h] [ebp-4h] BYREF

  v5 = nullptr;
  v3 = fopen(a1, a2: aRb_0);
  if ( v3 != 0 )
  {
    fseek(a1: v3, a2: 7, a3: 0);
    fread(a1: &v4, a2: 4, a3: 1, a4: v3);
    fseek(a1: v3, a2: 5, a3: 0);
    fread(a1: &v6, a2: 2, a3: 1, a4: v3);
    v5 = (_DWORD *)malloc(a1: 26 * v4 + 17);
    if ( v5 != nullptr )
    {
      memset(a1: v5, a2: 0, a3: 17);
      *v5 = v4;
      v1 = strlen(a1);
      memcpy(a1: v5 + 1, a2: a1, a3: v1);
      fseek(a1: v3, a2: v6, a3: 0);
      fread(a1: (char *)v5 + 17, a2: 26 * v4, a3: 1, a4: v3);
    }
    if ( v3 != 0 )
      fclose(a1: v3);
  }
  return v5;
}
