// __CHP  @0x3D25C-0x3D279
// Hex-Rays decompilation, verbatim.
void __cdecl _CHP()
{
  __int16 v0; // [esp+0h] [ebp-8h]
  __int16 v1; // [esp+4h] [ebp-4h]

  __asm { fstcw   word ptr [esp+4+var_4] }
  LOBYTE(v0) = v1;
  HIBYTE(v0) = 31;
  __asm
  {
    fldcw   word ptr [esp]
    frndint
    fldcw   word ptr [esp+8+var_4]
  }
}
