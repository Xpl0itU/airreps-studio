void sub_827801c(struct_0 *a0,unsigned int a1,unsigned int a2) // return-dupe
{
  int v1; // r5
  unsigned int v2; // r0
  unsigned short v3; // r3
  
  v1 = dat_8278100;
  sub_81fc310(dat_8278108,dat_8278104,2,a0,*(unsigned int *)(dat_8278100 + 0x18c),a1,a2);
  if (!a0)
    return;
  sub_81fc310(dat_8278108,dat_827810c,2,a0->field_0x14,*(int *)(v1 + 0x18c) != 0,a1,a2);
  if (a0 == *(struct_0 **)(v1 + 0x18c))
    sub_8277db4();
  if (*(int *)(v1 + 0x1bc)) {
    sub_82824b0(0,*(int *)(v1 + 0x1bc) + -0x13,dat_8278110,0x191);
    *(unsigned int *)(v1 + 0x1bc) = 0;
  }
  if ((*(int *)(v1 + 400)) && (a0 == *(struct_0 **)(v1 + 0x18c))) {
    sub_82824b0(0,*(int *)(v1 + 400) + -0x13,dat_8278110,0x196);
    *(unsigned int *)(v1 + 400) = 0;
  }
  a0->field_0x21 = 0;
  v3 = a0->field_0x14 & 0xffdf;
  a0->field_0x14 = v3;
  if ((int)((unsigned int)v3 << 0x10) <= -1) {
    sub_827a8a0(a0,5);
    sub_827a830(a0,5);
    if ((sub_8295434(a0)) && (!a0->field_0x4))
      sub_8282cb4(a0->field_0x16 | 0x100f0000,a0,4000,dat_8278114);
  }
  v2 = dat_8278118;
  if (a0 == *(struct_0 **)(v1 + 0x18c)) {
    *(unsigned int *)(v1 + 0x18c) = 0;
    sub_8272104(v2,5,0); // tail-call
  }
}
