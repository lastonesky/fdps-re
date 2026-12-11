// sub_4540A  @0x4540A-0x4564A
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl sub_4540A(char *a1, unsigned int a2)
{
  _DWORD *result; // eax
  int v3; // ebp
  int v4; // eax
  unsigned int i; // ecx
  int v6; // eax
  int v7; // eax
  int v8; // eax
  int v9; // eax
  int v10; // eax
  int v11; // [esp-4h] [ebp-10h]

  result = (_DWORD *)sub_3C76B(a1: 40);
  v3 = (int)result;
  if ( result == nullptr )
  {
    strcpy(&byte_69EF0, "Insufficient memory for driver descriptor\n");
    return result;
  }
  if ( sub_3C7B9(a1: (a2 + 15) >> 4, a2: result + 2, a3: result, a4: result + 1) == 0 )
  {
    strcpy(&byte_69EF0, "Insufficient low memory\n");
    sub_3C792(a1: v3, a2: 40);
    return nullptr;
  }
  memmove(a1: *(char **)(v3 + 8), a2: a1, a3: a2);
  v4 = *(_DWORD *)(v3 + 8);
  *(_DWORD *)(v3 + 12) = v4;
  if ( strnicmp(a1: v4, a2: aAil3dig, a3: 7) == 0 )
  {
    *(_DWORD *)(v3 + 16) = 0;
  }
  else
  {
    if ( strnicmp(a1: *(_DWORD *)(v3 + 12), a2: aAil3mdi, a3: 7) != 0 )
    {
      strcpy(&byte_69EF0, "Invalid driver type\n");
      sub_3C842(a1: *(_DWORD *)(v3 + 8), a2: *(_DWORD *)v3, a3: *(_DWORD *)(v3 + 4));
LABEL_9:
      sub_3C792(a1: v3, a2: 40);
      return nullptr;
    }
    *(_DWORD *)(v3 + 16) = 1;
  }
  for ( i = 0; i < 0x10; ++i )
  {
    if ( dword_69EB0[i] == 0 )
    {
      dword_69EB0[i] = v3;
      *(_WORD *)(*(_DWORD *)(v3 + 12) + 50) = i;
      break;
    }
  }
  if ( i == 16 )
  {
    strcpy(&byte_69EF0, "Out of driver handles\n");
    sub_3C842(a1: *(_DWORD *)(v3 + 8), a2: *(_DWORD *)v3, a3: *(_DWORD *)(v3 + 4));
    goto LABEL_9;
  }
  v6 = *(_DWORD *)(v3 + 12);
  *(_WORD *)(v6 + 48) = 0;
  *(_DWORD *)(v3 + 20) = 0;
  *(_DWORD *)(v3 + 24) = -1;
  sub_3D7BE(a1: v6, a2: 102);
  *(_DWORD *)(*(_DWORD *)(v3 + 12) + 54) = v7;
  v11 = *(_DWORD *)v3 + *(unsigned __int16 *)(*(_DWORD *)(v3 + 12) + 52);
  sub_3D8A9(a1: v11, a2: 102, a3: v11);
  *(_DWORD *)(v3 + 32) = 0;
  *(_DWORD *)(v3 + 36) = 0;
  sub_3DA33(a1: v8, a2: v3, a3: 768, a4: 0, a5: 0);
  v9 = *(_DWORD *)(v3 + 12);
  if ( *(__int16 *)(v9 + 46) > 0 )
  {
    sub_3DF06(a1: v9, a2: (int)sub_44FF8);
    *(_DWORD *)(v3 + 28) = v10;
    if ( v10 == -1 )
    {
      strcpy(&byte_69EF0, "Out of timer handles\n");
      sub_3D8A9(a1: *(_DWORD *)(v3 + 12), a2: 102, a3: *(_DWORD *)(*(_DWORD *)(v3 + 12) + 54));
      sub_3C842(a1: *(_DWORD *)(v3 + 8), a2: *(_DWORD *)v3, a3: *(_DWORD *)(v3 + 4));
      goto LABEL_9;
    }
    sub_3DFF1(a1: v10, a2: v10, a3: v3);
    sub_3E15A(
      a1: *(__int16 *)(*(_DWORD *)(v3 + 12) + 46),
      a2: *(_DWORD *)(v3 + 28),
      a3: *(__int16 *)(*(_DWORD *)(v3 + 12) + 46));
    sub_3E323(a1: *(_DWORD *)(v3 + 28), a2: *(_DWORD *)(v3 + 28));
  }
  else
  {
    *(_DWORD *)(v3 + 28) = -1;
  }
  return (_DWORD *)v3;
}
