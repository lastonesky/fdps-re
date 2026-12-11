// _asctime  @0x45A3C-0x45B2C
// Hex-Rays decompilation, verbatim.
char *asctime(const struct tm *timeptr)
{
  int tm_wday; // eax
  int tm_mon; // eax
  int tm_year; // eax
  int v5; // [esp+4h] [ebp-14h]
  char *v6; // [esp+20h] [ebp+8h]

  tm_wday = timeptr->tm_wday;
  *v6 = byte_63720[tm_wday];
  v6[1] = byte_63727[tm_wday];
  LOBYTE(tm_wday) = byte_6372E[tm_wday];
  v6[3] = 32;
  v6[2] = tm_wday;
  tm_mon = timeptr->tm_mon;
  v6[4] = byte_636FC[tm_mon];
  v6[5] = byte_63708[tm_mon];
  LOBYTE(tm_mon) = byte_63714[tm_mon];
  v6[7] = 32;
  v6[6] = tm_mon;
  convDec(a1: timeptr->tm_mday, a2: 8, a3: (int)v6);
  if ( v6[8] == 48 )
    v6[8] = 32;
  v6[10] = 32;
  convDec(a1: timeptr->tm_hour, a2: 11, a3: (int)v6);
  v6[13] = 58;
  convDec(a1: timeptr->tm_min, a2: 14, a3: (int)v6);
  v6[16] = 58;
  convDec(a1: timeptr->tm_sec, a2: 17, a3: (int)v6);
  v6[19] = 32;
  tm_year = timeptr->tm_year;
  v5 = tm_year % 100;
  convDec(a1: tm_year / 100 + 19, a2: 20, a3: (int)v6);
  convDec(a1: v5, a2: 22, a3: (int)v6);
  v6[24] = 10;
  v6[25] = 0;
  return v6;
}
