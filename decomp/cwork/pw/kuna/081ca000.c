void sub_81ca000(void)
{
  unsigned int *v1; // r2
  unsigned int *v2; // r0
  unsigned int v3; // r3
  unsigned int *v4; // r2
  unsigned int v5; // r0
  unsigned int v6; // r0
  unsigned int v7; // r0
  unsigned int v8; // r0
  unsigned int v9; // r0
  unsigned int v10; // r0
  unsigned int v11; // r0
  unsigned int *v12; // r1
  unsigned int *v13; // r1
  unsigned int *v14; // r2
  unsigned long long v15; // r1:r0
  unsigned long long v16; // r1:r0
  unsigned long long v17; // r1:r0
  unsigned long long v18; // r1:r0
  unsigned long long v19; // r1:r0
  
  v2 = dat_81ca0d8;
  disableIRQinterrupts();
  *dat_81ca0d8 = 0x110;
  v2[1] = dat_81ca0dc;
  v2[0x21] = dat_81ca0e0;
  v2[3] = dat_81ca0e4;
  *dat_81ca0e8 = 0x40;
  sub_8266298();
  v4 = dat_81ca0f4;
  v3 = dat_81ca0f0;
  v14 = &dat_81ca0f4[1];
  *dat_81ca0f4 = dat_81ca0ec;
  *v14 = 0x4200000;
  v4[2] = v3;
  v4[3] = 0;
  v1 = dat_81ca0d4;
  v12 = dat_81ca0f8;
  do {
    v13 = &v12[1];
    *v12 = 0;
    v12 = v13;
  } while (v13 < v1);
  v5 = sub_81ca190(0,v13,dat_81ca0fc,dat_81ca100);
  v6 = sub_81ca180(v5,dat_81ca104,dat_81ca108,dat_81ca10c);
  v15 = sub_81ca180(v6,dat_81ca110,dat_81ca114,dat_81ca118);
  v7 = sub_81ca190((int)v15,(int)(v15 >> 0x20),dat_81ca11c,dat_81ca120);
  v8 = sub_81ca180(v7,dat_81ca124,dat_81ca128,dat_81ca12c);
  v9 = sub_81ca180(v8,dat_81ca130,dat_81ca134,dat_81ca138);
  v10 = sub_81ca180(v9,dat_81ca13c,dat_81ca140,dat_81ca144);
  v11 = sub_81ca180(v10,dat_81ca148,dat_81ca14c,dat_81ca150);
  v16 = sub_81ca180(v11,dat_81ca154,dat_81ca158,dat_81ca15c);
  v17 = sub_81ca190((int)v16,(int)(v16 >> 0x20),dat_81ca0fc,dat_81ca100);
  v18 = sub_81ca190((int)v17,(int)(v17 >> 0x20),dat_81ca160,dat_81ca164);
  v19 = sub_81ca190((int)v18,(int)(v18 >> 0x20),dat_81ca168,dat_81ca16c);
  sub_81ca190((int)v19,(int)(v19 >> 0x20),dat_81ca170,dat_81ca174);
  (*dat_81ca178)();
  (*dat_81ca17c)(); // jump-as-call
}
