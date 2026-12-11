// sub_14140  @0x14140-0x142CC
// Hex-Rays decompilation, verbatim.
int __cdecl sub_14140(_DWORD *a1, char a2)
{
  int result; // eax
  __int16 *v3; // [esp+4h] [ebp-64h]
  int v4; // [esp+Ch] [ebp-5Ch]
  _BYTE v5[12]; // [esp+1Ch] [ebp-4Ch] BYREF
  int v6; // [esp+28h] [ebp-40h]
  int v7; // [esp+2Ch] [ebp-3Ch]
  int v8; // [esp+34h] [ebp-34h]
  _DWORD *v9; // [esp+38h] [ebp-30h]
  int v10; // [esp+3Ch] [ebp-2Ch]
  _DWORD v11[3]; // [esp+40h] [ebp-28h] BYREF
  int v12; // [esp+4Ch] [ebp-1Ch]
  int v13; // [esp+50h] [ebp-18h]
  unsigned __int16 *v14; // [esp+54h] [ebp-14h]
  __int16 *v15; // [esp+58h] [ebp-10h]
  __int16 *v16; // [esp+5Ch] [ebp-Ch]
  int i; // [esp+60h] [ebp-8h]
  int v18; // [esp+64h] [ebp-4h]

  v12 = a1[5];
  v13 = v12;
  v4 = a1[6];
  if ( *(unsigned __int16 *)(v12 + 12) > v4 && v4 >= 0 )
    v3 = (__int16 *)(*(_DWORD *)(4 * v4 + *(_DWORD *)(v12 + 14) + v12) + v12);
  else
    v3 = nullptr;
  result = (int)v3;
  v16 = v3;
  if ( v3 != nullptr )
  {
    v15 = v16;
    memmove(a1: v5, a2: a1, a3: 36);
    v14 = (unsigned __int16 *)(v16 + 5);
    v11[0] = &dword_653F0;
    v11[2] = &byte_643F0;
    for ( i = 0; ; ++i )
    {
      result = v15[4];
      if ( result <= i )
        break;
      if ( a1[8] == 0 )
      {
        v18 = *((unsigned __int8 *)v14 + 6);
        if ( v18 != 0 )
        {
          if ( v18 == 1 )
          {
            v11[1] = 16 - *(__int16 *)((char *)v14 + 7);
            v10 = 9;
            v9 = v11;
          }
        }
        else
        {
          v10 = 0;
        }
      }
      v6 = (__int16)v14[1] + a1[3];
      v7 = (__int16)v14[2] + a1[4];
      v8 = *v14;
      sub_13FD0(a1: v5);
      v14 = (unsigned __int16 *)((char *)v14 + 13);
    }
    if ( a2 != 0 )
      return sub_142D0(a1: v12, a2: *v15);
  }
  return result;
}
