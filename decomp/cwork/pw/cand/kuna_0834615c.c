#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_083460a8();
uint32_t fn_0834615c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, unsigned int *a4)
{
  unsigned int *v1; // r4
  unsigned int *v2; // r5
  unsigned int v3 [21]; // stack - 0x68
  char v4 [16]; // stack - 0x88
  unsigned int *v5; // stack - 0x78
  int v6; // stack - 0x74
  unsigned int v7; // stack - 0x70
  
  if (0x15 <= a3)
    return 0;
  v5 = v3;
  v6 = a3 << 2;
  v1 = a4;
  v2 = v5;
  while (v1 != &a4[a3]) {
    *v2 = *v1;
    v1 = &v1[1];
    v2 = &v2[1];
  }
  v7 = 0;
  ext_083460a8(a0,a1,0x11,a2,v4);
}
