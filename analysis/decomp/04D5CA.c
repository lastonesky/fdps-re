// scan_arb  @0x4D5CA-0x4D6D0
// Hex-Rays decompilation, verbatim.
void __usercall scan_arb(_BYTE *a1@<esi>, int a2, int *a3, _BYTE **a4)
{
  _BYTE *v4; // eax
  _BOOL1 v5; // zf
  char v6; // cl
  int v7; // ebp
  int v8; // esi
  int v9; // ecx
  int v10; // edi
  int i; // ebp
  int v12; // eax
  char v13; // dl
  _BYTE v14[32]; // [esp+0h] [ebp-40h] BYREF
  int v15; // [esp+20h] [ebp-20h]
  bool v16; // [esp+24h] [ebp-1Ch]
  int v17; // [esp+28h] [ebp-18h]

  v4 = *a4;
  v5 = **a4 != 94;
  v16 = **a4 == 94;
  if ( !v5 )
    *a4 = v4 + 1;
  *a4 = makelist(a1: *a4, a2: (int)v14);
  v6 = *(_BYTE *)(a2 + 16);
  if ( (v6 & 1) != 0 )
  {
    if ( (v6 & 4) != 0 )
    {
      v7 = *a3 + 8;
      *a3 = v7;
      a1 = *(_BYTE **)(v7 - 8);
      __ES__ = *(_WORD *)(v7 - 8 + 4);
    }
    else if ( (v6 & 8) != 0 )
    {
      v8 = *a3 + 4;
      *a3 = v8;
      __ES__ = __DS__;
      a1 = *(_BYTE **)(v8 - 4);
    }
    else
    {
      v9 = *a3 + 4;
      *a3 = v9;
      __ES__ = __DS__;
      a1 = *(_BYTE **)(v9 - 4);
    }
  }
  v10 = *(_DWORD *)(a2 + 12);
  for ( i = 0; ; ++i )
  {
    if ( v10 == 0 )
      goto LABEL_16;
    v12 = (*(int (__cdecl **)(int))a2)(a1: a2);
    v13 = *(_BYTE *)(a2 + 16);
    v17 = v12;
    if ( (v13 & 2) != 0 )
      goto LABEL_16;
    v15 = (unsigned __int8)v14[v12 >> 3];
    if ( ((unsigned __int8)(v15 & byte_63738[v12 & 7]) == 0) != v16 )
      break;
    --v10;
    if ( (*(_BYTE *)(a2 + 16) & 1) != 0 )
      *a1++ = v17;
  }
  (*(void (__cdecl **)(int, int))(a2 + 4))(a1: v12, a2);
LABEL_16:
  if ( (*(_BYTE *)(a2 + 16) & 1) != 0 && i > 0 )
    *a1 = 0;
  JUMPOUT(0x4D3FC);
}
