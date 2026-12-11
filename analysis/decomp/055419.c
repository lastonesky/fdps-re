// spawnve  @0x55419-0x55772
// Hex-Rays decompilation, verbatim.
int __usercall spawnve@<eax>(char a1@<dl>, unsigned int a2, const char *a3, int a4, int a5)
{
  int result; // eax
  unsigned int v6; // esi
  int v7; // eax
  unsigned int v8; // ebx
  void *v9; // esp
  const char *v10; // eax
  const char *v11; // ebx
  int v12; // eax
  unsigned int v13; // esi
  int v14; // eax
  void *v15; // esp
  _BYTE *v16; // eax
  int v17; // eax
  char *v18; // esi
  char *v19; // edi
  char *v20; // edi
  char *v21; // eax
  int v22; // eax
  char v23; // [esp-14h] [ebp-4Ah]
  _BYTE v24[108]; // [esp+0h] [ebp-36h] BYREF
  _BYTE *v25; // [esp+6Ch] [ebp+36h] BYREF
  int v26; // [esp+70h] [ebp+3Ah] BYREF
  char *v27; // [esp+74h] [ebp+3Eh] BYREF
  _BYTE *v28; // [esp+78h] [ebp+42h] BYREF
  _BYTE v29[4]; // [esp+7Ch] [ebp+46h] BYREF
  unsigned int v30; // [esp+80h] [ebp+4Ah] BYREF
  _BYTE v31[4]; // [esp+84h] [ebp+4Eh] BYREF
  _BYTE v32[4]; // [esp+88h] [ebp+52h] BYREF
  int v33; // [esp+8Ch] [ebp+56h] BYREF
  unsigned int v34; // [esp+90h] [ebp+5Ah]
  unsigned int v35; // [esp+94h] [ebp+5Eh]
  char *v36; // [esp+98h] [ebp+62h]
  _BYTE *v37; // [esp+9Ch] [ebp+66h]
  int v38; // [esp+A0h] [ebp+6Ah]
  char v39; // [esp+A4h] [ebp+6Eh]

  v39 = 0;
  if ( a2 >= 2 )
  {
    _set_errno(a1: 9);
    return -1;
  }
  result = _cenvarg(a1: a4, a2: a5, a3: &v33, a4: v32, a5: v31, a6: &v30, a7: 0);
  v38 = result;
  if ( result != -1 )
  {
    v6 = strlen(a1: a3) + 154;
    v7 = nmalloc(a1: v6);
    v34 = v7;
    if ( v7 != 0 )
    {
      v11 = (const char *)v7;
    }
    else
    {
      v8 = v6 + 3;
      LOBYTE(v8) = (v6 + 3) & 0xFC;
      if ( v8 >= (unsigned int)sub_4E402() )
      {
        v10 = nullptr;
      }
      else
      {
        v9 = alloca(v8);
        v10 = v24;
      }
      v11 = v10;
      if ( v10 == nullptr )
      {
        free(a1: v33);
        return -1;
      }
    }
    splitpath2(a1: a3, a2: &v11[v6 - 147], a3: &v28, a4: &v27, a5: &v26, a6: &v25);
    off_6144C[0]();
    v12 = nmalloc(a1: v30);
    v35 = v12;
    if ( v12 != 0 )
    {
      v37 = (_BYTE *)v12;
    }
    else
    {
      v13 = v30 + 3;
      LOWORD(v13) = (v30 + 3) & 0xFFFC;
      if ( v13 >= (unsigned int)sub_4E402() )
      {
        v16 = nullptr;
      }
      else
      {
        v14 = v30 + 3;
        LOBYTE(v14) = (v30 + 3) & 0xFC;
        v15 = alloca(v14);
        v16 = v24;
      }
      v37 = v16;
      if ( v16 == nullptr )
      {
        _set_errno(a1: 2);
        v38 = -1;
        _set_doserrno();
LABEL_39:
        nfree(a1: v35);
        nfree(a1: v34);
        free(a1: v33);
        off_61450();
        return v38;
      }
    }
    if ( (unsigned __int8)word_60457 >= 3u && *v28 == 0 && *v27 == 0 )
      v27 = asc_636C4;
    makepath(a1: v11, a2: v28, a3: v27, a4: v26, a5: v25);
    _set_errno(a1: 1);
    if ( *v25 != 0 )
    {
      if ( stricmp(a1: v25, a2: aBat) != 0 )
      {
        _set_errno(a1: 0);
        v17 = x_dospawn(a1: a2, a2: (int)v11, a3: (int)v37, a4: v33, a5: a4);
LABEL_38:
        v38 = v17;
        goto LABEL_39;
      }
      v38 = -1;
      if ( !file_exists(a1: (int)v11) )
        goto LABEL_39;
    }
    else
    {
      v18 = (char *)&v11[strlen(a1: v11)];
      v36 = v18;
      if ( v39 != 0 )
      {
        _set_errno(a1: 1);
      }
      else
      {
        strcpy(v18, ".com");
        _set_errno(a1: 0);
        v38 = x_dospawn(a1: a2, a2: (int)v11, a3: (int)v37, a4: v33, a5: a4);
      }
      if ( *(_DWORD *)sub_545F7() != 1 )
        goto LABEL_39;
      v19 = v36;
      _set_errno(a1: 0);
      strcpy(v19, ".exe");
      v38 = x_dospawn(a1: a2, a2: (int)v11, a3: (int)v37, a4: v33, a5: a4);
      if ( *(_DWORD *)sub_545F7() != 1 )
        goto LABEL_39;
      _set_errno(a1: 0);
      v20 = v36;
      *(_DWORD *)v36 = *(_DWORD *)aBat;
      v20[4] = aBat[4];
      if ( !file_exists(a1: (int)v11) )
        goto LABEL_39;
    }
    free(a1: v33);
    v33 = 0;
    _ccmdline(a1: v11, a2: a4, a3: v37, a4: 1);
    _Slash_C(a1, a2: v29, a3: v39);
    if ( v39 != 0 )
      v21 = aCmd;
    else
      v21 = aCommand;
    v23 = (char)v21;
    v22 = getenv(a1: aComspec);
    v17 = spawnl(a1: a2, a2: v22, a3: v23);
    goto LABEL_38;
  }
  return result;
}
