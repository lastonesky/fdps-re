// sub_39940  @0x39940-0x39A57
// Hex-Rays decompilation, verbatim.
int __cdecl sub_39940(const char *a1, int a2)
{
  char v3[16]; // [esp+0h] [ebp-28h] BYREF
  int v4; // [esp+10h] [ebp-18h]
  int v5; // [esp+14h] [ebp-14h]
  int v6; // [esp+18h] [ebp-10h]
  int v7; // [esp+1Ch] [ebp-Ch]
  int v8; // [esp+20h] [ebp-8h]

  v7 = 0;
  v4 = sub_39700(a1, a2);
  if ( v4 == -1 )
  {
    printf(a1: "Can't find the string: %s\n", a1);
  }
  else
  {
    memcpy(a1: v3, a2: a2 + 4, a3: 13);
    v8 = fopen(a1: v3, a2: aRb_0);
    if ( v8 != 0 )
    {
      v5 = *(_DWORD *)(a2 + 26 * v4 + 30);
      v7 = malloc(a1: v5);
      if ( v7 != 0 )
      {
        v6 = *(_DWORD *)(a2 + 26 * v4 + 39);
        fseek(a1: v8, a2: v6, a3: 0);
        fread(a1: v7, a2: v5, a3: 1, a4: v8);
      }
      else
      {
        printf(a1: "Can't allocate memory for VFS_file: %s(%dbytes)\n", a1, v5);
      }
      fclose(a1: v8);
    }
    else
    {
      printf(a1: "Can't open the source VFS_file: %s\n", v3);
    }
  }
  return v7;
}
