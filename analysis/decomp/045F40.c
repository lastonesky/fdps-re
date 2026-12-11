// sub_45F40  @0x45F40-0x46104
// Hex-Rays decompilation, verbatim.
void __cdecl sub_45F40(int a1)
{
  int v1; // edi
  int v2; // edi
  int v3; // eax
  int v4; // eax
  int *v5; // edi
  int v6; // eax
  int v7; // [esp-10h] [ebp-1Ch]
  int v8; // [esp-4h] [ebp-10h]

  if ( dword_61098 == 0 )
  {
    dword_61098 = 1;
    dword_6A0C0 = a1;
    v1 = sub_3DA20();
    dword_6A0C8 = v1;
    if ( *(_DWORD *)(dword_6A0C0 + 84) != 0 )
    {
      v2 = **(__int16 **)(dword_6A0C0 + 52);
      dword_6A0C4 = v2;
      if ( v2 != -1 && v2 != *(_DWORD *)(dword_6A0C0 + 56) )
      {
        v8 = dword_6A0C0;
        *(_DWORD *)(dword_6A0C0 + 56) = v2;
        sub_54567(a1: v8);
        dword_6A0CC = 0;
        v3 = *(_DWORD *)(dword_6A0C0 + 92);
        dword_6A0BC = *(_DWORD *)(dword_6A0C0 + 96);
        for ( dword_6A0B8 = v3; dword_6A0BC != 0; dword_6A0B8 += 2196 )
        {
          if ( *(_DWORD *)(dword_6A0B8 + 4) == 4 )
          {
            ++dword_6A0CC;
            sub_542D4(a1: dword_6A0B8);
          }
          --dword_6A0BC;
        }
        v4 = dword_6A0C0;
        *(_DWORD *)(dword_6A0C0 + 100) = dword_6A0CC;
        sub_544D5(a1: v4, a2: dword_6A0C4 ^ 1);
        if ( (*(_BYTE *)(dword_6A0C0 + 28) & 0x10) != 0 )
        {
          v7 = *(_DWORD *)dword_6A0C0;
          word_6A0B0 = 0;
          word_6A0B2 = dword_6A0C4 ^ 1;
          sub_3DA33(a1: dword_6A0C0, a2: v7, a3: 1029, a4: (int)&unk_6A0AC, a5: 0);
        }
        v5 = (int *)dword_6A0C0;
        if ( *(_DWORD *)(dword_6A0C0 + 100) != 0 )
        {
          *(_DWORD *)(dword_6A0C0 + 88) = 0;
        }
        else
        {
          v6 = *(_DWORD *)(dword_6A0C0 + 88);
          *(_DWORD *)(dword_6A0C0 + 88) = v6 + 1;
          if ( v6 == 2 && v5[21] != 0 )
          {
            sub_3DA33(a1: 2, a2: *v5, a3: 1026, a4: 0, a5: 0);
            v5[21] = 0;
          }
        }
      }
      sub_3DA25(a1: dword_6A0C8);
      dword_61098 = 0;
    }
    else
    {
      sub_3DA25(a1: v1);
      dword_61098 = 0;
    }
  }
}
