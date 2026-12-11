// __parse_tz  @0x51F3D-0x51FDF
// Hex-Rays decompilation, verbatim.
_BYTE *__cdecl _parse_tz(_BYTE *a1)
{
  _BYTE *v1; // edx
  _BYTE *result; // eax
  _BYTE *v3; // edx
  int v4[3]; // [esp+0h] [ebp-Ch] BYREF

  dword_614AC = 0;
  result = parse_offset(a1, a2: &unk_614B0, a3: &dword_614A4);
  v1 = result;
  BYTE1(result) = *result;
  if ( BYTE1(result) != 0 )
  {
    v4[0] = dword_614A4 - 3600;
    dword_614AC = 1;
    result = parse_offset(a1: v1, a2: &byte_614CF, a3: v4);
    dword_614A8 = dword_614A4 - v4[0];
    v3 = result;
    if ( *result == 44 )
    {
      result = parse_rule(a1: result + 1, a2: dword_6145C);
      v3 = result;
    }
    if ( *v3 == 44 )
      return parse_rule(a1: v3 + 1, a2: dword_61480);
  }
  else
  {
    byte_614CF = 0;
  }
  return result;
}
