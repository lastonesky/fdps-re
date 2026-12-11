// main  @0x291F0-0x293C4
// Hex-Rays decompilation, verbatim.
int __cdecl main(int argc, const char **argv, const char **envp)
{
  int v3; // eax
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // eax
  _WORD v10[14]; // [esp+4h] [ebp-38h] BYREF
  char v11; // [esp+20h] [ebp-1Ch] BYREF
  int v12; // [esp+34h] [ebp-8h]
  int v13; // [esp+38h] [ebp-4h]

  if ( access(a1: aDiskNo, a2: 0) != 0 )
  {
    printf(a1: "\nCan't found file 'Disk.No' !!!\a\n");
    printf(a1: "Please use install function.\n");
    exit(status: 1);
  }
  v13 = fopen(a1: aDiskNo_0, a2: &unk_61C2C);
  fscanf(a1: v13, a2: "%s", &v11);
  fscanf(a1: v13, a2: "%s", &v11);
  fscanf(a1: v13, a2: "%s", byte_643E8);
  v3 = fclose(a1: v13);
  dword_69D54 = -1;
  v12 = (__int16)sub_3C3A6(a1: v3);
  if ( v12 != 1 )
  {
    printf(a1: "Fatal error: CDROM is not install!!!\a\n");
    printf(a1: "Check your CDROM please!!!\n");
    exit(status: 1);
  }
  v4 = sub_30270(a1: 25);
  sub_29630(a1: v4);
  v10[0] = 19;
  int386(a1: 16, a2: v10, a3: v10);
  dword_69CF0 = 0;
  dword_69CDC = 0;
  byte_643EB = 0;
  dword_69DA0 = 0;
  v5 = sub_2A280();
  while ( byte_643EB == 0 )
  {
    sub_2B870(a1: v5);
    v5 = dword_69DA0;
    if ( dword_69DA0 != 0 )
    {
      if ( (unsigned int)dword_69DA0 <= 1 )
      {
        sub_2A920();
        v5 = sub_2A280();
      }
      else if ( dword_69DA0 == 2 )
      {
        v6 = funcs_29371[dword_69CF4]();
        v5 = sub_30F80(a1: v6);
      }
    }
    dword_69DA0 = 0;
  }
  v7 = sub_29410(a1: v5);
  v8 = sub_30330(a1: v7);
  sub_3C217(a1: v8);
  v10[0] = 3;
  int386(a1: 16, a2: v10, a3: v10);
  return printf(a1: "\nThank you for playing Flame Dragon Plus!! \n\n");
}
