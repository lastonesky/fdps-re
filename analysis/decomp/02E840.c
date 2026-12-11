// sub_2E840  @0x2E840-0x2EFC2
// Hex-Rays decompilation, verbatim.
int sub_2E840()
{
  int result; // eax
  _WORD v1[16]; // [esp+4h] [ebp-294h] BYREF
  _BYTE v2[32]; // [esp+24h] [ebp-274h] BYREF
  _BYTE v3[32]; // [esp+44h] [ebp-254h] BYREF
  _BYTE v4[32]; // [esp+64h] [ebp-234h] BYREF
  _BYTE v5[32]; // [esp+84h] [ebp-214h] BYREF
  _BYTE v6[32]; // [esp+A4h] [ebp-1F4h] BYREF
  _BYTE v7[32]; // [esp+C4h] [ebp-1D4h] BYREF
  _BYTE v8[32]; // [esp+E4h] [ebp-1B4h] BYREF
  _BYTE v9[32]; // [esp+104h] [ebp-194h] BYREF
  _BYTE v10[32]; // [esp+124h] [ebp-174h] BYREF
  _BYTE v11[32]; // [esp+144h] [ebp-154h] BYREF
  _BYTE v12[32]; // [esp+164h] [ebp-134h] BYREF
  _BYTE v13[24]; // [esp+184h] [ebp-114h] BYREF
  _BYTE v14[24]; // [esp+19Ch] [ebp-FCh] BYREF
  _BYTE v15[24]; // [esp+1B4h] [ebp-E4h] BYREF
  _DWORD v16[2]; // [esp+1CCh] [ebp-CCh] BYREF
  __int64 v17; // [esp+1D4h] [ebp-C4h]
  __int16 v18; // [esp+1DCh] [ebp-BCh]
  char v19; // [esp+1DEh] [ebp-BAh]
  _DWORD v20[2]; // [esp+1E0h] [ebp-B8h] BYREF
  __int64 v21; // [esp+1E8h] [ebp-B0h]
  __int16 v22; // [esp+1F0h] [ebp-A8h]
  char v23; // [esp+1F2h] [ebp-A6h]
  _DWORD v24[4]; // [esp+1F4h] [ebp-A4h] BYREF
  __int16 v25; // [esp+204h] [ebp-94h]
  char v26; // [esp+206h] [ebp-92h]
  _DWORD v27[2]; // [esp+208h] [ebp-90h] BYREF
  __int64 v28; // [esp+210h] [ebp-88h]
  char v29; // [esp+218h] [ebp-80h]
  _BYTE v30[20]; // [esp+21Ch] [ebp-7Ch] BYREF
  _DWORD v31[4]; // [esp+230h] [ebp-68h] BYREF
  char v32; // [esp+240h] [ebp-58h]
  _DWORD v33[3]; // [esp+244h] [ebp-54h] BYREF
  char v34; // [esp+250h] [ebp-48h]
  _BYTE v35[16]; // [esp+254h] [ebp-44h] BYREF
  _DWORD v36[3]; // [esp+264h] [ebp-34h] BYREF
  char v37; // [esp+270h] [ebp-28h]
  _BYTE v38[12]; // [esp+274h] [ebp-24h] BYREF
  _BYTE v39[12]; // [esp+280h] [ebp-18h] BYREF
  _BYTE v40[12]; // [esp+28Ch] [ebp-Ch] BYREF

  qmemcpy(v40, ";7137;713", 9);
  qmemcpy(v38, "<9369<936", 9);
  qmemcpy(v39, "><:;<><:;", 9);
  qmemcpy(v5, &byte_2B04B, 28);
  v5[28] = 24;
  qmemcpy(v2, dword_2B068, 28);
  v2[28] = 0;
  qmemcpy(v6, byte_2B085, 28);
  v6[28] = 2;
  qmemcpy(v30, "93-(*,.1393-(*,.1", 17);
  v27[0] = 186132021;
  v27[1] = 555422992;
  v28 = *(_QWORD *)((char *)&dword_2B0B4[1] + 3);
  v29 = HIBYTE(dword_2B0B4[3]);
  v31[0] = 50793490;
  v31[1] = dword_2B0C4[1];
  v31[2] = dword_2B0C4[2];
  v31[3] = dword_2B0C4[3];
  v32 = 10;
  qmemcpy(v7, byte_2B0D5, 28);
  v7[28] = 15;
  qmemcpy(v1, &word_2B0F2, 28);
  v1[14] = 514;
  qmemcpy(v9, &dword_2B110, 28);
  v9[28] = 0;
  qmemcpy(v35, "%&(*(&%%&(*(&", 13);
  v36[0] = 33818120;
  v36[1] = 134743556;
  v36[2] = *(int *)((char *)&dword_2B13C[1] + 2);
  v37 = 6;
  v33[0] = 33818120;
  v33[1] = 134743556;
  v33[2] = *(int *)((char *)&dword_2B148[1] + 3);
  v34 = HIBYTE(dword_2B148[2]);
  qmemcpy(v3, dword_2B154, 28);
  v3[28] = 24;
  qmemcpy(v8, byte_2B171, 28);
  v8[28] = 0;
  qmemcpy(v12, &word_2B18E, 28);
  v12[28] = 0;
  qmemcpy(v15, &byte_2B1AB, 20);
  v15[20] = 30;
  qmemcpy(v14, dword_2B1C0, 20);
  v14[20] = 8;
  qmemcpy(v13, byte_2B1D5, 20);
  v13[20] = 0;
  v16[0] = 319554562;
  v16[1] = 135205908;
  v17 = *(_QWORD *)((char *)&dword_2B1EC[1] + 2);
  v18 = HIWORD(dword_2B1EC[3]);
  v19 = 4;
  v20[0] = 185009417;
  v20[1] = 101256207;
  v21 = *(_QWORD *)((char *)&dword_2B200[1] + 1);
  v22 = *(_WORD *)((char *)&dword_2B200[3] + 1);
  v23 = HIBYTE(dword_2B200[3]);
  v24[0] = 387256851;
  v24[1] = dword_2B210[1];
  v24[2] = dword_2B210[2];
  v24[3] = dword_2B210[3];
  v25 = 5397;
  v26 = byte_2B220[2];
  qmemcpy(v11, &byte_2B223, 28);
  v11[28] = 2;
  qmemcpy(v10, dword_2B240, 28);
  v10[28] = 6;
  qmemcpy(v4, byte_2B25D, 28);
  v4[28] = 17;
  sub_309C0();
  result = dword_69D20;
  if ( dword_69D20 != dword_69D64 )
  {
    if ( (unsigned int)dword_69CF4 < 0x15 )
    {
      if ( (unsigned int)dword_69CF4 >= 2 )
      {
        if ( (unsigned int)dword_69CF4 <= 2 )
        {
          dword_69D24 = (dword_69D24 + 1) % 60;
          sub_2EFD0(
            a1: 240,
            a2: &v5[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
            a3: &v2[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
            a4: &v6[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
            a5: 15);
        }
        else if ( (unsigned int)dword_69CF4 >= 8 )
        {
          if ( (unsigned int)dword_69CF4 <= 8 )
          {
            dword_69D24 = (dword_69D24 + 1) % 36;
            sub_2EFD0(
              a1: 246,
              a2: &v30[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
              a3: (char *)v27 + ((dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2),
              a4: (char *)v31 + ((dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2),
              a5: 9);
          }
          else if ( dword_69CF4 == 20 )
          {
            dword_69D24 = (dword_69D24 + 1) % 60;
            sub_2EFD0(
              a1: 240,
              a2: &v7[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
              a3: (char *)v1 + ((dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2),
              a4: &v9[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
              a5: 15);
          }
        }
        goto LABEL_29;
      }
      if ( dword_69CF4 != 0 )
      {
LABEL_29:
        dword_69D20 = dword_69D64;
        return dword_69D64;
      }
    }
    else
    {
      if ( (unsigned int)dword_69CF4 <= 0x15 )
      {
        dword_69D24 = (dword_69D24 + 1) % 28;
        sub_2EFD0(
          a1: 248,
          a2: &v35[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
          a3: (char *)v36 + ((dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2),
          a4: (char *)v33 + ((dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2),
          a5: 7);
        goto LABEL_29;
      }
      if ( (unsigned int)dword_69CF4 < 0x1A )
      {
        if ( (unsigned int)dword_69CF4 <= 0x16 )
        {
          dword_69D24 = (dword_69D24 + 1) % 60;
          sub_2EFD0(
            a1: 240,
            a2: &v3[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
            a3: &v8[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
            a4: &v12[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
            a5: 15);
        }
        else if ( dword_69CF4 == 23 )
        {
          dword_69D24 = (dword_69D24 + 1) % 44;
          sub_2EFD0(
            a1: 240,
            a2: &v15[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
            a3: &v14[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
            a4: &v13[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
            a5: 11);
        }
        goto LABEL_29;
      }
      if ( (unsigned int)dword_69CF4 > 0x1A )
      {
        if ( (unsigned int)dword_69CF4 <= 0x1C )
        {
          dword_69D24 = (dword_69D24 + 1) % 40;
          sub_2EFD0(
            a1: 245,
            a2: (char *)v16 + ((dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2),
            a3: (char *)v20 + ((dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2),
            a4: (char *)v24 + ((dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2),
            a5: 10);
        }
        else if ( dword_69CF4 == 29 )
        {
          dword_69D24 = (dword_69D24 + 1) % 60;
          sub_2EFD0(
            a1: 240,
            a2: &v11[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
            a3: &v10[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
            a4: &v4[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
            a5: 15);
        }
        goto LABEL_29;
      }
    }
    dword_69D24 = (dword_69D24 + 1) % 20;
    sub_2EFD0(
      a1: 240,
      a2: &v40[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
      a3: &v38[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
      a4: &v39[(dword_69D24 - (__CFSHL__(dword_69D24 >> 31, 2) + 4 * (dword_69D24 >> 31))) >> 2],
      a5: 5);
    goto LABEL_29;
  }
  return result;
}
