#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081ca180();
uint32_t ext_081ca190();
uint32_t ext_08266298();
uint32_t fn_081ca000(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
  
  v2 = 0x81ca0d8;
  disableIRQinterrupts();
  (*(uint32_t *)0x81ca0d8) = 0x110;
  v2[1] = 0x81ca0dc;
  v2[0x21] = 0x81ca0e0;
  v2[3] = 0x81ca0e4;
  (*(uint32_t *)0x81ca0e8) = 0x40;
  ext_08266298();
  v4 = 0x81ca0f4;
  v3 = 0x81ca0f0;
  v14 = 0x81ca0f4[1];
  (*(uint32_t *)0x81ca0f4) = 0x81ca0ec;
  *v14 = 0x4200000;
  v4[2] = v3;
  v4[3] = 0;
  v1 = 0x81ca0d4;
  v12 = 0x81ca0f8;
  do {
    v13 = &v12[1];
    *v12 = 0;
    v12 = v13;
  } while (v13 < v1);
  v5 = ext_081ca190(0,v13,0x81ca0fc,0x81ca100);
  v6 = ext_081ca180(v5,0x81ca104,0x81ca108,0x81ca10c);
  v15 = ext_081ca180(v6,0x81ca110,0x81ca114,0x81ca118);
  v7 = ext_081ca190((int)v15,(int)(v15 >> 0x20),0x81ca11c,0x81ca120);
  v8 = ext_081ca180(v7,0x81ca124,0x81ca128,0x81ca12c);
  v9 = ext_081ca180(v8,0x81ca130,0x81ca134,0x81ca138);
  v10 = ext_081ca180(v9,0x81ca13c,0x81ca140,0x81ca144);
  v11 = ext_081ca180(v10,0x81ca148,0x81ca14c,0x81ca150);
  v16 = ext_081ca180(v11,0x81ca154,0x81ca158,0x81ca15c);
  v17 = ext_081ca190((int)v16,(int)(v16 >> 0x20),0x81ca0fc,0x81ca100);
  v18 = ext_081ca190((int)v17,(int)(v17 >> 0x20),0x81ca160,0x81ca164);
  v19 = ext_081ca190((int)v18,(int)(v18 >> 0x20),0x81ca168,0x81ca16c);
  ext_081ca190((int)v19,(int)(v19 >> 0x20),0x81ca170,0x81ca174);
  ((*(uint32_t *)0x81ca178))();
  ((*(uint32_t *)0x81ca17c))(); // jump-as-call
}
