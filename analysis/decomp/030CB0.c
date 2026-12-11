// sub_30CB0  @0x30CB0-0x30DA7
// Hex-Rays decompilation, verbatim.
int __cdecl sub_30CB0(const char *a1)
{
  int v1; // eax
  int i; // eax
  int v3; // eax
  int v4; // eax
  _BYTE v6[20]; // [esp+0h] [ebp-3Ch] BYREF
  _BYTE v7[20]; // [esp+14h] [ebp-28h] BYREF
  _BYTE v8[20]; // [esp+28h] [ebp-14h] BYREF

  v1 = sub_3D622();
  for ( i = sub_56588(a1: v1); ; i = getch(a1: v3) )
  {
    v3 = sub_432E0(a1: i);
    if ( v3 == 0 )
      break;
  }
  sub_3C217();
  sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: -64, a5: -64, a6: -64);
  sprintf(a1: v6, a2: "%s\\fd.exe", byte_643E8);
  sprintf(a1: v7, a2: "%s\\%s.Vid", byte_643E8, a1);
  sprintf(a1: v8, a2: "%s\\%s.Aud", byte_643E8, a1);
  spawnlp(a1: 0, a2: v6, v6, v7, v8, 0);
  memset(a1: 655360, a2: 0, a3: 64000);
  v4 = sub_22F10(a1: (unsigned __int8 *)dword_643CC, a2: 0, a3: 255, a4: 0, a5: 0, a6: 0);
  sub_56560(a1: v4);
  return sub_30270(a1: 25);
}
