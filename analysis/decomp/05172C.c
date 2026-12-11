// sub_5172C  @0x5172C-0x5177E
// Hex-Rays decompilation, verbatim.
int __usercall sub_5172C@<eax>(int a1@<ecx>, unsigned __int64 a3@<0:ebx, 4:esi>)
{
  int v2; // edi
  unsigned __int64 v3; // rax
  int v4; // esi
  int v5; // esi
  __int64 v6; // rax
  unsigned int vars0; // [esp+0h] [ebp+0h]
  unsigned int vars4; // [esp+4h] [ebp+4h]
  __int16 vars8; // [esp+8h] [ebp+8h]
  int varsC; // [esp+Ch] [ebp+Ch]

  v2 = a1;
  v3 = *(_QWORD *)a1;
  WORD2(a3) = *(_WORD *)(a1 + 8);
  do
  {
    HIWORD(v4) = __ROL4__(HIDWORD(a3), 16) >> 16;
    LOWORD(v4) = vars8;
    v5 = __ROL4__(v4, 16);
    LODWORD(v6) = sub_5052E(a1: v3, a2: vars4, a3: vars0, a4: v5);
    v2 += 10;
    LODWORD(a3) = *(_DWORD *)v2;
    HIWORD(v5) = __ROL4__(v5, 16) >> 16;
    LOWORD(v5) = *(_WORD *)(v2 + 8);
    HIDWORD(a3) = __ROL4__(v5, 16);
    LODWORD(v3) = sub_5012A(a1: v6, a2: *(_DWORD *)(v2 + 4), a3);
    --varsC;
  }
  while ( varsC != 0 );
  return v3;
}
