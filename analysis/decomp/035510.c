// sub_35510  @0x35510-0x355C9
// Hex-Rays decompilation, verbatim.
bool __cdecl sub_35510(int a1)
{
  _BYTE v2[192]; // [esp+0h] [ebp-C4h]
  _DWORD savedregs[4]; // [esp+C4h] [ebp+0h] BYREF

  qmemcpy(v2, dword_30E30, sizeof(v2));
  if ( *((unsigned __int8 *)&savedregs[2 * dword_69CF4 - 51] + dword_601C0) != a1 )
  {
    dword_601C0 = LOBYTE(savedregs[2 * dword_69CF4 - 51]) == a1;
    return false;
  }
  return *((_BYTE *)&savedregs[2 * dword_69CF4 - 51] + ++dword_601C0) == 0 || dword_601C0 == 8;
}
