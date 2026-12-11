// __ReAllocDPMIBlock  @0x43CAE-0x43DE0
// Hex-Rays decompilation, verbatim.
__int16 __cdecl _ReAllocDPMIBlock(_DWORD *a1, int a2)
{
  _DWORD *i; // ebx
  __int16 *v3; // eax
  int v4; // esi
  __int16 v5; // dx
  __int16 v6; // di
  __int16 v7; // si
  int v8; // eax
  int v9; // ebx
  _DWORD *v10; // eax
  unsigned int v11; // ebp
  __int16 v12; // si
  unsigned int v13; // edx
  unsigned int v14; // edx
  unsigned int *v15; // eax
  int v16; // ecx
  int v18; // [esp+0h] [ebp-14h]
  unsigned int v19; // [esp+0h] [ebp-14h]

  _FreeDPMIBlocks();
  for ( i = (_DWORD *)dword_60388; ; i = (_DWORD *)i[2] )
  {
    if ( i == nullptr || i > a1 )
      goto LABEL_15;
    if ( i + 11 == a1 && i[6] == 1 )
      break;
  }
  _unlink(a1: (int)i);
  v3 = (__int16 *)(i - 2);
  if ( *(i - 1) != 0 )
  {
LABEL_15:
    LOWORD(v8) = 0;
    return v8;
  }
  v4 = a2 - (*a1 - 4) + *i + 12;
  v18 = v4 + 4095;
  v5 = (v4 + 4095) & 0xF000;
  LOWORD(v18) = v5;
  v6 = *v3;
  v7 = v3[1];
  __asm { int     31h; DPMI Services   ax=func xxxxh }
  v8 = 1 - __CFSHR__(v18, 16);
  if ( (v5 & 0x8000) == 0 )
  {
    LOWORD(v8) = HIWORD(v18);
    v8 <<= 16;
    LOWORD(v8) = v5;
    *(_WORD *)v8 = v6;
    *(_WORD *)(v8 + 2) = v7;
  }
  if ( v8 != 0 )
  {
    v9 = v8 + 8;
    *(_DWORD *)(v8 + 4) = 0;
    *(_DWORD *)(v8 + 8) = v18 - 12;
    v10 = (_DWORD *)_LinkUpNewMHeap(a1: v8 + 8);
    *(_DWORD *)(v9 + 24) = 1;
    v11 = (a2 + 1) & 0xFFFFFFFE;
    v12 = (__int16)v10;
    v19 = *v10 - v11;
    if ( v19 < 0xC )
    {
      *(_BYTE *)v10 |= 1u;
    }
    else
    {
      v13 = (a2 + 1) & 0xFFFFFFFE;
      LOBYTE(v13) = v11 | 1;
      *v10 = v13;
      v14 = v19;
      v15 = (_DWORD *)((char *)v10 + v11);
      LOBYTE(v14) = v19 | 1;
      *v15 = v14;
      v16 = *(_DWORD *)(v9 + 24);
      *(_DWORD *)(v9 + 20) = -1;
      *(_DWORD *)(v9 + 24) = v16 + 1;
      nfree(a1: (unsigned int)(v15 + 1));
    }
    LOWORD(v8) = v12;
  }
  return v8;
}
