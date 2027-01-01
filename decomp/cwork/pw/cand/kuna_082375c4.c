#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t fn_082375c4(uint32_t a0, uint32_t a1)
{
  unsigned short v1; // r4
  int v2; // r2
  int v3; // r3
  
  v3 = 0x82375f0;
  v2 = 0;
  while( true ) {
    if (v2 == 0x14)
      return 0;
    v1 = *(unsigned short *)(0x82375f0 + v2 * 8);
    if (v1 == a0) break;
    if (!v1) {
      *(short *)(0x82375f0 + v2 * 8) = a0;
      break;
    }
    v2 += 1;
  }
  v3 += v2 * 8;
  *(int *)(v3 + 4) = a1 + *(int *)(v3 + 4);
}
