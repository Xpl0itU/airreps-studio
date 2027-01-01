#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081cb184();
uint32_t ext_081fc270();
uint32_t ext_0827bcec();
uint32_t ext_0827bd10();
uint32_t ext_082832d0();
uint32_t ext_082832ec();
uint32_t ext_08285d08();
uint32_t ext_08285efc();
uint32_t ext_083064a6();
uint32_t ext_08309de0();
uint32_t fn_0828cc18(uint32_t a0, uint32_t a1)
{
  unsigned short v1; // r8
  int v2; // r0
  int v3; // r0
  int v4; // r0
  int v5; // r0
  unsigned int v6; // r4
  unsigned int v7; // r3
  int v8; // r7
  unsigned int v9; // stack - 0x1c
  
  if (a0) { // branch-flip
    v9 = a1;
    ext_082832d0();
    ext_081fc270(0x828ccf4,0x828ccf0,a0,a1,((unsigned int *)a0)[0xc],v9);
    if (((((unsigned int *)a0)[0xc] & 0xf8) != 8) || (!ext_08285efc(a0))) {
      ext_082832ec();
      return 0x828ccf8;
    }
    v2 = ext_083064a6(a1,0x828ccfc);
    if (v2) // branch-flip
      v7 = ((unsigned int *)a0)[0xc] | 0x20;
    else {
      v4 = ext_083064a6(a1,0x828cd04);
      if (v4) // branch-flip
        v7 = ((unsigned int *)a0)[0xc] | 0x40;
      else {
        v5 = ext_083064a6(a1,0x828cd08);
        if (!v5) {
          ext_082832ec();
          v6 = 0x828cd0c; // return-dupe
          return v6;
        }
        v7 = ((unsigned int *)a0)[0xc] | 0x80;
      }
    }
    ((unsigned int *)a0)[0xc] = v7;
    v1 = ext_081cb184(a1);
    v3 = ext_0827bcec(v1 + 6);
    v8 = v3 + 4;
    if (ext_0827bd10(v3)) { // branch-flip
      ext_08309de0(v8,a1,v1);
      *(char *)(v8 + (unsigned int)v1) = 0xd;
      ext_081fc270(0x828ccf4,0x828cd10,a0,v1,v8);
      v6 = ext_08285d08(a0,v8,(unsigned short)(v1 + 1));
      ext_082832ec();
    }
    else {
      ext_082832ec();
      v6 = 0x828cd00;
    }
  }
  else {
    v6 = 0x828cd0c;
  }
  return v6;
}
