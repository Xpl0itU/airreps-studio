#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t fn_083139d0(uint32_t a0, uint32_t a1, uint32_t a2)
{
  int v1; // r6
  void *v2; // r11
  
  *(char *)(a0 + a1) = a1;
  *(char *)(a0 + v1 * 2) = a1;
  (*(void (*)(int,unsigned int,int,int))v2)(a0,0x8313aec,a2,(int)(signed char)*(char *)(a2 + v1 * 2 + -0x4f)); // jump-as-call
}
