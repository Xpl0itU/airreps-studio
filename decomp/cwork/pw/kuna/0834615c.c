void sub_834615c(unsigned int a0,unsigned int a1,unsigned int a2,unsigned int a3,unsigned int *a4) // return-dupe
{
  unsigned int *v1; // r4
  unsigned int *v2; // r5
  unsigned int v3 [21]; // stack - 0x68
  char v4 [16]; // stack - 0x88
  unsigned int *v5; // stack - 0x78
  int v6; // stack - 0x74
  unsigned int v7; // stack - 0x70
  
  if (0x15 <= a3)
    return;
  v5 = v3;
  v6 = a3 << 2;
  v1 = a4;
  v2 = v5;
  while (v1 != &a4[a3]) {
    *v2 = *v1;
    v1 = &v1[1];
    v2 = &v2[1];
  }
  v7 = 0;
  sub_83460a8(a0,a1,0x11,a2,v4);
}
