// sub_432E0  @0x432E0-0x432F7
// Hex-Rays decompilation, verbatim.
int __fastcall sub_432E0(int result)
{
  if ( dword_60440 != 0 )
    return 1;
  __asm { int     21h; DOS - CHECK STANDARD INPUT STATUS }
  return (char)result;
}
