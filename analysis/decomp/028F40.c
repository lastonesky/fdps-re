// sub_28F40  @0x28F40-0x29046
// Hex-Rays decompilation, verbatim.
int __cdecl sub_28F40(int a1, int a2)
{
  int v2; // eax
  int v4; // [esp+0h] [ebp-18h]
  int v5; // [esp+8h] [ebp-10h]
  int v6; // [esp+Ch] [ebp-Ch]
  int v7; // [esp+10h] [ebp-8h]

  v7 = 0;
  v4 = sub_2CFA0(a1: a2);
  switch ( a1 )
  {
    case 17:
      v5 = 39;
      break;
    case 18:
      v5 = 37;
      break;
    case 19:
      v5 = 38;
      break;
    default:
      v5 = a1 + 34;
      a1 = 20;
      break;
  }
  v6 = *(unsigned __int8 *)(sub_18BC0(a1) + 2);
  if ( rand(a1: v6) % 100 < v6 )
  {
    v2 = v5 + v4;
    if ( *(_BYTE *)(v5 + v4) == 0 && (a1 > 19 || (v2 = sub_29050(a1: a2)) == 0) )
    {
      *(_BYTE *)(v5 + v4) = rand(a1: v2) % 2 + 2;
      v7 = 1;
      dword_69CEC += 10 * *(unsigned __int8 *)(v4 + 33);
    }
  }
  return v7;
}
