#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t fn_081ff7fc(uint32_t a0, uint32_t a1, uint32_t a2)
{
  int *v1; // r6
  void (*v2)(unsigned int,unsigned int,unsigned int); // r3
  int v3; // r4
  
  v1 = 0x81ff82c;
  for (v3 = 0; v3 != 7; v3 = v3 + 1) {
    v2 = *(void (**)(unsigned int,unsigned int,unsigned int))(*v1 + (v3 + 0x24) * 4);
    if (v2)
      (*v2)(a0,a1,a2);
  }
}
