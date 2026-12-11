// __scnf  @0x4D04A-0x4D261
// Hex-Rays decompilation, verbatim.
int __cdecl _scnf(int a1, unsigned __int8 *a2, int a3)
{
  int v3; // edi
  int v4; // ebp
  unsigned __int8 *v5; // ebx
  unsigned __int8 *v6; // ecx
  int v7; // ebx
  int v8; // eax
  unsigned __int8 *opt; // eax
  unsigned int v10; // ebx
  int v11; // eax
  int v13; // [esp-4h] [ebp-18h]
  int v14; // [esp+0h] [ebp-14h]

  v3 = a3;
  v4 = 0;
  v14 = 0;
  *(_BYTE *)(a1 + 16) &= ~2u;
  while ( 1 )
  {
    v5 = a2;
    v6 = ++a2;
    v7 = *v5;
    if ( v7 == 0 )
      break;
    if ( (IsTable[(unsigned __int8)(v7 + 1)] & 2) != 0 )
    {
      v4 += scan_white(a1);
    }
    else
    {
      if ( v7 != 37 )
      {
        v8 = (*(int (__cdecl **)(int))a1)(a1);
        if ( v8 != v7 )
          goto LABEL_7;
LABEL_54:
        ++v4;
        goto LABEL_55;
      }
      opt = (unsigned __int8 *)get_opt(a1: v6, a2: a1);
      a2 = opt;
      v10 = *opt;
      if ( *opt != 0 )
        a2 = opt + 1;
      if ( v10 < 0x65 )
      {
        if ( v10 < 0x58 )
        {
          if ( v10 < 0x45 )
          {
            if ( v10 != 37 )
              goto LABEL_55;
            v8 = (*(int (__cdecl **)(int))a1)(a1);
            if ( v8 != 37 )
            {
LABEL_7:
              if ( (*(_BYTE *)(a1 + 16) & 2) == 0 )
                (*(void (__cdecl **)(int, int))(a1 + 4))(a1: v8, a2: a1);
              break;
            }
            goto LABEL_54;
          }
          if ( v10 <= 0x45 || v10 == 71 )
          {
LABEL_44:
            v11 = scan_float(a1, a2: v3);
            goto LABEL_49;
          }
        }
        else
        {
          if ( v10 <= 0x58 )
          {
LABEL_43:
            v11 = scan_int(a1, a2: v3, a3: 16, a4: 1);
            goto LABEL_49;
          }
          if ( v10 >= 0x63 )
          {
            if ( v10 <= 0x63 )
            {
              v11 = scan_char(a1, a2: v3);
              goto LABEL_49;
            }
            v13 = 1;
LABEL_39:
            v11 = scan_int(a1, a2: v3, a3: 10, a4: v13);
            goto LABEL_49;
          }
          if ( v10 == 91 )
          {
            v11 = scan_arb(a1, a2: v3, a3: &a2);
            goto LABEL_49;
          }
        }
      }
      else
      {
        if ( v10 <= 0x67 )
          goto LABEL_44;
        if ( v10 < 0x70 )
        {
          if ( v10 < 0x6E )
          {
            if ( v10 == 105 )
            {
              v11 = scan_int(a1, a2: v3, a3: 0, a4: 1);
              goto LABEL_49;
            }
          }
          else
          {
            if ( v10 > 0x6E )
            {
              v11 = scan_int(a1, a2: v3, a3: 8, a4: 1);
LABEL_49:
              if ( v11 <= 0 )
                break;
              v4 += v11;
              if ( (*(_BYTE *)(a1 + 16) & 1) != 0 )
                ++v14;
              goto LABEL_55;
            }
            report_scan(a1, a2: v3, a3: v4);
          }
        }
        else
        {
          if ( v10 <= 0x70 )
            goto LABEL_43;
          if ( v10 < 0x75 )
          {
            if ( v10 == 115 )
            {
              v11 = scan_string(a1, a2: v3);
              goto LABEL_49;
            }
          }
          else
          {
            if ( v10 <= 0x75 )
            {
              v13 = 0;
              goto LABEL_39;
            }
            if ( v10 == 120 )
              goto LABEL_43;
          }
        }
      }
    }
LABEL_55:
    if ( (*(_BYTE *)(a1 + 16) & 2) != 0 )
    {
      if ( *a2 == 37 )
      {
        ++a2;
        a2 = (unsigned __int8 *)get_opt(a1: a2, a2: a1);
        if ( *a2 == 110 )
          report_scan(a1, a2: v3, a3: v4);
      }
      break;
    }
  }
  if ( v14 != 0 || (*(_BYTE *)(a1 + 16) & 2) == 0 )
    return v14;
  else
    return -1;
}
