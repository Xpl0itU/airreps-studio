#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_08221b84();
uint32_t ext_0825cdb4();
uint32_t ext_0825f71a();
uint32_t ext_0825fa68();
uint32_t ext_08309260();
uint32_t fn_0825fa8c(uint32_t a0, uint32_t a1)
{
  unsigned int v1; // r0
  char *v2; // r4
  unsigned int v3; // r1
  int v4; // r0
  unsigned int v5; // r1
  
  if (ext_0825cdb4(a0,a1)) { // branch-flip
    v4 = ext_08221b84();
    v2 = 0x825faf8;
    if (v4 != 0x40) // branch-flip
      v5 = 0x825faf4;
    else {
      if (!(*(uint32_t *)0x825faf8)) {
        if (0x825faf8[3]) {
          0x825faf8[3] = '\0';
          ext_0825f71a(7);
        }
        v2[1] = '\0';
        v3 = 0x825fb00;
        v1 = 0x825faf0;
        v2[2] = '\x01';
        ext_08309260(v1,v3,1,a0);
        ext_0825fa68(1,a0); // tail-call
        return 0;
      }
      v5 = 0x825fafc;
    }
  }
  else {
    v5 = 0x825faec;
  }
  ext_08309260(0x825faf0,v5,0); // tail-call
}
