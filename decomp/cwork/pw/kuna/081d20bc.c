void sub_81d20bc(int a0)
{
  unsigned int v1; // stack - 0x34
  unsigned int v2; // r5
  unsigned int v3; // r6
  unsigned int v4; // r7
  unsigned int v5; // r8
  unsigned int v6; // r9
  unsigned int v7; // r0
  unsigned int v8; // stack - 0x2c
  unsigned int v9; // stack - 0x34
  unsigned int v10; // stack - 0x30
  unsigned int v11; // r4
  unsigned int v12; // r5
  unsigned int v13; // r6
  unsigned int v14; // r7
  unsigned int v15; // r8
  unsigned int v16; // r9
  unsigned int v17; // r10
  unsigned int v18; // r11
  unsigned int v19; // r2
  
  if (a0) { // branch-flip
    if (a0 != 1)
      return;
    sub_81d1588(0x328,1,7,1);
    sub_81d1588(0x32c,1,0,1);
    sub_81d1588(0x32c,1,1,1);
    sub_81d1588(0xe,1,1,1);
    sub_81d1588(0x19c,3,0,0);
    sub_81d1588(0x102,0x3f,5,5);
    sub_81d1588(0x112,0x3f,5,5);
    sub_81d1588(0x182,0x3f,5,5);
    sub_81d1588(0xc,1,0,1);
    sub_81d1f60((unsigned char)*dat_81d2354);
    sub_81d40b0(0);
    if (0xc81 <= (unsigned int)sub_81d49c4(1)) { // branch-flip
      sub_81d4978(1);
      sub_81d1588(0x32c,1,0,1);
      sub_81d1588(0x32c,1,1,1);
      sub_81d492e(0);
      v7 = 0;
    }
    else {
      sub_81d4978(0);
      sub_81d1588(0x32c,1,0,0);
      sub_81d1588(0x32c,1,1,0);
      sub_81d492e(1);
      v7 = 1;
    }
    sub_81d4922(v7);
    sub_81d1588(0x94,1,2,0);
    sub_81d1588(0x94,1,3,0);
    sub_81d208c();
    v8 = sub_81d11ec(0xc,0xffff,0);
    v9 = sub_81d11ec(0xe,0xffff,0);
    v10 = sub_81d11ec(0x12,0xffff,0);
    v11 = sub_81d11ec(0x84,0xffff,0);
    v12 = sub_81d11ec(0x92,0xffff,0);
    v13 = sub_81d11ec(0x9a,0xffff,0);
    v14 = sub_81d11ec(0x102,0xffff,0);
    v15 = sub_81d11ec(0x112,0xffff,0);
    v16 = sub_81d11ec(0x182,0xffff,0);
    v17 = sub_81d11ec(0x32c,0xffff,0);
    v18 = sub_81d11ec(0x608,0xffff,0);
    sub_8309260(dat_81d2350,dat_81d2358,0xc,v8,v9,v10,v11,v12,v13,v14,v15,v16,v17,v18,sub_81d11ec(0x60c,0xffff,0));
    v19 = 1;
  }
  else {
    v1 = sub_81d11ec(0x12,0xffff,0);
    v2 = sub_81d11ec(0x84,0xffff,0);
    v3 = sub_81d11ec(0x92,0xffff,0);
    v4 = sub_81d11ec(0x9a,0xffff,0);
    v5 = sub_81d11ec(0x32c,0xffff,0);
    v6 = sub_81d11ec(0x608,0xffff,0);
    sub_8309260(dat_81d2350,dat_81d234c,7,v1,v2,v3,v4,v5,v6,sub_81d11ec(0x60c,0xffff,0));
    v19 = 0;
  }
  sub_81d1588(0x86,1,v19,1); // tail-call
}
