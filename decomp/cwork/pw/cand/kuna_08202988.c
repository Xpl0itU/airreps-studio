#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081fa5c8();
uint32_t ext_081fa67c();
uint32_t ext_081fe83c();
uint32_t ext_081feca4();
uint32_t ext_081fed7c();
uint32_t ext_081ff084();
uint32_t ext_081ff2dc();
uint32_t ext_081ff3cc();
uint32_t ext_081ff6d4();
uint32_t ext_081ff740();
uint32_t ext_081ff8f0();
uint32_t ext_0820c1e6();
uint32_t ext_0821f59c();
uint32_t ext_08221b84();
uint32_t ext_08221b9c();
uint32_t ext_08248e14();
uint32_t ext_082753e4();
uint32_t ext_082754a0();
uint32_t ext_08309260();
uint32_t fn_08202988(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
  unsigned int v1; // r0
  unsigned char *v2; // r4
  int *v3; // r3
  int v4; // r7
  unsigned int v5; // r1
  unsigned int v6; // r1
  int v7; // r0
  int v8; // r0
  unsigned int v9; // r0
  int v10; // r0
  int v11; // r0
  unsigned int v12; // r0
  int v13; // r0
  int v14; // r0
  int v15; // r2
  char v16 [8]; // stack - 0x2c
  char v17 [4]; // stack - 0x30
  unsigned int v18; // stack - 0x24
  unsigned int v19; // stack - 0x20
  unsigned int v20; // stack - 0x1c
  
  ext_08309260(0x8202c24,0x8202c28,3,a1,a2,a3);
  if (!ext_081ff2dc(0x100,v16,1))
    return 0;
  v7 = ext_081fed7c(1,v16);
  v4 = 0x8202c40;
  v2 = 0x8202c2c;
  if (a2 != 1) { // branch-flip
    if ((a2 == 2) && (v7)) {
      if (a3) {
        ext_08309260(0x8202c24,0x8202c5c,0);
        ext_081fe83c();
        if (*(int *)(v4 + 0x10)) {
          ext_08309260(0x8202c24,0x8202c60,0);
          ext_081ff8f0(v4 + 8);
        }
        if (*(int *)(v4 + 0x1c)) {
          ext_08309260(0x8202c24,0x8202c64,0);
          ext_081ff8f0(0x8202c68);
        }
      }
      ext_08221b9c(); // warn: funcboundflow: fall-through reached the next function entry; truncating flow here
      ext_081ff084(0,0xff);
      if (ext_08221b84() == 0x40) {
        v17[0] = 0;
        ext_082754a0(*(unsigned int *)(v7 + 8),v17);
        v9 = *(unsigned int *)(v7 + 8);
        ext_08309260(0x8202c24,0x8202c58,1,ext_082754a0(v9,v17));
        ext_081ff084(0xff,0xff);
      }
      v3 = 0x8202c34;
      *(char *)((*(uint32_t *)0x8202c34) + 2) = 0;
      for (v15 = *(int *)(*v3 + 0xc); v15; v15 = *(int *)(v15 + 4)) {
        *(char *)(*v3 + 2) = *(char *)(*v3 + 2) + '\x01';
      }
    }
  }
  else if (v7) {
    if (*(char *)(v7 + 0x14)) {
      v8 = ext_082753e4(*(unsigned int *)(v7 + 8));
      if ((v8 == 0x8202c30) || (!v8))
        *v2 = *v2 | 4;
    }
    if ((((*(uint32_t *)0x8202c34)) && (*(char *)((*(uint32_t *)0x8202c34) + 3))) && (!ext_081ff084(0,0)))
      *v2 = *v2 | 1;
    v9 = *(unsigned int *)(v7 + 8);
    v17[0] = 1;
    if (!ext_082754a0(v9,v17))
      *v2 = *v2 | 2;
    if (ext_081ff2dc(0xfffffeff,0,0) != 3) { // branch-flip
      v18 = (*(uint32_t *)0x8202c50);
      v19 = 0x8202c50[1];
      v20 = 0x8202c50[2];
      v12 = ext_081ff740(0xfffffeff,&v18,2);
      v6 = 0x8202c54;
      v4 = 0x8202c40;
      v1 = 0x8202c24;
      if (v12) {
        *v2 = *v2 | 8;
        ext_08309260(v1,v6,1);
        ext_0820c1e6(v4 + 8,&v18,6);
        v13 = ext_081fed7c(1,v4 + 8);
        *(unsigned int *)(v4 + 0x10) = *(unsigned int *)(v13 + 0x2c) | *(unsigned int *)(v13 + 0x20) | *(unsigned int *)(v13 + 0x18);
        ext_081ff6d4(v4 + 8);
        if (2 <= v12) {
          ext_0820c1e6(v4 + 0x14,(int)&v19 + 2,6);
          v14 = ext_081fed7c(1,v4 + 0x14);
          *(unsigned int *)(v4 + 0x1c) = *(unsigned int *)(v14 + 0x2c) | *(unsigned int *)(v14 + 0x20) | *(unsigned int *)(v14 + 0x18);
          ext_081ff6d4(v4 + 0x14);
        }
      }
    }
    else {
      ext_08309260(0x8202c24,0x8202c38,0);
      v10 = ext_08248e14();
      if ((!v10) || (v11 = ext_081fed7c(1,v10), !v11))
        v11 = ext_081feca4(1);
      if (*(int *)(v11 + 0x20) << 0x17 <= -1) {
        ext_08309260(0x8202c24,0x8202c3c,0);
        v11 = ext_081fed7c(1,ext_0821f59c(2));
      }
      v4 = 0x8202c40;
      *(unsigned int *)(0x8202c40 + 0x10) = *(unsigned int *)(v11 + 0x2c) | *(unsigned int *)(v11 + 0x20) | *(unsigned int *)(v11 + 0x18);
      ext_0820c1e6(v4 + 8,v11 + 0xc,6);
      ext_0820c1e6(&v18,v11 + 0xc,6);
      v5 = 0x8202c44;
      v1 = 0x8202c24;
      v20 = 0xffffffff;
      *v2 = *v2 | 0x10;
      ext_08309260(v1,v5,1);
      ext_081ff3cc(&v18);
    }
    if ((!*v2) && (ext_081fa5c8() == 1))
      ext_081fa67c(2);
    ext_08309260(0x8202c24,0x8202c48,1,*v2); // warn: funcboundflow: fall-through reached the next function entry; truncating flow here
  }
}
