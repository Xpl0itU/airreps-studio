#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_08308e10();
uint32_t ext_08309510();
uint32_t fn_082f91f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
  int *v1; // r4
  int v2; // r0
  
  v1 = 0x82f9214;
  v2 = (*(uint32_t *)0x82f9214);
  if (!v2) {
    while (v2 = *v1, !v2) {
      ext_08309510(1);
    }
  }
  ext_08308e10(v2,0xffffffff); // tail-call
}
