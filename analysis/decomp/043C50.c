// __FreeDPMIBlocks  @0x43C50-0x43CAE
// Hex-Rays decompilation, verbatim.
char _FreeDPMIBlocks()
{
  int v0; // ebx
  int v2; // esi
  int v3; // edi

  v0 = dword_60388;
  while ( v0 != 0 )
  {
    _EAX = **(_DWORD **)(v0 + 36) + 44;
    if ( _EAX == *(_DWORD *)v0 )
    {
      v2 = v0 - 8;
      v3 = *(_DWORD *)(v0 + 8);
      _unlink(a1: v0);
      v0 = v3;
      if ( *(_DWORD *)(v2 + 4) != 0 )
      {
        _EAX = *(_DWORD *)(v2 + 4);
        BYTE1(_EAX) = 73;
        __asm
        {
          int     21h; DOS - 2+ - FREE MEMORY
          rcl     eax, 1
        }
        LOBYTE(_EAX) = __ROR4__(_EAX, 1);
      }
      else
      {
        LOBYTE(_EAX) = 2;
        __asm { int     31h; DPMI Services   ax=func xxxxh }
      }
    }
    else
    {
      v0 = *(_DWORD *)(v0 + 8);
    }
  }
  return _EAX;
}
