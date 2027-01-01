#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_083472b8();
uint32_t ext_0834aa1a();
uint32_t fn_0835b754(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
  unsigned short v1; // r2
  int v2; // r4
  int v3; // r0
  unsigned int v4; // r0
  int v5; // r0
  int v6; // r3
  int v7; // r5
  
  v2 = 0x835b7e4;
  v3 = *(int *)(0x835b7e4 + 0x228);
  v7 = *(int *)(0x835b7e8 + 0x104);
  v6 = v3 + 1;
  if (v6) {
    if (!ext_0834aa1a(v3,v7,a2,v6,a3))
      return 1;
    *(unsigned int *)(v2 + 0x228) = 0xffffffff;
  }
  if ((!(*(uint32_t *)0x835b7ec)) || (!*(int *)(v2 + 0x22c))) {
    *(int *)(v2 + 0x224) = v7;
    return 0;
  }
  v4 = *(unsigned int *)(v2 + 0x224);
  if (!ext_0834aa1a(v4,v7))
    return 1;
  v1 = *(unsigned short *)(*(int *)(v2 + 0x101c) + 0x1a);
  if ((((v1 == 0) || (((*(unsigned int *)(*(int *)(v2 + 0x101c) + 0x20) / 1000 & 0xffff) * 7) / 10 < (unsigned int)v1)) && (!*(char *)(*(int *)(v2 + 0x22c) + 0x185))) && (v5 = ext_083472b8(0x835b7f0), !v5))
    return 0;
  *(unsigned int *)(v2 + 0x224) = v7 + 0x60U & 0xfffffff;
  return 1;
}
