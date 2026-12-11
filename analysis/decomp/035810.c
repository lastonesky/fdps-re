// sub_35810  @0x35810-0x35A2E
// Hex-Rays decompilation, verbatim.
int sub_35810()
{
  _DWORD v1[4]; // [esp+0h] [ebp-1Ch] BYREF
  int v2; // [esp+10h] [ebp-Ch]
  int v3; // [esp+14h] [ebp-8h] BYREF
  int v4; // [esp+18h] [ebp-4h]

  v3 = 0;
  v1[0] = 36;
  v1[1] = dword_30F04[1];
  v1[2] = dword_30F04[2];
  v1[3] = dword_30F04[3];
  v4 = sub_2A110(a1: aMiscVfs, a2: aChurchCel);
  v2 = malloc(a1: 64000);
  dword_63FB4 = v2;
  sub_2D930(a1: v4, a2: 0, a3: v2, a4: 320, a5: 0, a6: 0, a7: 0, a8: 0);
  free(a1: v4);
  sub_314F0(a1: v2, a2: 159, a3: 99, a4: 1);
  sub_322E0(a1: v2, a2: 0);
  sub_320E0(a1: 688648, a2: 320);
  sub_1FF30(a1: dword_643D0, a2: 512, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
  while ( v3 != -1 )
  {
    sub_32150(a1: v1, a2: 4, a3: &v3);
    switch ( v3 )
    {
      case 0:
        sub_322E0(a1: v2, a2: 1);
        sub_322E0(a1: v2, a2: 0);
        sub_1FF30(a1: dword_60124, a2: 7, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
        break;
      case 1:
        sub_34310(a1: v2);
        break;
      case 2:
        sub_33F80(a1: v2);
        break;
      case 3:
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
      sub_1FF30(a1: dword_643D0, a2: 513, a3: 697300, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_320E0(a1: 688648, a2: 320);
    }
  }
  sub_314F0(a1: v2, a2: 159, a3: 99, a4: 0);
  return free(a1: v2);
}
