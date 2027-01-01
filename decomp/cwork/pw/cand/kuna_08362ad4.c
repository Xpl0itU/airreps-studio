#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_08342ba0();
uint32_t ext_083561b8();
uint32_t ext_0835e6c4();
uint32_t ext_0835ea44();
uint32_t ext_08361e94();
uint32_t ext_08364094();
uint32_t ext_08366168();
uint32_t ext_083665a8();
uint32_t fn_08362ad4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)
{
  unsigned char v1; // tmp
  unsigned char v2; // tmp
  char v3; // tmp
  char v4; // tmp
  unsigned char v5; // tmp
  char v6; // tmp
  int v7; // r1
  unsigned int v8; // r2
  char v9; // r0
  unsigned char v10; // r1
  int v11; // r1
  unsigned int v12; // r2
  int v13; // r2
  unsigned int v14; // r2
  int v15; // r2
  char *v16; // r3
  struct_0 *v17; // r4
  struct_1 *v18; // r5
  int v19; // r6
  int v20; // r7
  int v21; // r8
  unsigned short *v22; // r9
  unsigned int v23; // r10
  int v24; // r10
  int v25; // r11
  unsigned int v26; // stack - 0x4
  
  v22 = *(unsigned short **)(v20 + 0x5a8);
  ((unsigned int *)a2)[1] = a3;
  v8 = 0x8362c9c;
  *(unsigned int *)(v20 + 0x5cc) = a3;
  v17->field_0xb4 = v8;
  v18->field_0x7 = v18->field_0x7 & 0xfe | (unsigned char)a3 & 1;
  v9 = ext_083665a8(*(unsigned char *)(v17->field_0xc + 8) & 1);
  v17->field_0x163 = v9;
  v1 = *(unsigned char *)(v17->field_0xc + 8);
  v17->field_0x164 = ext_083665a8((v1 & 3) >> 1);
  v23 = v18->field_0x7 & 1;
  v19 = (unsigned int)*v22 + (int)v22;
  v16 = &v17->field_0x10[0xd];
  if (v18->field_0x7 & 1) { // branch-flip
    v24 = (*(unsigned char *)((unsigned int)*(unsigned char *)(0x8362c8c + 2) * 0xf8 + v20 + 0x64b) & 0x10) ? 1 : 2; // branch-flip
    v23 = v24 + (unsigned int)*(unsigned short *)(v19 + 0x14);
    a4 = v16;
    ext_0835e6c4(v23 * 0x4e2,&v17->field_0x60,&a7,v16,a2,a3);
    v12 = v17->field_0x60 0x8362c94;
    v17->field_0x38 = a7 0x8362c94;
    v17->field_0x3c = 0;
    v17->field_0x60 = v12;
    v17->field_0x64 = 0;
    ext_0835ea44(&v17->field_0x38,&a7,&a5);
    v18->field_0x70 = a5;
    v18->field_0x6c = a6;
    v10 = ((unsigned char *)v22)[9];
    v16 = a4;
    if (v10 == 0xff) {
      v11 = v19;
      goto label_8362af4;
    }
  }
  else {
    v10 = *(unsigned char *)(v25 + 9);
    if (v10 == 0xff) {
      v11 = v19 + 6;
      goto label_8362af4;
    }
  }
  v11 = (*(uint32_t *)0x8362c98) + (unsigned int)v10 * 0x30;
label_8362af4:
  ext_08342ba0(v16,v11,6);
  if (!v21) {
    v13 = (unsigned int)*(unsigned char *)(0x8362c8c + 2) * 0xf8 + v20;
    *(unsigned int *)(v13 + 0x65c) = 0;
    ext_083561b8(v13 + 0x648);
  }
  v17->field_0x1 = 8;
  if (!*(short *)(v19 + 0x14)) {
    v17->field_0x2c = 1;
    v17->field_0x30 = 1;
  }
  v17->field_0xb0 = 0x3fb;
  v17->field_0x2 = 1;
  v17->field_0x98 = 0x848;
  v17->field_0x80 = (unsigned int)*(unsigned short *)(v19 + 0x16);
  v17->field_0x88 = *(unsigned short *)(v19 + 0x18);
  v17->field_0x8a = *(unsigned short *)(v19 + 0x1a);
  ext_0835e6c4((unsigned int)*(unsigned short *)(v19 + 0x16) * 0x1d4c,&v17->field_0x60,&v17->field_0x66[10]);
  v14 = *(unsigned char *)(v19 + 0x21) & 0x1f;
  v14 = v17->field_0x88 * v14 + v14;
  v17->field_0xa0 = (char)v14 + (char)(v14 / 0x25) * '\xdb';
  v17->field_0x9c = (unsigned int)v17->field_0x88 * v17->field_0x80 + v17->field_0x80;
  v17->field_0x8c = *(unsigned short *)(0x8362ca0 + (unsigned int)(*(unsigned char *)(v19 + 0x21) >> 5) * 2);
  v7 = 0x8362c88;
  v17->field_0x8e = (unsigned short)*(unsigned char *)(v19 + 0x13);
  v3 = *(char *)(v7 + 0x1f);
  v4 = *(char *)(v7 + 0x1e);
  v17->field_0x124 = 1;
  v15 = (int)(signed char)v3 + (int)(signed char)v4;
  v6 = (char)((unsigned int)((v15 - (v15 >> 0x1f)) * 0x800000) >> 0x18);
  v17->field_0x107 = v6;
  v17->field_0x108 = v6;
  v17->field_0x10d = v6;
  v17->field_0x10e = v6;
  v17->field_0x10c = v17->field_0x10c | 1;
  v17->field_0x106 = v17->field_0x106 | 1;
  v17->field_0x114 = v17->field_0x114 & 0x7f;
  v18->field_0x0 = *(unsigned int *)(v19 + 0xc);
  v18->field_0x4 = *(char *)(v19 + 0x10);
  v18->field_0x5 = *(char *)(v19 + 0x11);
  v18->field_0x6 = *(char *)(v19 + 0x12);
  *(char *)&v18->field_0xc = *(char *)(v19 + 0x1c);
  ((char *)&v18->field_0xc)[1] = *(char *)(v19 + 0x1d);
  ((char *)&v18->field_0xc)[2] = *(char *)(v19 + 0x1e);
  ((char *)&v18->field_0xc)[3] = *(char *)(v19 + 0x1f);
  v18->field_0x10 = *(char *)(v19 + 0x20);
  v2 = *(unsigned char *)(v19 + 0x21);
  v18->field_0x3c = 0x3fb;
  v5 = (unsigned char)(((unsigned int)v2 << 0x1b) >> 0x1b);
  v18->field_0x9 = v5;
  v18->field_0x8 = v5;
  ext_08364094();
  ext_08361e94(v26,v22);
  ext_08366168(1,0x8362ca4,4,(unsigned char)v17->field_0x0,v17->field_0x38,v17->field_0x3c,v18->field_0xa);
  ext_08366168(1,0x8362ca8,5,(unsigned char)v17->field_0x0,v23,(unsigned char)v18->field_0x11,(unsigned char)v18->field_0x10,v18->field_0xc);
}
