#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081f79b0();
uint32_t ext_081f79d0();
uint32_t ext_081ff2dc();
uint32_t ext_08221b84();
uint32_t ext_08240758();
uint32_t ext_0824079c();
uint32_t ext_0825113c();
uint32_t ext_08251160();
uint32_t ext_082511b4();
uint32_t ext_08251208();
uint32_t ext_08251a5c();
uint32_t ext_082536b0();
uint32_t ext_082536bc();
uint32_t ext_08253972();
uint32_t ext_08309260();
uint32_t fn_082512ac(struct_0 **a0, uint32_t a1, uint32_t a2, struct_0 *a3)
{
  unsigned int v1; // r0
  unsigned int v2; // r1
  unsigned int v3; // r2
  unsigned char v4; // r3
  struct_0 *v5; // r4
  unsigned short v6; // stack - 0x14
  char v7; // stack - 0x15
  unsigned short v8; // stack - 0x12
  
  switch(a1) {
    case 0:
      if (a2) { // branch-flip
        if (a2 != 1)
          return 1;
        ext_08309260(0x8251460,0x8251464,0);
        ext_081f79d0();
        v5 = *a0;
        v5->field_0x0 = 0;
        ext_082511b4(v5,1);
        ext_0824079c(0,4,1,0x10,0,0,0,0);
      }
      else {
        ext_08309260(0x8251460,0x825145c);
        ext_081f79b0();
        *a0 = a3;
        v6 = a3->field_0x0;
        *(char *)&a3->field_0x0 = 0;
        v8 = a3->field_0x4;
        ((char *)&(*a0)->field_0x0)[1] = 0;
        (*a0)->field_0x4 = 0;
        ext_08251208(a0,&v6);
      }
      ext_0824079c(0,4,1,0xf,0,0,0,0);
      return 1;
    case 1:
      if (a2 == 0x10) {
        v5 = *a0;
        ext_08309260(0x8251460,0x8251468,0);
        if (*(char *)&v5->field_0x0) {
          ext_08253972(5,0,4);
          return 1;
        }
        return 0;
      }
      if (a2 == 0xf) {
        ext_082536bc(0x1a);
        return 1;
      }
      if (a2 != 0x12)
        return 0;
      v5 = *a0;
      ext_08309260(0x8251460,0x825146c,1,(unsigned char)v5->field_0x6);
      v4 = v5->field_0x6 + 1;
      v5->field_0x6 = v4;
      v3 = (v5->field_0x4) ? (int)(unsigned int)v5->field_0x4 >> 2 : 7; // branch-flip
      if (v4 < v3) {
        ext_08251160(*a0);
        return 1;
      }
      ext_08309260(0x8251460,0x8251470,0);
      break;
    case 2:
      ext_08251a5c(&v7,&v6,a2);
      if (a3) // branch-flip
        v1 = a3->field_0x0;
      else {
        v1 = ext_082536b0((unsigned char)v7,(unsigned char)(char)v6);
      }
      if (v1 != 0x98)
        return 0;
      ext_0825113c();
      break;
    case 6:
      if (((a2 != 0x8251474) || (a3 == NULL)) || (a3->field_0x2 <= 0xf))
        return 0;
      v2 = 0x8251478;
      goto label_82512d6;
    case 7:
      if ((((a2 != 0x825147c) || (!a3->field_0x6)) || (a3->field_0x7)) || ((!(ext_08221b84() & 0xffffffbf) && (ext_081ff2dc(0xfffffeff,0,0)))))
        return 0;
      v2 = 0x8251480;
label_82512d6:
      ext_08309260(0x8251460,v2,0);
      ext_0825113c();
      ext_08240758(a0,a0);
      return 0;
    case 0xe:
      if (!a2) {
        ext_08251208(a0,a3);
        return 1;
      }
      return 0;
    default:
      return 0;
    
  }
  ext_08240758(a0,a0);
  return 1;
}
