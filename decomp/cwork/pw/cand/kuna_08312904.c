#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t fn_08312904(uint32_t a0, uint32_t a1, uint32_t a2)
{
  short v1; // tmp
  int v2; // r4
  void *v3; // r8
  
  *(short *)(a0 * 2) = a0;
  v1 = *(short *)(a2 + a0 * 2);
  *(int *)(a1 * 2) = a2 * v2;
  *(short *)(v1 * 2) = v1;
  (*(void (*)(void))v3)(); // jump-as-call
}
