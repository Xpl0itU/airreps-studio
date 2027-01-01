void sub_82375c4(unsigned int a0,int a1)
{
  unsigned short v1; // r4
  int v2; // r2
  int v3; // r3
  
  v3 = dat_82375f0;
  v2 = 0;
  while( true ) {
    if (v2 == 0x14)
      return;
    v1 = *(unsigned short *)(dat_82375f0 + v2 * 8);
    if (v1 == a0) break;
    if (!v1) {
      *(short *)(dat_82375f0 + v2 * 8) = a0;
      break;
    }
    v2 += 1;
  }
  v3 += v2 * 8;
  *(int *)(v3 + 4) = a1 + *(int *)(v3 + 4);
}
