#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081fc310();
uint32_t ext_08272104();
uint32_t ext_08277db4();
uint32_t ext_0827a830();
uint32_t ext_0827a8a0();
uint32_t ext_082824b0();
uint32_t ext_08282cb4();
uint32_t ext_08295434();
uint32_t fn_0827801c(struct_0 *a0, uint32_t a1, uint32_t a2)
{
  int v1; // r5
  unsigned int v2; // r0
  unsigned short v3; // r3
  
  v1 = 0x8278100;
  ext_081fc310(0x8278108,0x8278104,2,a0,*(unsigned int *)(0x8278100 + 0x18c),a1,a2);
  if (!a0)
    return 0;
  ext_081fc310(0x8278108,0x827810c,2,a0->field_0x14,*(int *)(v1 + 0x18c) != 0,a1,a2);
  if (a0 == *(struct_0 **)(v1 + 0x18c))
    ext_08277db4();
  if (*(int *)(v1 + 0x1bc)) {
    ext_082824b0(0,*(int *)(v1 + 0x1bc) + -0x13,0x8278110,0x191);
    *(unsigned int *)(v1 + 0x1bc) = 0;
  }
  if ((*(int *)(v1 + 400)) && (a0 == *(struct_0 **)(v1 + 0x18c))) {
    ext_082824b0(0,*(int *)(v1 + 400) + -0x13,0x8278110,0x196);
    *(unsigned int *)(v1 + 400) = 0;
  }
  a0->field_0x21 = 0;
  v3 = a0->field_0x14 & 0xffdf;
  a0->field_0x14 = v3;
  if ((int)((unsigned int)v3 << 0x10) <= -1) {
    ext_0827a8a0(a0,5);
    ext_0827a830(a0,5);
    if ((ext_08295434(a0)) && (!a0->field_0x4))
      ext_08282cb4(a0->field_0x16 | 0x100f0000,a0,4000,0x8278114);
  }
  v2 = 0x8278118;
  if (a0 == *(struct_0 **)(v1 + 0x18c)) {
    *(unsigned int *)(v1 + 0x18c) = 0;
    ext_08272104(v2,5,0); // tail-call
  }
}
