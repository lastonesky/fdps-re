// sub_35F80  @0x35F80-0x361CC
// Hex-Rays decompilation, verbatim.
int sub_35F80()
{
  _BYTE v1[24]; // [esp+0h] [ebp-24h] BYREF
  int v2; // [esp+18h] [ebp-Ch]
  int v3; // [esp+1Ch] [ebp-8h] BYREF
  int v4; // [esp+20h] [ebp-4h]

  v3 = 0;
  qmemcpy(v1, dword_30F38, sizeof(v1));
  v4 = sub_2A110(a1: aMiscVfs, a2: &aDsecretCel[1]);
  v2 = malloc(a1: 64000);
  dword_63FB4 = v2;
  sub_2D930(a1: v4, a2: 0, a3: v2, a4: 320, a5: 0, a6: 0, a7: 0, a8: 0);
  free(a1: v4);
  sub_314F0(a1: v2, a2: 159, a3: 99, a4: 1);
  sub_322E0(a1: v2, a2: 0);
  sub_320E0(a1: 688648, a2: 320);
  sub_1FF30(a1: dword_643D0, a2: 514, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
  while ( v3 != -1 )
  {
    sub_32150(a1: v1, a2: 6, a3: &v3);
    switch ( v3 )
    {
      case 0:
        sub_322E0(a1: v2, a2: 2);
        sub_322E0(a1: v2, a2: 0);
        sub_1FF30(a1: dword_60124, a2: 8, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
        break;
      case 1:
        sub_338F0(a1: v2, a2: 2);
        break;
      case 2:
        sub_33D70(a1: v2);
        break;
      case 3:
        sub_33F80(a1: v2);
        break;
      case 4:
        sub_34190(a1: v2);
        break;
      case 5:
        sub_33CF0(a1: v2);
        break;
      default:
        break;
    }
    if ( v3 == -1 )
    {
      sub_322E0(a1: v2, a2: 1);
    }
    else
    {
      sub_322E0(a1: v2, a2: 0);
      sub_1FF30(a1: dword_643D0, a2: 501, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_320E0(a1: 688648, a2: 320);
    }
  }
  sub_314F0(a1: v2, a2: 159, a3: 99, a4: 0);
  return free(a1: v2);
}
