// sub_475F4  @0x475F4-0x47861
// Hex-Rays decompilation, verbatim.
void __cdecl sub_475F4(_DWORD *a1, int a2)
{
  int v2; // ebp
  unsigned __int8 *v3; // edi
  int v4; // eax
  int v5; // eax
  int v6; // eax
  int v7; // eax
  int v8; // ecx
  int v9; // ebx
  unsigned int v10; // ebp
  unsigned __int64 v11; // rax
  int v12; // eax
  int v13; // eax
  int v14; // eax

  v2 = 0;
  while ( v2 == 0 )
  {
    v3 = (unsigned __int8 *)a1[542];
    v4 = *v3;
    switch ( *v3 )
    {
      case 0u:
        sub_47596(a1: v4, a2: (int)a1);
        return;
      case 1u:
        if ( a1[546] == 0 )
          goto LABEL_39;
        v5 = sub_4758C(a1: (_DWORD *)a1[542]);
        sub_3EDDE(a1: (int)(v3 + 6), a2: (int)a1, a3: (int)(v3 + 6), a4: v5 - 2);
        sub_3F096(a1: 0xF4240 / (256 - (unsigned int)v3[4]), a2: (int)a1, a3: 0xF4240 / (256 - (unsigned int)v3[4]));
        v7 = sub_3EE60(a1: v6, a2: (int)a1, a3: 0, a4: 0);
        goto LABEL_8;
      case 4u:
        v8 = a1[545];
        if ( v8 != -1 )
          a1[546] = *((__int16 *)v3 + 2) == v8;
        goto LABEL_39;
      case 6u:
        a1[543] = v3;
        a1[544] = *((unsigned __int16 *)v3 + 2);
        goto LABEL_39;
      case 7u:
        v9 = a1[544];
        if ( v9 == 0xFFFF || (a1[544] = v9 - 1, v9 != 0) )
          v3 = (unsigned __int8 *)a1[543];
        goto LABEL_39;
      case 8u:
        if ( a1[546] == 0 )
          goto LABEL_39;
        if ( v3[7] != 0 )
        {
          sub_3EE60(a1: v4, a2: (int)a1, a3: 2, a4: 0);
          v10 = (unsigned int)sub_10000 - *((unsigned __int16 *)v3 + 2);
          v11 = 128000000;
        }
        else
        {
          sub_3EE60(a1: v4, a2: (int)a1, a3: 0, a4: 0);
          v10 = (unsigned int)sub_10000 - *((unsigned __int16 *)v3 + 2);
          v11 = 256000000;
        }
        sub_3F096(a1: v11 / v10, a2: (int)a1, a3: v11 / v10);
        v3 += sub_4758C(a1: v3) + 4;
        v12 = sub_4758C(a1: v3);
        v7 = sub_3EDDE(a1: (int)(v3 + 6), a2: (int)a1, a3: (int)(v3 + 6), a4: v12 - 2);
LABEL_8:
        if ( a2 != 0 )
          goto LABEL_37;
        goto LABEL_38;
      case 9u:
        if ( a1[546] == 0 )
          goto LABEL_39;
        v13 = sub_4758C(a1: (_DWORD *)a1[542]);
        v14 = sub_3EDDE(a1: (int)(v3 + 16), a2: (int)a1, a3: (int)(v3 + 16), a4: v13 - 12);
        sub_3F096(a1: v14, a2: (int)a1, a3: *((_DWORD *)v3 + 1));
        if ( v3[9] != 1 || *((_WORD *)v3 + 5) != 0 )
        {
          if ( v3[9] != 2 || *((_WORD *)v3 + 5) != 0 )
          {
            if ( v3[9] == 1 && *((_WORD *)v3 + 5) == 4 )
            {
              v7 = sub_3EE60(a1: 4, a2: (int)a1, a3: 1, a4: 1);
            }
            else
            {
              v7 = v3[9];
              if ( v7 == 2 )
              {
                v7 = *((unsigned __int16 *)v3 + 5);
                if ( (unsigned __int16)v7 == 4 )
                  v7 = sub_3EE60(a1: 4, a2: (int)a1, a3: 3, a4: 1);
              }
            }
          }
          else
          {
            v7 = sub_3EE60(a1: 2, a2: (int)a1, a3: 2, a4: 0);
          }
        }
        else
        {
          v7 = sub_3EE60(a1: 1, a2: (int)a1, a3: 0, a4: 0);
        }
        if ( a2 != 0 )
LABEL_37:
          sub_3EEE2(a1: v7, a2: (int)a1);
LABEL_38:
        v2 = 1;
LABEL_39:
        a1[542] = &v3[sub_4758C(a1: v3) + 4];
        break;
      default:
        goto LABEL_39;
    }
  }
}
