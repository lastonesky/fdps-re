// __CMain  @0x4DCBC-0x4DD0D
// Hex-Rays decompilation, verbatim.
void __fastcall __noreturn _CMain(int a1, int a2)
{
  unsigned int v2; // ebx
  void *v3; // esp
  const char ***v4; // eax
  int v5; // eax
  const char **savedregs[2]; // [esp+0h] [ebp+0h] BYREF

  v2 = dword_60438 + 3;
  LOBYTE(v2) = (dword_60438 + 3) & 0xFC;
  if ( v2 >= sub_4E402(a1, a2, a3: v2) )
  {
    v4 = nullptr;
  }
  else
  {
    v3 = alloca(v2);
    v4 = savedregs;
  }
  dword_6043C = (int)v4 + dword_60438;
  sub_54B2C();
  v5 = main(argc: argc, argv: (const char **)argv, envp: savedregs[0]);
  exit(status: v5);
}
