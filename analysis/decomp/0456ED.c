// sub_456ED  @0x456ED-0x45763
// Hex-Rays decompilation, verbatim.
const char *__cdecl sub_456ED(int a1)
{
  const char *result; // eax
  int v2; // eax
  int v3; // eax

  result = (const char *)(16 * HIWORD(*(_DWORD *)(*(_DWORD *)(a1 + 12) + 18))
                        + (unsigned __int16)*(_DWORD *)(*(_DWORD *)(a1 + 12) + 18));
  if ( result != nullptr )
  {
    result = (const char *)getenv(a1: result);
    if ( result != nullptr )
    {
      v2 = strncpy(a1: *(_DWORD *)(a1 + 12) + 58, a2: result, a3: 128);
      sub_3DA33(a1: v2, a2: a1, a3: 771, a4: 0, a5: 0);
      if ( v3 == -1 )
      {
        return nullptr;
      }
      else
      {
        qmemcpy(unk_6A054, (const void *)(*(_DWORD *)(a1 + 12) + 22), sizeof(unk_6A054));
        return (const char *)&unk_6A054;
      }
    }
  }
  return result;
}
