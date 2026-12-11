// sub_33F80  @0x33F80-0x34187
// Hex-Rays decompilation, verbatim.
int __cdecl sub_33F80(int a1)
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
      v8 = sub_2CFA0(a1: result);
      dword_64030 = *(unsigned __int8 *)(v8 + 8) + 1;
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
            v6 = sub_251D0(a1: v4, a2: v5);
            dword_64034 = v6 + 201;
            sub_322E0(a1, a2: 0);
            v3 = sub_1FF30(a1: dword_643D0, a2: 509, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
            result = sub_33440(a1: v3);
            v7 = result;
            if ( result != -1 )
            {
              if ( sub_25210(a1: v7) == 8 )
              {
                sub_322E0(a1, a2: 1);
                sub_322E0(a1, a2: 0);
                result = sub_1FF30(a1: dword_643D0, a2: 506, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
              }
              else
              {
                sub_25C90(a1: v4, a2: v5);
                sub_24D40(a1: v4);
                result = sub_25CF0(a1: v7, a2: v6);
              }
            }
          }
        }
      }
      else
      {
        sub_322E0(a1, a2: 0);
        result = sub_1FF30(a1: dword_643D0, a2: 507, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
      }
    }
  }
  return result;
}
