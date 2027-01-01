void sub_825fa8c(unsigned int a0,unsigned int a1)
{
  unsigned int v1; // r0
  char *v2; // r4
  unsigned int v3; // r1
  int v4; // r0
  unsigned int v5; // r1
  
  if (sub_825cdb4(a0,a1)) { // branch-flip
    v4 = sub_8221b84();
    v2 = dat_825faf8;
    if (v4 != 0x40) // branch-flip
      v5 = dat_825faf4;
    else {
      if (!*dat_825faf8) {
        if (dat_825faf8[3]) {
          dat_825faf8[3] = '\0';
          sub_825f71a(7);
        }
        v2[1] = '\0';
        v3 = dat_825fb00;
        v1 = dat_825faf0;
        v2[2] = '\x01';
        sub_8309260(v1,v3,1,a0);
        sub_825fa68(1,a0); // tail-call
        return;
      }
      v5 = dat_825fafc;
    }
  }
  else {
    v5 = dat_825faec;
  }
  sub_8309260(dat_825faf0,v5,0); // tail-call
}
