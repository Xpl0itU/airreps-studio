int sub_821e264(int a0,unsigned int a1,unsigned int a2)
{
  int v1; // r0
  int v2; // r4
  int v3; // r6
  int v4; // stack - 0x20
  
  for (v3 = 0; v3 != 6; v3 = v3 + 1) {
    if (*(int *)(v3 * 0x14 + dat_821e2c4) == a0) {
      v2 = dat_821e2c4 + v3 * 0x14;
      if (!v2) goto label_821e284;
      sub_8309260(dat_821e2cc,dat_821e2d4,3,a0,v2,v3,a2); // return-dupe
      return v2;
    }
  }
  v2 = 0;
label_821e284:
  v4 = a0;
  v1 = sub_8295e70(a0);
  sub_8309260(dat_821e2cc,dat_821e2c8,1,v1,v4,a1,a2);
  if (!v1)
    sub_8267e20(dat_821e2d0 + 0x40,dat_821e2d0,0x160);
  sub_8309260(dat_821e2cc,dat_821e2d4,3,a0,v2,v3,a2);
  return v2;
}
