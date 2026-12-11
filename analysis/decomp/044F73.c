// sub_44F73  @0x44F73-0x44FF8
// Hex-Rays decompilation, verbatim.
bool sub_44F73()
{
  bool result; // eax

  if ( dword_61014 == 0 )
  {
    sub_3C871(a1: (unsigned int)sub_44F73, a2: (unsigned int)sub_45896);
    sub_3C903(a1: (unsigned int)&dword_69EB0, a2: 64);
    sub_3C903(a1: (unsigned int)&dword_69FF0, a2: 72);
    sub_3C903(a1: (unsigned int)&byte_69EF0, a2: 256);
    sub_3C903(a1: (unsigned int)&unk_6A038, a2: 24);
    sub_3C903(a1: (unsigned int)&dword_61010, a2: 4);
    result = sub_3C903(a1: (unsigned int)&dword_6A050, a2: 4);
    dword_61014 = 1;
  }
  return result;
}
