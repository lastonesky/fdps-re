// sub_46E30  @0x46E30-0x46E83
// Hex-Rays decompilation, verbatim.
void sub_46E30()
{
  _BYTE v0[128]; // [esp+0h] [ebp-120h] BYREF
  char v1[128]; // [esp+80h] [ebp-A0h] BYREF
  _BYTE v2[32]; // [esp+100h] [ebp-20h] BYREF

  if ( sub_3DBAD(a1: (int)v0, a2: (int)v0, a3: &aWdigIni[1]) != 0 )
    sub_3E8C0(a1: (int)v1, a2: v1, a3: (int)v2);
  else
    strcpy(&byte_69EF0, "Unable to open file DIG.INI\n");
}
