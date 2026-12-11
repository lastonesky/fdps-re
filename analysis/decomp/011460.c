// sub_11460  @0x11460-0x118E9
// Hex-Rays decompilation, verbatim.
int __cdecl sub_11460(int a1, int a2, _BYTE *a3, int a4, int a5, char a6)
{
  _BYTE v7[104]; // [esp+Ch] [ebp-A4h]
  int v8; // [esp+74h] [ebp-3Ch]
  int v9; // [esp+78h] [ebp-38h]
  int v10; // [esp+7Ch] [ebp-34h]
  int v11; // [esp+80h] [ebp-30h]
  int v12; // [esp+84h] [ebp-2Ch]
  int v13; // [esp+88h] [ebp-28h]
  int v14; // [esp+8Ch] [ebp-24h]
  int v15; // [esp+90h] [ebp-20h]
  int i; // [esp+94h] [ebp-1Ch]
  unsigned __int8 *v17; // [esp+98h] [ebp-18h]
  int v18; // [esp+9Ch] [ebp-14h]
  int v19; // [esp+A0h] [ebp-10h]
  int v20; // [esp+A4h] [ebp-Ch]
  char v22; // [esp+ACh] [ebp-4h]

  v18 = dword_60144;
  v9 = *(__int16 *)dword_60144;
  v10 = *(__int16 *)(dword_60144 + 2);
  v11 = 2;
  v12 = 2 * v9;
  v18 = dword_60144 + 4;
  if ( a6 == 2 )
  {
    v8 = 255;
    for ( i = 0; i < dword_60150; ++i )
    {
      v17 = (unsigned __int8 *)sub_2CFA0(a1: i);
      if ( a4 == 0 && v17[6] != 0 || a4 != 0 && v17[6] == 0 )
      {
        v7[3] = HIBYTE(i);
        if ( (*(_BYTE *)(sub_2CFA0(a1: i) + 5) & 1) == 0 )
        {
          v19 = v12 * v17[1] + v11 * *v17 + v18;
          v13 = *(unsigned __int8 *)(v19 + 1);
          if ( v13 < v8 )
          {
            v8 = v13;
            v20 = i;
          }
        }
      }
    }
    if ( v8 == 255 )
    {
      return -1;
    }
    else
    {
      v17 = (unsigned __int8 *)sub_2CFA0(a1: v20);
      *a3 = *v17;
      a3[1] = v17[1];
      return v8;
    }
  }
  else
  {
    v8 = 0;
    v20 = 0;
    v13 = *(unsigned __int8 *)(v11 * a4 + v12 * a5 + v18 + 1);
    if ( v13 == 255 )
    {
      return -1;
    }
    else
    {
      do
      {
        v19 = v11 * a4 + v18 + v12 * a5 + 1;
        v15 = v13;
        if ( a6 != 0 )
        {
          if ( a6 == 1 )
          {
            v22 = 4;
            if ( a5 != 0 )
            {
              v14 = *(unsigned __int8 *)(v19 - v12);
              if ( v14 < v15 )
              {
                v15 = v14;
                v22 = 0;
              }
            }
            if ( v9 - 1 > a4 )
            {
              v14 = *(unsigned __int8 *)(v11 + v19);
              if ( v14 <= v15 && (v14 < v15 || v22 != 4 && v8 != 0 && v7[v8 + 3] != 1) )
              {
                v15 = v14;
                v22 = 1;
              }
            }
            if ( v10 - 1 > a5 )
            {
              v14 = *(unsigned __int8 *)(v12 + v19);
              if ( v14 <= v15 && (v14 < v15 || v22 != 4 && v8 != 0 && v7[v8 + 3] != 2) )
              {
                v15 = v14;
                v22 = 2;
              }
            }
            if ( a4 != 0 )
            {
              v14 = *(unsigned __int8 *)(v19 - v11);
              if ( v14 <= v15 && (v14 < v15 || v22 != 4 && v8 != 0 && v7[v8 + 3] != 3) )
                v22 = 3;
            }
          }
        }
        else
        {
          v22 = 4;
          if ( a5 != 0 )
          {
            v14 = *(unsigned __int8 *)(v19 - v12);
            if ( v14 < v15 )
            {
              v15 = v14;
              v22 = 0;
            }
          }
          if ( v9 - 1 > a4 )
          {
            v14 = *(unsigned __int8 *)(v11 + v19);
            if ( v14 < v15 )
            {
              v15 = v14;
              v22 = 1;
            }
          }
          if ( v10 - 1 > a5 )
          {
            v14 = *(unsigned __int8 *)(v12 + v19);
            if ( v14 < v15 )
            {
              v15 = v14;
              v22 = 2;
            }
          }
          if ( a4 != 0 )
          {
            v14 = *(unsigned __int8 *)(v19 - v11);
            if ( v14 < v15 )
              v22 = 3;
          }
        }
        if ( v22 == 2 )
        {
          ++a5;
        }
        else if ( v22 == 3 )
        {
          --a4;
        }
        else if ( v22 != 0 )
        {
          if ( v22 == 1 )
            ++a4;
        }
        else
        {
          --a5;
        }
        if ( a4 == a1 && a5 == a2 )
          v20 = 1;
        if ( v22 != 4 )
          v7[v8++ + 4] = v22;
      }
      while ( v20 == 0 );
      for ( i = 0; i < v8; ++i )
        a3[v8 - 1 - i] = v7[i + 4];
      return v8;
    }
  }
}
