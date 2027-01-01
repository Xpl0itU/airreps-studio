#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081fc310();
uint32_t ext_08277440();
uint32_t ext_08277490();
uint32_t ext_08282898();
uint32_t ext_082832d0();
uint32_t ext_082832ec();
uint32_t fn_0829552c(uint32_t a0, uint32_t a1, uint32_t a2)
{
  int v1; // r4
  int v2; // r0
  int v3; // r4
  unsigned int v4; // r1
  unsigned char v5; // stack - 0x11
  void *v6; // stack - 0x20
  unsigned int v7; // stack - 0x1c
  
  v5 = 0xff;
  v6 = a0;
  v7 = a1;
  ext_082832d0();
  v2 = ext_08282898(0xd,a0);
  v1 = 0x82955cc;
  if ((void *)(unsigned int)*(unsigned char *)(0x82955c0 + 8) != (void *)0x40) { // branch-flip
    v4 = 0x82955c4;
    a0 = (void *)(unsigned int)*(unsigned char *)(0x82955c0 + 8);
  }
  else {
    if (!v2) {
      v3 = ext_08277440(((unsigned int *)a0)[1],&v5);
      if (v3) // branch-flip
        ext_081fc310(0x82955c8,0x82955d4,1,a0,v6,v7,a2);
      else {
        v3 = ext_08277490(((unsigned int *)a0)[1],v5 | a1);
        ext_081fc310(0x82955c8,0x82955d8,3,a0,v5 | a1,v3,a2);
        if ((!v3) || (v3 == 0x82955dc))
          ((unsigned char *)a0)[0xc] = (unsigned char)a1 | 0x80;
      }
      ext_082832ec();
      return v3;
    }
    v4 = 0x82955d0;
  }
  ext_081fc310(0x82955c8,v4,1,a0,v6,v7,a2);
  ext_082832ec();
  return v1;
}
