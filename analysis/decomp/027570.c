// sub_27570  @0x27570-0x2762B
// Hex-Rays decompilation, verbatim.
int __cdecl sub_27570(int a1, int a2)
{
  int v3; // [esp+0h] [ebp-1Ch]
  int v4; // [esp+4h] [ebp-18h]
  int v5; // [esp+4h] [ebp-18h]
  int v6; // [esp+8h] [ebp-14h]
  int v7; // [esp+Ch] [ebp-10h]
  int v8; // [esp+10h] [ebp-Ch]

  v3 = sub_2CFA0(a1);
  v4 = *(unsigned __int16 *)(v3 + 68);
  v6 = *(unsigned __int16 *)(v3 + 70);
  v7 = 9 * a2 / 10;
  v8 = a2 * (rand(a1: v7) % 100) / 1000;
  v5 = v7 + v4 + v8;
  if ( v5 > v6 )
    LOWORD(v5) = v6;
  *(_WORD *)(v3 + 68) = v5;
  return v8 + v7;
}
