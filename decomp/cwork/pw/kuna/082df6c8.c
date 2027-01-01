void sub_82df6c8(unsigned short *a0) // return-dupe
{
  unsigned short v1; // r5
  unsigned char v2; // r0
  unsigned char v3; // tmp
  bool v4; // r7
  bool v5; // tmp
  bool v6; // tmp
  int v7; // r6
  int v8; // r11
  unsigned int v9; // r0
  int v10; // r9
  unsigned int v11; // r0
  int v12; // r0
  int v13; // r0
  int v14; // r0
  unsigned char v15; // r11
  unsigned int v16; // r1
  int v17; // stack - 0x2c
  char *v18; // r4
  int v19; // r9
  int v20; // r10
  int v21; // r10
  
  v10 = dat_82df994;
  v7 = dat_82df960;
  v1 = *a0;
  v18 = *(char **)(dat_82df960 + 0x22c);
  v15 = 0;
  *dat_82df964 = 0xffffffff;
  v6 = 0;
  v4 = 0;
  for (v20 = v10 + -0x450; v8 = dat_82df97c, v20 != v10; v20 = v20 + 0x170) {
    if ((((*(char *)(v20 + 9) == '\b') || (*(char *)(v20 + 9) == '\x01')) && (v2 = *(unsigned char *)(v20 + 8), ((unsigned char *)a0)[v1 + 0xe] != v2)) && ((unsigned char *)a0)[v1 + 0xf] != v2 && (((unsigned char *)a0)[v1 + 0x10] != v2)) {
      v15 += 1;
      if (2 <= v15) {
        sub_82dabb8(v18,2);
        sub_8309150(*(unsigned int *)((int)a0 + v1 + 4));
        if (*(int *)&v18[0x11c]) {
          sub_81fd344(0,dat_82df970);
          v11 = *(unsigned int *)&v18[0x11c];
          *dat_82df96c = *dat_82df96c + -1;
          sub_830a070(v11);
          sub_8309150(*(unsigned int *)&v18[0x11c]);
          *(unsigned int *)&v18[0x11c] = 0;
        }
        if (*(int *)&v18[0x138]) {
          sub_830a070(*(int *)&v18[0x138]);
          sub_8309150(*(unsigned int *)&v18[0x138]);
          *(unsigned int *)&v18[0x138] = 0;
        }
        sub_81fd344(1,dat_82df974,0); // tail-call
        return;
      }
      v12 = dat_82df978 + (unsigned int)v2 * 0xc;
      v4 = *(char *)(v20 + 0xb7) == '\0';
      if (sub_8309530(v12)) // branch-flip
        v6 = 1;
      else {
        v13 = dat_82df97c + (unsigned int)*(unsigned char *)(v20 + 8) * 0xc;
        if (sub_8309530(v13))
          v6 = 1;
      }
    }
  }
  v19 = dat_82df960;
  for (v21 = 0; v21 != 5; v21 = v21 + 1) {
    if ((*(unsigned char *)(v19 + 0x57b) & 5) && (((*(int *)(v19 + 0x674) || (v14 = dat_82df978 + (unsigned int)*(unsigned char *)(v19 + 0x578) * 0xc, sub_8309530(v14))) || (v3 = *(unsigned char *)(v19 + 0x578), sub_8309530(v8 + (unsigned int)v3 * 0xc))))) {
      if ((*v18 != *(char *)(v21 * 0x1b4 + v7 + 0x578)) && (*(char *)(v7 + 0x100e)))
        sub_82d5cdc();
      v5 = 1;
      goto label_82df70a;
    }
    v19 += 0x1b4;
  }
  v5 = 0;
label_82df70a:
  if (*(char *)(v7 + 0x297)) { // branch-flip
    sub_82d5d0c();
    v16 = 2;
  }
  else {
    if (!v5 && !*dat_82df980 && !v4 && !v6) {
      sub_82d5d0c();
      if (*(int *)&v18[0x11c]) {
        sub_81fd344(0,dat_82df984,0);
        v11 = *(unsigned int *)&v18[0x11c];
        *dat_82df96c = *dat_82df96c + -1;
        sub_830a070(v11);
        sub_8309150(*(unsigned int *)&v18[0x11c]);
        *(unsigned int *)&v18[0x11c] = 0;
      }
      v17 = *(int *)&v18[0x138];
      if (v17) {
        *dat_82df988 = *dat_82df988 + '\xff';
        sub_81fd344(1,dat_82df98c,2,v17,sub_8309170(v17));
        sub_830a070(*(unsigned int *)&v18[0x138]);
        sub_8309150(*(unsigned int *)&v18[0x138]);
        *(unsigned int *)&v18[0x138] = 0;
      }
      *(unsigned int *)(v7 + 0x2f8) = *(unsigned int *)((int)a0 + v1 + 4);
      v9 = dat_82df990;
      *(char *)(v7 + 0x304) = 1;
      sub_8309de0(v9,(int)a0 + v1 + 8,6);
      *(char *)(v7 + 0x319) = ((char *)a0)[v1 + 0xe];
      *(char *)(v7 + 0x31a) = ((char *)a0)[v1 + 0xf];
      *(char *)(v7 + 0x31b) = ((char *)a0)[v1 + 0x10];
      goto label_82df726;
    }
    v16 = 1;
  }
  sub_82dabb8(v18,v16);
  sub_8309150(*(unsigned int *)((int)a0 + v1 + 4));
label_82df726:
  if (*(int *)&v18[0x11c]) {
    sub_81fd344(0,dat_82df968);
    v11 = *(unsigned int *)&v18[0x11c];
    *dat_82df96c = *dat_82df96c + -1;
    sub_830a070(v11);
    sub_8309150(*(unsigned int *)&v18[0x11c]);
    *(unsigned int *)&v18[0x11c] = 0;
  }
  if (!*(int *)&v18[0x138])
    return;
  sub_830a070(*(int *)&v18[0x138]);
  sub_8309150(*(unsigned int *)&v18[0x138]);
  *(unsigned int *)&v18[0x138] = 0;
}
