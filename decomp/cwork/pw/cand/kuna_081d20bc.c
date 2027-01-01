#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081d11ec();
uint32_t ext_081d1588();
uint32_t ext_081d1f60();
uint32_t ext_081d208c();
uint32_t ext_081d40b0();
uint32_t ext_081d4922();
uint32_t ext_081d492e();
uint32_t ext_081d4978();
uint32_t ext_081d49c4();
uint32_t ext_08309260();
uint32_t fn_081d20bc(uint32_t a0)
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
      return 0;
    ext_081d1588(0x328,1,7,1);
    ext_081d1588(0x32c,1,0,1);
    ext_081d1588(0x32c,1,1,1);
    ext_081d1588(0xe,1,1,1);
    ext_081d1588(0x19c,3,0,0);
    ext_081d1588(0x102,0x3f,5,5);
    ext_081d1588(0x112,0x3f,5,5);
    ext_081d1588(0x182,0x3f,5,5);
    ext_081d1588(0xc,1,0,1);
    ext_081d1f60((unsigned char)(*(uint32_t *)0x81d2354));
    ext_081d40b0(0);
    if (0xc81 <= (unsigned int)ext_081d49c4(1)) { // branch-flip
      ext_081d4978(1);
      ext_081d1588(0x32c,1,0,1);
      ext_081d1588(0x32c,1,1,1);
      ext_081d492e(0);
      v7 = 0;
    }
    else {
      ext_081d4978(0);
      ext_081d1588(0x32c,1,0,0);
      ext_081d1588(0x32c,1,1,0);
      ext_081d492e(1);
      v7 = 1;
    }
    ext_081d4922(v7);
    ext_081d1588(0x94,1,2,0);
    ext_081d1588(0x94,1,3,0);
    ext_081d208c();
    v8 = ext_081d11ec(0xc,0xffff,0);
    v9 = ext_081d11ec(0xe,0xffff,0);
    v10 = ext_081d11ec(0x12,0xffff,0);
    v11 = ext_081d11ec(0x84,0xffff,0);
    v12 = ext_081d11ec(0x92,0xffff,0);
    v13 = ext_081d11ec(0x9a,0xffff,0);
    v14 = ext_081d11ec(0x102,0xffff,0);
    v15 = ext_081d11ec(0x112,0xffff,0);
    v16 = ext_081d11ec(0x182,0xffff,0);
    v17 = ext_081d11ec(0x32c,0xffff,0);
    v18 = ext_081d11ec(0x608,0xffff,0);
    ext_08309260(0x81d2350,0x81d2358,0xc,v8,v9,v10,v11,v12,v13,v14,v15,v16,v17,v18,ext_081d11ec(0x60c,0xffff,0));
    v19 = 1;
  }
  else {
    v1 = ext_081d11ec(0x12,0xffff,0);
    v2 = ext_081d11ec(0x84,0xffff,0);
    v3 = ext_081d11ec(0x92,0xffff,0);
    v4 = ext_081d11ec(0x9a,0xffff,0);
    v5 = ext_081d11ec(0x32c,0xffff,0);
    v6 = ext_081d11ec(0x608,0xffff,0);
    ext_08309260(0x81d2350,0x81d234c,7,v1,v2,v3,v4,v5,v6,ext_081d11ec(0x60c,0xffff,0));
    v19 = 0;
  }
  ext_081d1588(0x86,1,v19,1); // tail-call
}
