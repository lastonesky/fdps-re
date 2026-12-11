// __allocfp  @0x4BB87-0x4BC2A
// Hex-Rays decompilation, verbatim.
_DWORD *_allocfp()
{
  int *v0; // esi
  _DWORD *i; // ebx
  int v2; // edi
  int v3; // eax
  int v4; // eax

  v0 = (int *)dword_6A2FC;
  if ( dword_6A2FC != 0 )
  {
    i = *(_DWORD **)(dword_6A2FC + 4);
    v2 = i[3] & 0x4003;
    dword_6A2FC = *(_DWORD *)dword_6A2FC;
    LOWORD(v2) = v2 | 3;
LABEL_11:
    memset(a1: (int)i, a2: (int)i, a3: 0, a4: 26);
    v4 = dword_6A300;
    i[3] = v2;
    v0[1] = (int)i;
    dword_6A300 = (int)v0;
    *v0 = v4;
    return i;
  }
  else
  {
    for ( i = &unk_61150; i < (_DWORD *)&unk_61358; i = (_DWORD *)((char *)i + 26) )
    {
      if ( (i[3] & 3) == 0 )
      {
        v0 = (int *)malloc(a1: 8);
        if ( v0 != nullptr )
        {
          v2 = 3;
          goto LABEL_11;
        }
        goto LABEL_12;
      }
    }
    v2 = 16387;
    v3 = malloc(a1: 34);
    v0 = (int *)v3;
    if ( v3 != 0 )
    {
      i = (_DWORD *)(v3 + 8);
      goto LABEL_11;
    }
LABEL_12:
    _set_errno(a1: 5);
    return nullptr;
  }
}
