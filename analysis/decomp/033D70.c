// sub_33D70  @0x33D70-0x33F7F
// Hex-Rays decompilation, verbatim.
int __cdecl sub_33D70(int a1)
{
  int result; // eax
  int v2; // eax
  int v3; // eax
  int v4; // [esp+0h] [ebp-14h]
  int v5; // [esp+4h] [ebp-10h] BYREF
  int v6; // [esp+8h] [ebp-Ch]
  int v7; // [esp+Ch] [ebp-8h]
  int v8; // [esp+10h] [ebp-4h]

  v4 = 0;
  result = sub_322E0(a1, a2: 1);
  while ( v4 != -1 )
  {
    v2 = sub_322E0(a1, a2: 0);
    result = sub_33440(a1: v2);
    v4 = result;
    if ( result != -1 )
    {
      sub_322E0(a1, a2: 1);
      if ( sub_25210(a1: v4) != 0 )
      {
        result = memmove(a1: 655360, a2: a1, a3: 64000);
        v5 = 0;
        if ( v4 != -1 )
        {
          result = sub_25990(a1: v4, a2: 0, a3: &v5);
          if ( result != -1 )
          {
            sub_322E0(a1, a2: 0);
            sub_320E0(a1: 688648, a2: 320);
            v6 = sub_251D0(a1: v4, a2: v5);
            dword_64030 = v6 + 201;
            v8 = sub_18B30(a1: v6);
            dword_64038 = (3 * *(unsigned __int16 *)(v8 + 19)) >> 2;
            v3 = sub_1FF30(a1: dword_643D0, a2: 508, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
            result = sub_17980(a1: v3);
            if ( result == 0 )
            {
              sub_25C90(a1: v4, a2: v5);
              sub_2A1C0(a1: aIncomWav);
              dword_643B8 += dword_64038;
              sub_320E0(a1: 688648, a2: 320);
              j___delay(a1: 200);
              result = sub_24D40(a1: v4);
            }
          }
        }
      }
      else
      {
        sub_322E0(a1, a2: 0);
        v7 = sub_2CFA0(a1: v4);
        dword_64030 = *(unsigned __int8 *)(v7 + 8) + 1;
        result = sub_1FF30(a1: dword_643D0, a2: 507, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
      }
    }
  }
  return result;
}
