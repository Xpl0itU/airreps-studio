#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t fn_0834ec1c(uint32_t a0, uint32_t a1, uint32_t a2)
{
  unsigned char v1; // tmp
  int v2; // r3
  
  v2 = 0x834ec48;
  v1 = *(unsigned char *)(0x834ec48 + 0x42);
  while (a2 = a2 + '\xff', a2 != '\xff') {
    if ((!*(char *)(v2 + (unsigned int)(unsigned char)(a2 + a1) + 0x44)) || (v1 == a0))
      *(char *)(v2 + (unsigned int)(unsigned char)(a2 + a1) + 0x44) = a0;
  }
}
