#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_08346408();
uint32_t ext_083644d0();
uint32_t ext_08364508();
uint32_t ext_08366848();
uint32_t fn_0836457c(struct_0 *a0, uint32_t a1, uint32_t a2)
{
  unsigned char v1; // r3
  int v2; // r2
  unsigned short v3; // r0
  unsigned int v4; // r0
  int v5; // r0
  unsigned char v6; // r2
  int v7; // r2
  unsigned char v8; // r3
  unsigned int v9; // stack - 0x14
  unsigned int v10; // stack - 0x10
  
  v9 = CONCAT13(0xff,a1);
  a0->field_0xc = 0;
  v10 = a2;
  if (!a0->field_0x8)
    ext_08366848(0x83646b0,0x83646ac,0x125,0,a0);
  if (a0->field_0x4 == '\x01')
    return 0;
  if (0 <= (int)((unsigned int)a0->field_0xe << 0x1f))
    return 1;
  if (!*(char *)(0x83646b4 + 0x1a7c)) {
    v3 = 0;
    if (*(int *)(0x83646c0 + 0x2f0))
      v3 = ext_08346408();
    a0->field_0xc = v3;
    v5 = ext_083644d0(a0);
    a0->field_0xc = v3 & 2;
    v8 = (v5) ? 0xff : 5; // branch-flip
    goto label_83645f8;
  }
  v4 = ext_08346408();
  a0->field_0xc = (short)v4;
  if ((v4 & 0xffff) >> 8 & 0x20) { // branch-flip
    v9 = CONCAT13((unsigned char)((v4 << 0x16) >> 0x1a),(undefined3)v9);
    v5 = ext_083644d0(a0);
    v8 = 0xff;
  }
  else {
    v1 = a0->field_0xe;
    if ((v1 & 10) == 2) {
      a0->field_0xc = 0;
      if (0 <= *(int *)(0x83646c0 + 0x92c) << 0x10) { // branch-flip
        if (0 <= (int)((unsigned int)v1 << 0x1d)) {
          v5 = ext_08364508(a0,(int)&v9 + 3);
          v8 = (v5) ? 0xff : 5; // branch-flip
          goto label_83645d4;
        }
      }
      else {
        v9 = ((*(unsigned int *)(0x83646c0 + 0x92c) & 0x3fff) >> 8) << 0x18;
        a0->field_0xc = (unsigned short)(((*(unsigned int *)(0x83646c0 + 0x92c) & 0x3fff) >> 8) << 4) | 0x2002;
        a0->field_0xe = v1 | 0x40;
      }
    }
    v8 = 0xff;
    v5 = 1;
  }
label_83645d4:
  if ((int)((unsigned int)*(unsigned char *)&a0->field_0xc << 0x1e) <= -1) {
    v7 = (*(uint32_t *)0x83646b8) + (v9 >> 0x18) * 0x30;
    *(unsigned int *)(v7 + 6) = *(unsigned int *)a0->field_0xf;
    *(unsigned short *)(v7 + 10) = *(unsigned short *)&a0[1].field_0x0[3];
  }
label_83645f8:
  v6 = a0->field_0xe & 4;
  if (a0->field_0xe & 4)
    v6 = 1;
  *(unsigned char *)(a0->field_0x8 + 8) = v6;
  *(char *)(a0->field_0x8 + 9) = ((char *)&v9)[3];
  v2 = 0x83646bc;
  if ((!v5) && (v8 != 0xff)) {
    *(short *)(0x83646bc + (unsigned int)v8 * 2) = *(short *)(0x83646bc + (unsigned int)v8 * 2) + 1;
    *(short *)(v2 + 0x10) = *(short *)(v2 + 0x10) + 1;
  }
  return v5;
}
