// sub_13FD0  @0x13FD0-0x140D6
// Hex-Rays decompilation, verbatim.
_DWORD *__cdecl sub_13FD0(_DWORD *a1)
{
  _DWORD *result; // eax
  _BYTE v2[12]; // [esp+0h] [ebp-48h] BYREF
  int v3; // [esp+Ch] [ebp-3Ch]
  int v4; // [esp+10h] [ebp-38h]
  int v5; // [esp+18h] [ebp-30h]
  int v6; // [esp+24h] [ebp-24h]
  int v7; // [esp+28h] [ebp-20h]
  int v8; // [esp+2Ch] [ebp-1Ch]
  int v9; // [esp+30h] [ebp-18h]
  int j; // [esp+34h] [ebp-14h]
  _DWORD *i; // [esp+38h] [ebp-10h]
  int v12; // [esp+3Ch] [ebp-Ch]
  int v13; // [esp+40h] [ebp-8h]
  __int16 *v14; // [esp+44h] [ebp-4h]

  v13 = a1[5];
  v12 = v13;
  result = a1;
  if ( *(unsigned __int16 *)(v13 + 22) > (int)a1[6] )
  {
    result = a1;
    if ( (int)a1[6] >= 0 )
    {
      v6 = *(unsigned __int16 *)(v12 + 7);
      v7 = *(unsigned __int16 *)(v12 + 9);
      v14 = (__int16 *)(*(_DWORD *)(4 * a1[6] + *(_DWORD *)(v12 + 24) + v13) + v13);
      v8 = *v14;
      v9 = v14[1];
      v14 += 2;
      memmove(a1: v2, a2: a1, a3: 36);
      for ( i = nullptr; ; i = (_DWORD *)((char *)i + 1) )
      {
        result = i;
        if ( (int)i >= v9 )
          break;
        v3 = a1[3];
        for ( j = 0; j < v8; ++j )
        {
          v5 = *v14;
          sub_13ED0(a1: v2);
          ++v14;
          v3 += v6;
        }
        v4 += v7;
      }
    }
  }
  return result;
}
