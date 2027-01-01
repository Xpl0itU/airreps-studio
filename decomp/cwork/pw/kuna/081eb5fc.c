unsigned int sub_81eb5fc(void (*a0)(unsigned int,void *))
{
  char *v1; // r3
  int v2; // r0
  int v3; // r5
  unsigned int v4; // r4
  char v5 [6]; // stack - 0x24
  unsigned short v6; // stack - 0x1e
  unsigned short v7; // stack - 0x1c
  
  sub_82832d0();
  if (a0) { // branch-flip
    sub_8309260(dat_81eb690,dat_81eb68c,1,a0);
    sub_8309260(dat_81eb690,dat_81eb694,1,a0);
    v1 = dat_81eb698;
    if (*dat_81eb698) { // branch-flip
      sub_8309260(dat_81eb690,dat_81eb69c,0);
      v4 = 0xffffffff;
    }
    else {
      *(void (**)(unsigned int,void *))&dat_81eb698[4] = a0;
      *v1 = '\x01';
      v2 = sub_81eb084();
      v3 = sub_81eb238(v2);
      if ((v2 != 0xffff) && (v3)) {
        sub_82665c0(v5,0,10);
        v6 = (unsigned short)v2;
        sub_8309de0(v5,v3 + 8,6);
        v7 = *(unsigned short *)(v3 + 6);
        (*a0)(0,v5);
      }
      v4 = 0;
    }
  }
  else {
    v4 = 0xfffffffe;
  }
  sub_82832ec();
  return v4;
}
