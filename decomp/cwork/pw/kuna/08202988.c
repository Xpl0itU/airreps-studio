void sub_8202988(unsigned int a0,unsigned int a1,int a2,int a3)
{
  unsigned int v1; // r0
  unsigned char *v2; // r4
  int *v3; // r3
  int v4; // r7
  unsigned int v5; // r1
  unsigned int v6; // r1
  int v7; // r0
  int v8; // r0
  unsigned int v9; // r0
  int v10; // r0
  int v11; // r0
  unsigned int v12; // r0
  int v13; // r0
  int v14; // r0
  int v15; // r2
  char v16 [8]; // stack - 0x2c
  char v17 [4]; // stack - 0x30
  unsigned int v18; // stack - 0x24
  unsigned int v19; // stack - 0x20
  unsigned int v20; // stack - 0x1c
  
  sub_8309260(dat_8202c24,dat_8202c28,3,a1,a2,a3);
  if (!sub_81ff2dc(0x100,v16,1))
    return;
  v7 = sub_81fed7c(1,v16);
  v4 = dat_8202c40;
  v2 = dat_8202c2c;
  if (a2 != 1) { // branch-flip
    if ((a2 == 2) && (v7)) {
      if (a3) {
        sub_8309260(dat_8202c24,dat_8202c5c,0);
        sub_81fe83c();
        if (*(int *)(v4 + 0x10)) {
          sub_8309260(dat_8202c24,dat_8202c60,0);
          sub_81ff8f0(v4 + 8);
        }
        if (*(int *)(v4 + 0x1c)) {
          sub_8309260(dat_8202c24,dat_8202c64,0);
          sub_81ff8f0(dat_8202c68);
        }
      }
      sub_8221b9c(); // warn: funcboundflow: fall-through reached the next function entry; truncating flow here
      sub_81ff084(0,0xff);
      if (sub_8221b84() == 0x40) {
        v17[0] = 0;
        sub_82754a0(*(unsigned int *)(v7 + 8),v17);
        v9 = *(unsigned int *)(v7 + 8);
        sub_8309260(dat_8202c24,dat_8202c58,1,sub_82754a0(v9,v17));
        sub_81ff084(0xff,0xff);
      }
      v3 = dat_8202c34;
      *(char *)(*dat_8202c34 + 2) = 0;
      for (v15 = *(int *)(*v3 + 0xc); v15; v15 = *(int *)(v15 + 4)) {
        *(char *)(*v3 + 2) = *(char *)(*v3 + 2) + '\x01';
      }
    }
  }
  else if (v7) {
    if (*(char *)(v7 + 0x14)) {
      v8 = sub_82753e4(*(unsigned int *)(v7 + 8));
      if ((v8 == dat_8202c30) || (!v8))
        *v2 = *v2 | 4;
    }
    if (((*dat_8202c34) && (*(char *)(*dat_8202c34 + 3))) && (!sub_81ff084(0,0)))
      *v2 = *v2 | 1;
    v9 = *(unsigned int *)(v7 + 8);
    v17[0] = 1;
    if (!sub_82754a0(v9,v17))
      *v2 = *v2 | 2;
    if (sub_81ff2dc(0xfffffeff,0,0) != 3) { // branch-flip
      v18 = *dat_8202c50;
      v19 = dat_8202c50[1];
      v20 = dat_8202c50[2];
      v12 = sub_81ff740(0xfffffeff,&v18,2);
      v6 = dat_8202c54;
      v4 = dat_8202c40;
      v1 = dat_8202c24;
      if (v12) {
        *v2 = *v2 | 8;
        sub_8309260(v1,v6,1);
        sub_820c1e6(v4 + 8,&v18,6);
        v13 = sub_81fed7c(1,v4 + 8);
        *(unsigned int *)(v4 + 0x10) = *(unsigned int *)(v13 + 0x2c) | *(unsigned int *)(v13 + 0x20) | *(unsigned int *)(v13 + 0x18);
        sub_81ff6d4(v4 + 8);
        if (2 <= v12) {
          sub_820c1e6(v4 + 0x14,(int)&v19 + 2,6);
          v14 = sub_81fed7c(1,v4 + 0x14);
          *(unsigned int *)(v4 + 0x1c) = *(unsigned int *)(v14 + 0x2c) | *(unsigned int *)(v14 + 0x20) | *(unsigned int *)(v14 + 0x18);
          sub_81ff6d4(v4 + 0x14);
        }
      }
    }
    else {
      sub_8309260(dat_8202c24,dat_8202c38,0);
      v10 = sub_8248e14();
      if ((!v10) || (v11 = sub_81fed7c(1,v10), !v11))
        v11 = sub_81feca4(1);
      if (*(int *)(v11 + 0x20) << 0x17 <= -1) {
        sub_8309260(dat_8202c24,dat_8202c3c,0);
        v11 = sub_81fed7c(1,sub_821f59c(2));
      }
      v4 = dat_8202c40;
      *(unsigned int *)(dat_8202c40 + 0x10) = *(unsigned int *)(v11 + 0x2c) | *(unsigned int *)(v11 + 0x20) | *(unsigned int *)(v11 + 0x18);
      sub_820c1e6(v4 + 8,v11 + 0xc,6);
      sub_820c1e6(&v18,v11 + 0xc,6);
      v5 = dat_8202c44;
      v1 = dat_8202c24;
      v20 = 0xffffffff;
      *v2 = *v2 | 0x10;
      sub_8309260(v1,v5,1);
      sub_81ff3cc(&v18);
    }
    if ((!*v2) && (sub_81fa5c8() == 1))
      sub_81fa67c(2);
    sub_8309260(dat_8202c24,dat_8202c48,1,*v2); // warn: funcboundflow: fall-through reached the next function entry; truncating flow here
  }
}
