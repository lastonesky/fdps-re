// sub_12C10  @0x12C10-0x12E41
// Hex-Rays decompilation, verbatim.
int __cdecl sub_12C10(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-1Ch]
  int v4; // [esp+4h] [ebp-18h]
  int v5; // [esp+Ch] [ebp-10h]
  int v6; // [esp+10h] [ebp-Ch]
  __int16 *v7; // [esp+14h] [ebp-8h]

  sub_12230(a1, a2);
  sub_13420(a1, a2);
  sub_13040(a1, a2);
  v5 = sub_2CFA0(a1);
  v6 = sub_2CFA0(a1: dword_63F74);
  v3 = *(_BYTE *)(v5 + 52) & 0x40;
  v4 = *(__int16 *)(v5 + 72) - *(__int16 *)(v6 + 74);
  if ( dword_63F78 >= 6 || dword_63F88 >= 6 || dword_63F8C >= 6 )
  {
    if ( dword_63F78 > dword_63F88 && dword_63F78 > dword_63F8C )
      goto LABEL_15;
    if ( dword_63F78 != dword_63F88 || dword_63F88 <= dword_63F8C )
    {
      if ( dword_63F78 != dword_63F8C || dword_63F8C <= dword_63F88 )
      {
        if ( dword_63F88 <= dword_63F78 || dword_63F88 < dword_63F8C )
        {
          if ( dword_63F8C <= dword_63F78 || dword_63F8C <= dword_63F88 )
            goto LABEL_33;
          goto LABEL_32;
        }
        goto LABEL_18;
      }
      if ( (*(_BYTE *)(v5 + 52) & 0x40) == 0 )
      {
LABEL_32:
        sub_27150(a1, a2);
        goto LABEL_33;
      }
LABEL_15:
      sub_12E50(a1, a2);
LABEL_33:
      dword_69CD0 = 0;
      return 1;
    }
    v7 = (__int16 *)sub_18BC0(a1: dword_63F90);
    if ( dword_63F90 >= 18 )
    {
      if ( v3 != 0 )
        goto LABEL_15;
    }
    else if ( v4 > *v7 )
    {
      goto LABEL_15;
    }
LABEL_18:
    sub_13C90(a1, a2);
    goto LABEL_33;
  }
  return 0;
}
