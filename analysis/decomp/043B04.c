// __MemFree  @0x43B04-0x43C0F
// Hex-Rays decompilation, verbatim.
unsigned int *__fastcall _MemFree(unsigned int *result, __int16 a2, _DWORD *a3)
{
  unsigned int *v3; // esi
  char *v4; // edi
  int v5; // ebx
  unsigned int *v6; // edi
  unsigned int v7; // eax
  unsigned int v8; // ecx
  int v9; // eax
  unsigned int v10; // edx
  unsigned int v11; // ecx
  unsigned int *v12; // edx
  unsigned int *v13; // edi
  unsigned int *v14; // et0
  _DWORD *v15; // [esp-Ch] [ebp-14h]

  __DS__ = a2;
  if ( result == nullptr )
    return result;
  v3 = result - 1;
  result = (unsigned int *)*MK_FP(a2, result - 1);
  if ( ((unsigned __int8)result & 1) == 0 )
    return result;
  LOBYTE(result) = (unsigned __int8)result & 0xFE;
  v4 = (char *)v3 + (_DWORD)result;
  if ( (*MK_FP(a2, (char *)v3 + (_DWORD)result) & 1) == 0 )
  {
    if ( v4 == (char *)*MK_FP(a2, a3 + 3) )
      *MK_FP(a2, a3 + 3) = v3;
    *MK_FP(a2, v3) = (char *)result + *MK_FP(a2, v4);
    v15 = a3;
    v5 = *MK_FP(a2, v4 + 4);
    v6 = (unsigned int *)*MK_FP(a2, v4 + 8);
    *MK_FP(a2, v5 + 8) = v6;
    *MK_FP(a2, v6 + 1) = v5;
    a3 = v15;
    *MK_FP(a2, v15 + 7) = *MK_FP(a2, v15 + 7) - 1;
    goto LABEL_26;
  }
  *MK_FP(a2, v3) = result;
  v6 = (unsigned int *)*MK_FP(a2, a3 + 3);
  if ( v3 >= v6 )
  {
    v6 = (unsigned int *)*MK_FP(a2, v6 + 2);
    if ( v3 >= v6 )
    {
      v6 = a3 + 8;
      if ( (unsigned int)v3 <= *MK_FP(a2, a3 + 9) )
      {
LABEL_13:
        v7 = *MK_FP(a2, a3 + 6) / (unsigned int)(*MK_FP(a2, a3 + 7) + 1);
        v8 = *MK_FP(a2, a3 + 7);
        if ( v7 >= v8 )
        {
LABEL_20:
          v6 = (unsigned int *)a3[3];
          if ( v3 < v6 )
            v6 = (unsigned int *)a3[10];
          while ( v3 >= v6 )
          {
            v6 = (unsigned int *)v6[2];
            if ( v3 < v6 )
              break;
            v6 = (unsigned int *)v6[2];
            if ( v3 < v6 )
              break;
            v6 = (unsigned int *)v6[2];
          }
        }
        else
        {
          v9 = 2 * v7;
          if ( *MK_FP(a2, a3 + 6) - v8 <= v8 )
            v9 = 0;
          v6 = (unsigned int *)((char *)v3 + *MK_FP(a2, v3));
          while ( 1 )
          {
            v10 = *v6;
            if ( (*v6 & 1) == 0 )
              break;
            if ( v10 != -1 )
            {
              LOBYTE(v10) = v10 & 0xFE;
              v6 = (unsigned int *)((char *)v6 + v10);
              if ( --v9 != 0 )
                continue;
            }
            goto LABEL_20;
          }
        }
      }
    }
  }
  else if ( (unsigned int)v3 <= *MK_FP(a2, v6 + 1) )
  {
    v6 = (unsigned int *)*MK_FP(a2, a3 + 10);
    if ( v3 >= v6 )
      goto LABEL_13;
  }
LABEL_26:
  v11 = *v3;
  v14 = v6;
  v13 = (unsigned int *)v6[1];
  v12 = v14;
  result = (unsigned int *)((char *)v13 + *v13);
  if ( result == v3 )
  {
    v11 += *v13;
    *v13 = v11;
    if ( v3 == (unsigned int *)a3[3] )
      a3[3] = v13;
    v3 = v13;
  }
  else
  {
    ++a3[7];
    v3[2] = (unsigned int)v12;
    v3[1] = (unsigned int)v13;
    v13[2] = (unsigned int)v3;
    v12[1] = (unsigned int)v3;
  }
  --a3[6];
  if ( (unsigned int)v3 < a3[3] && v11 > a3[4] )
    a3[4] = v11;
  if ( v11 > a3[5] )
    a3[5] = v11;
  return result;
}
