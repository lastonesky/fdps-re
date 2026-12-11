// strtod  @0x551B3-0x5539E
// Hex-Rays decompilation, verbatim.
__int64 __cdecl strtod(unsigned __int8 *a1, _DWORD *a2)
{
  unsigned __int8 *v2; // eax
  unsigned __int8 v3; // dl
  char v4; // bl
  int v5; // edx
  int v6; // esi
  unsigned __int8 v7; // cl
  int v8; // ebx
  int v9; // ebx
  char v10; // bl
  double v11; // rax
  char v13; // [esp-1h] [ebp-3Dh]
  _DWORD v14[7]; // [esp+0h] [ebp-3Ch] BYREF
  double v15; // [esp+1Ch] [ebp-20h] BYREF
  unsigned __int8 *v16; // [esp+24h] [ebp-18h]
  unsigned __int8 *v17; // [esp+28h] [ebp-14h]
  char v18; // [esp+2Ch] [ebp-10h]
  unsigned __int8 v19; // [esp+30h] [ebp-Ch]

  v2 = a1;
  v17 = a1;
  while ( 1 )
  {
    v3 = *v2;
    if ( *v2 != 32 && (v3 < 9u || v3 > 0xDu) )
      break;
    ++v2;
  }
  v18 = 0;
  if ( v3 == 43 )
  {
    ++v2;
  }
  else if ( v3 == 45 )
  {
    ++v2;
    v18 = 1;
  }
  v4 = 48;
  v5 = 0;
  v6 = 0;
  while ( 1 )
  {
    while ( 1 )
    {
      v7 = *v2++;
      if ( v7 != 46 )
        break;
      if ( (v18 & 8) != 0 )
        goto LABEL_23;
      v18 |= 8u;
    }
    if ( v7 < 0x30u || v7 > 0x39u )
      break;
    if ( (v18 & 8) != 0 )
      ++v6;
    v4 |= v7;
    if ( v4 != 48 )
    {
      if ( v5 < 17 )
        *((_BYTE *)v14 + v5) = v7;
      ++v5;
    }
    v18 |= 4u;
  }
LABEL_23:
  v8 = 0;
  if ( (v18 & 4) != 0 )
  {
    if ( v7 != 101 && v7 != 69 && v7 != 100 && v7 != 68 )
    {
      --v2;
LABEL_43:
      v17 = v2;
      goto LABEL_44;
    }
    v16 = v2 - 1;
    v19 = *v2;
    if ( v19 != 43 )
    {
      if ( v19 != 45 )
        goto LABEL_32;
      v18 |= 2u;
    }
    ++v2;
LABEL_32:
    v18 &= ~4u;
    while ( *v2 >= 0x30u && *v2 <= 0x39u )
    {
      if ( v8 < 1000 )
        v8 = *v2 + 10 * v8 - 48;
      ++v2;
      v18 |= 4u;
    }
    if ( (v18 & 2) != 0 )
      v8 = -v8;
    if ( (v18 & 4) == 0 )
      v2 = v16;
    goto LABEL_43;
  }
LABEL_44:
  v9 = v8 - v6;
  if ( v5 > 17 )
  {
    v9 += v5 - 17;
    v5 = 17;
  }
  while ( v5 > 0 && *(&v13 + v5) == 48 )
  {
    ++v9;
    --v5;
  }
  if ( v5 != 0 )
  {
    *((_BYTE *)v14 + v5) = 0;
    unknown_libname_2(a1: v14, a2: &v15, a3: v9);
    if ( v9 <= 308 )
    {
      if ( v9 >= -325 )
      {
        if ( v9 != 0 )
        {
          HIDWORD(v11) = HIDWORD(v15);
          LODWORD(v11) = Scale10V(a1: v15, a2: v9);
          *(double *)&v14[5] = v11;
          v15 = v11;
        }
        if ( (v18 & 1) != 0 )
          v15 = -v15;
      }
      else
      {
        _set_ERANGE();
        v15 = 0.0;
      }
    }
    else
    {
      v10 = v18;
      _set_ERANGE();
      if ( (v10 & 1) != 0 )
        v15 = -dbl_63898;
      else
        v15 = dbl_63898;
    }
  }
  else
  {
    v15 = 0.0;
  }
  if ( a2 != nullptr )
    *a2 = v17;
  return *(_QWORD *)&v15;
}
