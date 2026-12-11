// sub_44B9B  @0x44B9B-0x44C75
// Hex-Rays decompilation, verbatim.
int __cdecl sub_44B9B(int a1, __int16 a2, _WORD *a3, _WORD *a4)
{
  __int16 v8; // dx
  __int16 v9; // si
  __int16 v10; // di
  __int16 v11; // cx
  __int16 v12; // dx
  __int16 v13; // si
  __int16 v14; // di
  int v16; // [esp-Ch] [ebp-54h]
  _WORD v17[25]; // [esp+Eh] [ebp-3Ah] BYREF

  sub_3D7B4();
  memset(v17, 0, sizeof(v17));
  _CF = __CFSHR__(50, 2);
  _ZF = 0;
  _SF = 0;
  v17[18] = 0;
  v17[17] = 0;
  __asm { pushfw }
  v17[16] = 0;
  v17[14] = a2;
  if ( a3 != nullptr )
  {
    v8 = a3[3];
    v9 = a3[4];
    v10 = a3[5];
    v17[12] = a3[2];
    v17[10] = v8;
    v17[2] = v9;
    v17[0] = v10;
  }
  v17[8] = *(_WORD *)(*(_DWORD *)(a1 + 8) + 50);
  __asm { int     31h; DPMI Services   ax=func xxxxh }
  if ( a4 != nullptr )
  {
    v11 = v17[12];
    v12 = v17[10];
    v13 = v17[2];
    v14 = v17[0];
    *a4 = v17[14];
    a4[2] = v11;
    a4[3] = v12;
    a4[4] = v13;
    a4[5] = v14;
    a4[1] = v17[8];
  }
  v16 = v17[14];
  sub_3D7B9(a1: v17[14]);
  return v16;
}
