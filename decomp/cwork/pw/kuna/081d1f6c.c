void sub_81d1f6c(void)
{
  int *v1; // r5
  int v2; // r3
  int v3; // r4
  unsigned int v4; // r6
  int v5; // stack - 0x14
  
  v1 = dat_81d1fcc;
  v3 = 0;
  v5 = 0;
  sub_830a0c0(1,&v5);
  v2 = *v1;
  v4 = v5 - v2;
  if (v2) { // branch-flip
    if (v4 <= 29999) {
      v3 = (v2 + 30000) - v5;
      sub_8308fc0(v4);
    }
  }
  else {
    v3 = 0;
  }
  sub_81d1588(0xe,1,4);
  sub_81d1f60((unsigned char)*dat_81d1fd0);
  sub_8309260(dat_81d1fd8,dat_81d1fd4,4,*v1,v5,v4,v3);
}
