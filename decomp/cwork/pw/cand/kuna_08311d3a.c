#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t fn_08311d3a(uint32_t a0, uint32_t a1, uint32_t a2)
{
  int v1; // r4
  int v2; // r4
  unsigned short v3; // r5
  int v4; // r7
  void *v5; // r11
  
  *(unsigned short *)(a0 + a1) = v3;
  v2 = a2 * v1;
  *(short *)(v4 + v2) = a2;
  *(char *)(v2 + 0x11) = v3;
  *(short *)(v2 + a0) = a0;
  (*(void (*)(void))v5)(); // jump-as-call
}
