unsigned int sub_8216b64(char *a0,unsigned int a1,unsigned int a2,unsigned int a3)
{
  char v1; // r4
  short v2; // r3
  unsigned int v3; // r0
  unsigned int v4; // r1
  unsigned int v5; // r1
  int v6; // r2
  char v7; // r3
  int v8; // r3
  
  v8 = *(int *)(sub_82186b0() + 4);
  if (!v8) {
    sub_83063fe(&a0[1],dat_8216bfc);
    v3 = dat_8216c00;
    *a0 = 5;
    return v3;
  }
  v1 = *(char *)(v8 + 0x4c);
  if (v1) { // branch-flip
    if (v1 != '\x02') {
      if (v1 != '\xff')
        return 0;
      v6 = *(int *)(v8 + 0x4f);
      v2 = *(short *)(v8 + 0x53);
      if ((v6 != 0x12d) || (v2 != 0xaa)) {
        if ((v6 != 0x53a) || (v2 != 0x4c35)) {
          if ((v6 != 0x8a9) || (v2 != 1))
            return 0;
          v5 = dat_8216bf8;
        }
        else {
          v5 = dat_8216bf4;
        }
      }
      else {
        v5 = dat_8216bf0;
      }
      sub_83063fe(&a0[1],v5,v6,(unsigned short)v2,a3);
      v7 = 5;
      goto label_8216b80;
    }
    v4 = dat_8216bec;
  }
  else {
    v4 = dat_8216be8;
  }
  sub_83063fe(&a0[1],v4);
  v7 = 4;
label_8216b80:
  *a0 = v7;
  return 0;
}
