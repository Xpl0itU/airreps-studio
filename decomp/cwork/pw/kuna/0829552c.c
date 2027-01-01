int sub_829552c(void *a0,unsigned int a1,unsigned int a2)
{
  int v1; // r4
  int v2; // r0
  int v3; // r4
  unsigned int v4; // r1
  unsigned char v5; // stack - 0x11
  void *v6; // stack - 0x20
  unsigned int v7; // stack - 0x1c
  
  v5 = 0xff;
  v6 = a0;
  v7 = a1;
  sub_82832d0();
  v2 = sub_8282898(0xd,a0);
  v1 = dat_82955cc;
  if ((void *)(unsigned int)*(unsigned char *)(dat_82955c0 + 8) != (void *)0x40) { // branch-flip
    v4 = dat_82955c4;
    a0 = (void *)(unsigned int)*(unsigned char *)(dat_82955c0 + 8);
  }
  else {
    if (!v2) {
      v3 = sub_8277440(((unsigned int *)a0)[1],&v5);
      if (v3) // branch-flip
        sub_81fc310(dat_82955c8,dat_82955d4,1,a0,v6,v7,a2);
      else {
        v3 = sub_8277490(((unsigned int *)a0)[1],v5 | a1);
        sub_81fc310(dat_82955c8,dat_82955d8,3,a0,v5 | a1,v3,a2);
        if ((!v3) || (v3 == dat_82955dc))
          ((unsigned char *)a0)[0xc] = (unsigned char)a1 | 0x80;
      }
      sub_82832ec();
      return v3;
    }
    v4 = dat_82955d0;
  }
  sub_81fc310(dat_82955c8,v4,1,a0,v6,v7,a2);
  sub_82832ec();
  return v1;
}
