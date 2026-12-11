// sub_3B8ED  @0x3B8ED-0x3B9AF
// Hex-Rays decompilation, verbatim.
int sub_3B8ED()
{
  int result; // eax

  memset(a1: &word_69DF0, a2: 0, a3: 12);
  memset(a1: &unk_69E22, a2: 0, a3: 50);
  dword_69E3E = 5392;
  dword_69E3A = (unsigned __int8)byte_69DFE;
  dword_69E32 = 0;
  word_69E44 = word_69E54;
  word_69DC8 = 768;
  word_69DCC = 47;
  word_69DD0 = 0;
  word_69DF0 = __DS__;
  dword_69DDC = (int)&unk_69E22;
  result = int386x(a1: 49, a2: &word_69DC8, a3: &dword_69DAC, a4: &word_69DF0);
  if ( dword_69DC4 != 0 )
    return printf(a1: "DEVICE REQUEST FAILED!!!\n");
  return result;
}
