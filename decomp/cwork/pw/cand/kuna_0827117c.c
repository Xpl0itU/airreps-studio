#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081fc2e4();
uint32_t ext_082829f0();
uint32_t ext_082972c2();
uint32_t fn_0827117c(uint32_t a0)
{
  int v1; // r4
  int *v2; // r6
  int *v3; // r5
  
  v2 = 0x8271228;
  v1 = 0x8271224;
  for (v3 = *(int **)(0x8271224 + 0x138); ((v3 && (!*(char *)&v3[3])) && (!((char *)v3)[0xd])); v3 = (int *)*v3) {
  }
  ext_081fc2e4(0x8271230,0x827122c,8,(unsigned char)*(char *)(0x8271224 + 0x15f),a0,(unsigned char)*(char *)(0x8271224 + 0x15d),*(int *)(0x8271224 + 0x30) == 0,(unsigned char)*(char *)(0x8271224 + 0x15e),*(unsigned int *)(0x8271224 + 0x130),(unsigned char)*(char *)(0x8271224 + 0x1c1),(*(uint32_t *)0x8271228));
  if ((*(char *)(v1 + 0x15f)) && ((a0 || (((((unsigned int)ext_082829f0(1) <= 1 || (!*(int **)(v1 + 0x30))) || (((!**(int **)(v1 + 0x30) && !*(int *)(v1 + 0x130) && !*(char *)(v1 + 0x15e) && !*(char *)(v1 + 0x15d)) && (v3 == NULL)))) && !*(char *)(v1 + 0x1c1) && (!*v2)))))) {
    ext_082972c2();
    *(char *)(v1 + 0x15f) = 0;
  }
}
