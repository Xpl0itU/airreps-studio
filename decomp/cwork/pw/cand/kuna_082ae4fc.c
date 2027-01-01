#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_08267dd4();
uint32_t ext_0829b5b2();
uint32_t ext_082d11a0();
uint32_t ext_08309de0();
uint32_t fn_082ae4fc(uint32_t a0)
{
  char v1; // r2
  unsigned short v2; // r3
  unsigned short *v3; // r0
  char v4; // r3
  char v5; // r3
  
  v3 = (unsigned short *)ext_0829b5b2(0xff,4,0x12);
  if (!v3)
    return 0;
  v2 = *v3;
  ((char *)v3)[v2] = 3;
  v1 = ((char *)a0)[3];
  ((char *)v3)[v2 + 1] = ((char *)a0)[4];
  v4 = (v1) ? ((char *)a0)[5] : ((char *)a0)[4]; // branch-flip
  ((char *)v3)[v2 + 2] = v4;
  ((char *)v3)[v2 + 3] = ((char *)a0)[8];
  *(unsigned short *)((int)v3 + v2 + 5) = *(unsigned short *)((int)a0 + 9);
  if (10 <= (unsigned int)((unsigned char *)a0)[2] - 1) { // branch-flip
label_82ae580:
    ext_08267dd4(0x82ae594,0x82ae590,0x122);
  }
  else {
    switch(((unsigned char *)a0)[2]) {
      case 1:
        v5 = 5;
        break;
      case 2:
        v5 = 4;
        break;
      case 3:
        v5 = 2;
        break;
      case 4:
        v5 = 0;
        break;
      case 9:
        v5 = 1;
        break;
      case 10:
        goto label_82ae54c;
      default:
        goto label_82ae580;
      
    }
    ((char *)v3)[v2 + 4] = v5;
  }
label_82ae54c:
  *(unsigned short *)((int)v3 + v2 + 7) = (unsigned short)((unsigned char *)a0)[6];
  ext_08309de0((int)v3 + v2 + 9,(int)a0 + 0xf,6);
  ((char *)v3)[v2 + 0xf] = 1;
  ext_082d11a0(v3,0);
  return 1;
}
