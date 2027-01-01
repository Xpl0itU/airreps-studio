#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t fn_0835b036(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
  int v1; // tmp
  unsigned int v2; // r0
  int v3; // r0
  
  v1 = (1 <= a3 - a0) ? a2 / 2 : -(a2 / 2); // branch-flip
  v3 = ((a3 - a0) * a1 + v1) / a2 + 0x40;
  v2 = UnsignedSaturate(v3,7);
  UnsignedDoesSaturate(v3,7);
  return v2 & 0xff;
}
