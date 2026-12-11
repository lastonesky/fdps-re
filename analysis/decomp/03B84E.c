// sub_3B84E  @0x3B84E-0x3B8ED
// Hex-Rays decompilation, verbatim.
int sub_3B84E()
{
  int result; // eax

  memset(a1: &word_69DF0, a2: 0, a3: 12);
  word_69DC8 = 256;
  word_69DCC = 32;
  int386x(a1: 49, a2: &word_69DC8, a3: &dword_69DAC, a4: &word_69DF0);
  word_69E54 = dword_69DAC;
  dword_69DE8 = 16 * (unsigned __int16)dword_69DAC;
  int386x(a1: 49, a2: &word_69DC8, a3: &dword_69DAC, a4: &word_69DF0);
  dword_69DA8 = (unsigned __int16)dword_69DAC << 16;
  result = 16 * (unsigned __int16)dword_69DAC;
  dword_69DA4 = result;
  return result;
}
