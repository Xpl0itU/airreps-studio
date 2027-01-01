unsigned int sub_835b754(unsigned int a0,unsigned int a1,unsigned int a2,unsigned int a3) // return-dupe x2, return-dupe
{
  unsigned short v1; // r2
  int v2; // r4
  int v3; // r0
  unsigned int v4; // r0
  int v5; // r0
  int v6; // r3
  int v7; // r5
  
  v2 = dat_835b7e4;
  v3 = *(int *)(dat_835b7e4 + 0x228);
  v7 = *(int *)(dat_835b7e8 + 0x104);
  v6 = v3 + 1;
  if (v6) {
    if (!sub_834aa1a(v3,v7,a2,v6,a3))
      return 1;
    *(unsigned int *)(v2 + 0x228) = 0xffffffff;
  }
  if ((!*dat_835b7ec) || (!*(int *)(v2 + 0x22c))) {
    *(int *)(v2 + 0x224) = v7;
    return 0;
  }
  v4 = *(unsigned int *)(v2 + 0x224);
  if (!sub_834aa1a(v4,v7))
    return 1;
  v1 = *(unsigned short *)(*(int *)(v2 + 0x101c) + 0x1a);
  if ((((v1 == 0) || (((*(unsigned int *)(*(int *)(v2 + 0x101c) + 0x20) / 1000 & 0xffff) * 7) / 10 < (unsigned int)v1)) && (!*(char *)(*(int *)(v2 + 0x22c) + 0x185))) && (v5 = sub_83472b8(dat_835b7f0), !v5))
    return 0;
  *(unsigned int *)(v2 + 0x224) = v7 + 0x60U & 0xfffffff;
  return 1;
}
