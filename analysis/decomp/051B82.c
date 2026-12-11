// mktime  @0x51B82-0x51CDA
// Hex-Rays decompilation, verbatim.
int __cdecl mktime(_DWORD *a1)
{
  char *v1; // ebp
  int v2; // ebx
  int v3; // esi
  int v5; // ebx
  int v6; // eax
  int v7; // esi
  int v8; // edx
  int i; // ebx
  int v10; // eax
  int v11; // ebx
  int v12; // ebx

  v1 = (char *)&dword_63842 + 2;
  v2 = a1[5];
  v3 = a1[4] % 12;
  if ( v2 < -184844639 )
    return -1;
  v5 = a1[4] / 12 + v2;
  while ( v3 < 0 )
  {
    --v5;
    v3 += 12;
  }
  if ( v5 < 0 )
    return -1;
  if ( _leapyear(a1: v5 + 1900) != 0 )
    v1 = (char *)&dword_6385C + 2;
  v6 = 365 * v5 + ((v5 + 3) >> 2) + *(__int16 *)&v1[2 * v3];
  v7 = v6 + a1[3] - 1;
  if ( v5 != 0 )
    v7 = v6 + a1[3] - 2;
  v8 = 60 * a1[2] + a1[1];
  for ( i = 60 * v8 + *a1; i < 0; i += 86400 )
    --v7;
  v10 = _brktime(a1: v7, a2: i, a3: 0, a4: a1);
  tzset(a1: v10, a2: v8, a3: i);
  v11 = dword_614A4 + i;
  if ( (int)a1[8] < 0 )
    _isindst(a1);
  if ( (int)a1[8] > 0 )
    v11 -= dword_614A8;
  while ( v11 < 0 )
  {
    --v7;
    v11 += 86400;
  }
  if ( v7 < 25566 )
    return -1;
  if ( v7 != 25566 )
    return 86400 * (v7 - 25567) + v11;
  v12 = v11 - 86400;
  if ( dword_614A4 <= 0 || v12 < 0 )
    return -1;
  return v12;
}
