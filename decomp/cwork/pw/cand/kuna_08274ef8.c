#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t fn_08274ef8(uint32_t a0)
{
  if (*(unsigned short *)(0x8274f1c + 0x178) == a0)
    return 0x8274f1c + 0x174;
  if (*(unsigned short *)(0x8274f1c + 0x184) != a0)
    return 0;
  return 0x8274f1c + 0x180;
}
