unsigned int sub_82512ac(struct_0 **a0,unsigned int a1,int a2,struct_0 *a3) // return-dupe, ternary
{
  unsigned int v1; // r0
  unsigned int v2; // r1
  unsigned int v3; // r2
  unsigned char v4; // r3
  struct_0 *v5; // r4
  unsigned short v6; // stack - 0x14
  char v7; // stack - 0x15
  unsigned short v8; // stack - 0x12
  
  switch(a1) {
    case 0:
      if (a2) { // branch-flip
        if (a2 != 1)
          return 1;
        sub_8309260(dat_8251460,dat_8251464,0);
        sub_81f79d0();
        v5 = *a0;
        v5->field_0x0 = 0;
        sub_82511b4(v5,1);
        sub_824079c(0,4,1,0x10,0,0,0,0);
      }
      else {
        sub_8309260(dat_8251460,dat_825145c);
        sub_81f79b0();
        *a0 = a3;
        v6 = a3->field_0x0;
        *(char *)&a3->field_0x0 = 0;
        v8 = a3->field_0x4;
        ((char *)&(*a0)->field_0x0)[1] = 0;
        (*a0)->field_0x4 = 0;
        sub_8251208(a0,&v6);
      }
      sub_824079c(0,4,1,0xf,0,0,0,0);
      return 1;
    case 1:
      if (a2 == 0x10) {
        v5 = *a0;
        sub_8309260(dat_8251460,dat_8251468,0);
        if (*(char *)&v5->field_0x0) {
          sub_8253972(5,0,4);
          return 1;
        }
        return 0;
      }
      if (a2 == 0xf) {
        sub_82536bc(0x1a);
        return 1;
      }
      if (a2 != 0x12)
        return 0;
      v5 = *a0;
      sub_8309260(dat_8251460,dat_825146c,1,(unsigned char)v5->field_0x6);
      v4 = v5->field_0x6 + 1;
      v5->field_0x6 = v4;
      v3 = (v5->field_0x4) ? (int)(unsigned int)v5->field_0x4 >> 2 : 7; // branch-flip
      if (v4 < v3) {
        sub_8251160(*a0);
        return 1;
      }
      sub_8309260(dat_8251460,dat_8251470,0);
      break;
    case 2:
      sub_8251a5c(&v7,&v6,a2);
      if (a3) // branch-flip
        v1 = a3->field_0x0;
      else {
        v1 = sub_82536b0((unsigned char)v7,(unsigned char)(char)v6);
      }
      if (v1 != 0x98)
        return 0;
      sub_825113c();
      break;
    case 6:
      if (((a2 != dat_8251474) || (a3 == NULL)) || (a3->field_0x2 <= 0xf))
        return 0;
      v2 = dat_8251478;
      goto label_82512d6;
    case 7:
      if ((((a2 != dat_825147c) || (!a3->field_0x6)) || (a3->field_0x7)) || ((!(sub_8221b84() & 0xffffffbf) && (sub_81ff2dc(0xfffffeff,0,0)))))
        return 0;
      v2 = dat_8251480;
label_82512d6:
      sub_8309260(dat_8251460,v2,0);
      sub_825113c();
      sub_8240758(a0,a0);
      return 0;
    case 0xe:
      if (!a2) {
        sub_8251208(a0,a3);
        return 1;
      }
      return 0;
    default:
      return 0;
    
  }
  sub_8240758(a0,a0);
  return 1;
}
