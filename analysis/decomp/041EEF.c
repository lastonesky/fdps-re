// sub_41EEF  @0x41EEF-0x41F88
// Hex-Rays decompilation, verbatim.
void __usercall sub_41EEF(int a1@<eax>, int a2, int a3, int a4, int a5, int a6)
{
  int v6; // edx

  v6 = ++dword_69E6C;
  if ( dword_69E80 != 0 && (v6 == 1 || dword_69E84 != 0) && sub_44CB2(a1) == 0 && sub_3D3E6() != 0 )
    fprintf(a1: dword_69E7C, a2: "AIL_send_channel_voice_message(0x%X,0x%X,0x%X,0x%X,0x%X)\n", a2, a3, a4, a5, a6);
  sub_4ACB0(a1: a2, a2: a3, a3: a4, a4: a5, a5: a6);
  JUMPOUT(0x3D9A2);
}
