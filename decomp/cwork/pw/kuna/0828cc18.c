unsigned int sub_828cc18(void *a0,unsigned int a1)
{
  unsigned short v1; // r8
  int v2; // r0
  int v3; // r0
  int v4; // r0
  int v5; // r0
  unsigned int v6; // r4
  unsigned int v7; // r3
  int v8; // r7
  unsigned int v9; // stack - 0x1c
  
  if (a0) { // branch-flip
    v9 = a1;
    sub_82832d0();
    sub_81fc270(dat_828ccf4,dat_828ccf0,a0,a1,((unsigned int *)a0)[0xc],v9);
    if (((((unsigned int *)a0)[0xc] & 0xf8) != 8) || (!sub_8285efc(a0))) {
      sub_82832ec();
      return dat_828ccf8;
    }
    v2 = sub_83064a6(a1,dat_828ccfc);
    if (v2) // branch-flip
      v7 = ((unsigned int *)a0)[0xc] | 0x20;
    else {
      v4 = sub_83064a6(a1,dat_828cd04);
      if (v4) // branch-flip
        v7 = ((unsigned int *)a0)[0xc] | 0x40;
      else {
        v5 = sub_83064a6(a1,dat_828cd08);
        if (!v5) {
          sub_82832ec();
          v6 = dat_828cd0c; // return-dupe
          return v6;
        }
        v7 = ((unsigned int *)a0)[0xc] | 0x80;
      }
    }
    ((unsigned int *)a0)[0xc] = v7;
    v1 = sub_81cb184(a1);
    v3 = sub_827bcec(v1 + 6);
    v8 = v3 + 4;
    if (sub_827bd10(v3)) { // branch-flip
      sub_8309de0(v8,a1,v1);
      *(char *)(v8 + (unsigned int)v1) = 0xd;
      sub_81fc270(dat_828ccf4,dat_828cd10,a0,v1,v8);
      v6 = sub_8285d08(a0,v8,(unsigned short)(v1 + 1));
      sub_82832ec();
    }
    else {
      sub_82832ec();
      v6 = dat_828cd00;
    }
  }
  else {
    v6 = dat_828cd0c;
  }
  return v6;
}
