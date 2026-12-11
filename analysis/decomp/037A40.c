// sub_37A40  @0x37A40-0x37D8B
// Hex-Rays decompilation, verbatim.
void __cdecl sub_37A40(int a1)
{
  int v1; // eax
  int v2; // eax
  int v3; // [esp+0h] [ebp-8h]
  int v4; // [esp+4h] [ebp-4h]
  int v5; // [esp+1Ch] [ebp+14h]
  int v6; // [esp+1Ch] [ebp+14h]

  v4 = 0;
  if ( a1 == 0 && byte_640E8 == 0 && dword_69CE8 <= 20 )
  {
    sub_20580(a1: 129);
    sub_1FF30(a1: dword_60124, a2: 12, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
    sub_207F0();
    byte_640E8 = 1;
    v3 = sub_34290(a1: 0, a2: 88);
    if ( v3 == -1 )
    {
      v3 = sub_34290(a1: 0, a2: 89);
      if ( v3 != -1 )
        v4 = 14;
    }
    else
    {
      v4 = 13;
    }
    if ( v4 != 0 )
    {
      sub_20580(a1: 129);
      sub_1FF30(a1: dword_60124, a2: v4, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
      sub_207F0();
      sub_20580(a1: 129);
      v1 = sub_1FF30(a1: dword_60124, a2: 15, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
      v5 = sub_17980(a1: v1);
      sub_207F0();
      if ( v5 != 0 )
      {
        sub_20580(a1: 129);
        sub_1FF30(a1: dword_60124, a2: 16, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
        sub_207F0();
      }
      else
      {
        sub_20580(a1: 129);
        sub_1FF30(a1: dword_60124, a2: 17, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
        sub_207F0();
        sub_20580(a1: 129);
        sub_1FF30(a1: dword_60124, a2: 18, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
        sub_207F0();
        sub_25C90(a1: 0, a2: v3);
        if ( v4 == 13 )
        {
          sub_20580(a1: 129);
          sub_1FF30(a1: dword_60124, a2: 19, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
          sub_207F0();
          sub_25CF0(a1: 0, a2: 160);
        }
        else
        {
          sub_20580(a1: 129);
          sub_1FF30(a1: dword_60124, a2: 20, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
          sub_207F0();
          dword_643B8 += 5000;
          sub_20580(a1: 129);
          v2 = sub_1FF30(a1: dword_60124, a2: 21, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
          v6 = sub_17980(a1: v2);
          sub_207F0();
          if ( v6 != 0 )
          {
            sub_25CF0(a1: 0, a2: 163);
            sub_20580(a1: 129);
            sub_1FF30(a1: dword_60124, a2: 16, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
            sub_207F0();
          }
          else
          {
            sub_20580(a1: 129);
            sub_1FF30(a1: dword_60124, a2: 22, a3: 697418, a4: 320, a5: 208, a6: 0, a7: 109);
            sub_207F0();
            sub_25CF0(a1: 0, a2: 169);
          }
        }
        sub_24D40(a1: 0);
      }
    }
  }
}
