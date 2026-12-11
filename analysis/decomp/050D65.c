// sub_50D65  @0x50D65-0x50DCB
// Hex-Rays decompilation, verbatim.
int __usercall sub_50D65@<eax>(int a1@<eax>, int a2@<edx>, int a3@<edi>)
{
  __int16 v4; // si
  __int64 v5; // rax
  int v6; // [esp-1Ch] [ebp-1Ch]

  if ( *(_WORD *)(a1 + 8) == 0 && *(_DWORD *)(a1 + 4) == 0 && *(_DWORD *)a1 == 0 )
    return 0;
  if ( *(_WORD *)(a2 + 8) != 0 || *(_DWORD *)(a2 + 4) != 0 || *(_DWORD *)a2 != 0 )
  {
    v4 = *(_WORD *)(a1 + 8);
    LOWORD(a3) = *(_WORD *)(a2 + 8);
    v5 = sub_50DCB(a1);
    *(_QWORD *)v6 = v5;
    *(_WORD *)(v6 + 8) = v4;
    return a3;
  }
  else
  {
    *(_DWORD *)a1 = 0;
    *(_DWORD *)(a1 + 4) = 0;
    *(_WORD *)(a1 + 8) = 0;
    return 0;
  }
}
