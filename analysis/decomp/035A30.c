// sub_35A30  @0x35A30-0x35D3F
// Hex-Rays decompilation, verbatim.
int sub_35A30()
{
  int v0; // eax
  int v1; // eax
  _DWORD v3[4]; // [esp+0h] [ebp-20h] BYREF
  int v4; // [esp+10h] [ebp-10h]
  int v5; // [esp+14h] [ebp-Ch]
  int v6; // [esp+18h] [ebp-8h]
  int v7; // [esp+1Ch] [ebp-4h] BYREF

  v7 = 0;
  v3[0] = 36;
  v3[1] = dword_30F14[1];
  v3[2] = dword_30F14[2];
  v3[3] = dword_30F14[3];
  v4 = sub_2A110(a1: aMiscVfs, a2: aBarshopCel);
  v5 = malloc(a1: 64000);
  dword_63FB4 = v5;
  sub_2D930(a1: v4, a2: 0, a3: v5, a4: 320, a5: 0, a6: 0, a7: 0, a8: 0);
  free(a1: v4);
  v0 = sub_314F0(a1: v5, a2: 159, a3: 99, a4: 1);
  sub_361D0(a1: v0);
  sub_322E0(a1: v5, a2: 0);
  sub_320E0(a1: 688648, a2: 320);
  sub_1FF30(a1: dword_643D0, a2: 512, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
  while ( v7 != -1 )
  {
    sub_32150(a1: v3, a2: 4, a3: &v7);
    switch ( v7 )
    {
      case 0:
        sub_322E0(a1: v5, a2: 1);
        sub_322E0(a1: v5, a2: 0);
        sub_1FF30(a1: dword_60124, a2: 6, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
        break;
      case 1:
        sub_322E0(a1: v5, a2: 1);
        sub_241B0(a1: v5);
        break;
      case 2:
        sub_322E0(a1: v5, a2: 1);
        if ( sub_24460(a1: v5) == 1 )
        {
          sub_312B0();
          v7 = -1;
        }
        break;
      case 3:
        sub_322E0(a1: v5, a2: 1);
        sub_322E0(a1: v5, a2: 0);
        v1 = sub_1FF30(a1: dword_643D0, a2: 496, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
        v6 = sub_17980(a1: v1);
        sub_322E0(a1: v5, a2: 1);
        if ( v6 == 0 )
        {
          byte_643EB = 1;
          sub_322E0(a1: v5, a2: 0);
          sub_1FF30(a1: dword_643D0, a2: 497, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
          j___delay(a1: 300);
          v7 = -1;
        }
        break;
      default:
        break;
    }
    if ( v7 == -1 )
    {
      sub_322E0(a1: v5, a2: 1);
    }
    else
    {
      sub_322E0(a1: v5, a2: 0);
      sub_1FF30(a1: dword_643D0, a2: 513, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_320E0(a1: 688648, a2: 320);
    }
  }
  sub_314F0(a1: v5, a2: 159, a3: 99, a4: 0);
  return free(a1: v5);
}
