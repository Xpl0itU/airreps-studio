#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081d1588();
uint32_t ext_081d1f60();
uint32_t ext_08308fc0();
uint32_t ext_08309260();
uint32_t ext_0830a0c0();
uint32_t fn_081d1f6c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
  int *v1; // r5
  int v2; // r3
  int v3; // r4
  unsigned int v4; // r6
  int v5; // stack - 0x14
  
  v1 = 0x81d1fcc;
  v3 = 0;
  v5 = 0;
  ext_0830a0c0(1,&v5);
  v2 = *v1;
  v4 = v5 - v2;
  if (v2) { // branch-flip
    if (v4 <= 29999) {
      v3 = (v2 + 30000) - v5;
      ext_08308fc0(v4);
    }
  }
  else {
    v3 = 0;
  }
  ext_081d1588(0xe,1,4);
  ext_081d1f60((unsigned char)(*(uint32_t *)0x81d1fd0));
  ext_08309260(0x81d1fd8,0x81d1fd4,4,*v1,v5,v4,v3);
}
