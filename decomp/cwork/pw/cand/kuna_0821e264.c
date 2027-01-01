#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_08267e20();
uint32_t ext_08295e70();
uint32_t ext_08309260();
uint32_t fn_0821e264(uint32_t a0, uint32_t a1, uint32_t a2)
{
  int v1; // r0
  int v2; // r4
  int v3; // r6
  int v4; // stack - 0x20
  
  for (v3 = 0; v3 != 6; v3 = v3 + 1) {
    if (*(int *)(v3 * 0x14 + 0x821e2c4) == a0) {
      v2 = 0x821e2c4 + v3 * 0x14;
      if (!v2) goto label_821e284;
      ext_08309260(0x821e2cc,0x821e2d4,3,a0,v2,v3,a2); // return-dupe
      return v2;
    }
  }
  v2 = 0;
label_821e284:
  v4 = a0;
  v1 = ext_08295e70(a0);
  ext_08309260(0x821e2cc,0x821e2c8,1,v1,v4,a1,a2);
  if (!v1)
    ext_08267e20(0x821e2d0 + 0x40,0x821e2d0,0x160);
  ext_08309260(0x821e2cc,0x821e2d4,3,a0,v2,v3,a2);
  return v2;
}
