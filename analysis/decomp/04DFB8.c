// __int386x_  @0x4DFB8-0x4DFF0
// Hex-Rays decompilation, verbatim.
int __usercall _int386x@<eax>(_DWORD *a1@<edx>, int a2@<ecx>, _WORD *a3@<ebx>, int a4@<edi>, int a5@<esi>)
{
  __int64 v5; // rax
  char v6; // cf

  v5 = sub_4DFF0();
  *a1 = v5;
  a1[1] = a3;
  a1[2] = a2;
  a1[3] = HIDWORD(v5);
  a1[4] = a5;
  a1[5] = a4;
  a1[6] = -v6;
  a3[3] = __DS__;
  *a3 = __ES__;
  return (unsigned __int16)__DS__;
}
