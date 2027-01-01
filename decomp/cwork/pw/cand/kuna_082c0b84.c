#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_08267dd4();
uint32_t fn_082c0b84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
  unsigned int v1; // r3
  
  if (a0 == 0x1d)
    return 0xd;
  if (0x1e <= a0) { // branch-flip
    v1 = a0 - 0x36 & 0xff;
    if (v1 <= 7) {
      v1 = 0x82c0bcc;
      switch(a0 - 0x36) {
        case 0:
          return 0x26;
        case 1:
          return 0x37;
        case 6:
          return 0x2c;
        case 7:
          return 0x3d;
        
      }
    }
  }
  else {
    if (a0 == 7)
      return 2;
    v1 = a3; // branch-flip
    if (8 <= a0) {
      if (a0 == 0x17)
        return 7;
      if (a0 == 0x1c)
        return 0xc;
    }
    else {
      if (a0 == 5)
        return 0;
      if (a0 == 6)
        return 1;
    }
  }
  ext_08267dd4(0x82c0c0c,0x82c0c08,0x32b,v1,a3);
  return 0;
}
