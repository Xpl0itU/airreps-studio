#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081fd344();
uint32_t ext_082d5cdc();
uint32_t ext_082d5d0c();
uint32_t ext_082dabb8();
uint32_t ext_08309150();
uint32_t ext_08309170();
uint32_t ext_08309530();
uint32_t ext_08309de0();
uint32_t ext_0830a070();
uint32_t fn_082df6c8(unsigned short *a0)
{
  unsigned short v1; // r5
  unsigned char v2; // r0
  unsigned char v3; // tmp
  bool v4; // r7
  bool v5; // tmp
  bool v6; // tmp
  int v7; // r6
  int v8; // r11
  unsigned int v9; // r0
  int v10; // r9
  unsigned int v11; // r0
  int v12; // r0
  int v13; // r0
  int v14; // r0
  unsigned char v15; // r11
  unsigned int v16; // r1
  int v17; // stack - 0x2c
  char *v18; // r4
  int v19; // r9
  int v20; // r10
  int v21; // r10
  
  v10 = 0x82df994;
  v7 = 0x82df960;
  v1 = *a0;
  v18 = *(char **)(0x82df960 + 0x22c);
  v15 = 0;
  (*(uint32_t *)0x82df964) = 0xffffffff;
  v6 = 0;
  v4 = 0;
  for (v20 = v10 + -0x450; v8 = 0x82df97c, v20 != v10; v20 = v20 + 0x170) {
    if ((((*(char *)(v20 + 9) == '\b') || (*(char *)(v20 + 9) == '\x01')) && (v2 = *(unsigned char *)(v20 + 8), ((unsigned char *)a0)[v1 + 0xe] != v2)) && ((unsigned char *)a0)[v1 + 0xf] != v2 && (((unsigned char *)a0)[v1 + 0x10] != v2)) {
      v15 += 1;
      if (2 <= v15) {
        ext_082dabb8(v18,2);
        ext_08309150(*(unsigned int *)((int)a0 + v1 + 4));
        if (*(int *)&v18[0x11c]) {
          ext_081fd344(0,0x82df970);
          v11 = *(unsigned int *)&v18[0x11c];
          (*(uint32_t *)0x82df96c) = (*(uint32_t *)0x82df96c) + -1;
          ext_0830a070(v11);
          ext_08309150(*(unsigned int *)&v18[0x11c]);
          *(unsigned int *)&v18[0x11c] = 0;
        }
        if (*(int *)&v18[0x138]) {
          ext_0830a070(*(int *)&v18[0x138]);
          ext_08309150(*(unsigned int *)&v18[0x138]);
          *(unsigned int *)&v18[0x138] = 0;
        }
        ext_081fd344(1,0x82df974,0); // tail-call
        return 0;
      }
      v12 = 0x82df978 + (unsigned int)v2 * 0xc;
      v4 = *(char *)(v20 + 0xb7) == '\0';
      if (ext_08309530(v12)) // branch-flip
        v6 = 1;
      else {
        v13 = 0x82df97c + (unsigned int)*(unsigned char *)(v20 + 8) * 0xc;
        if (ext_08309530(v13))
          v6 = 1;
      }
    }
  }
  v19 = 0x82df960;
  for (v21 = 0; v21 != 5; v21 = v21 + 1) {
    if ((*(unsigned char *)(v19 + 0x57b) & 5) && (((*(int *)(v19 + 0x674) || (v14 = 0x82df978 + (unsigned int)*(unsigned char *)(v19 + 0x578) * 0xc, ext_08309530(v14))) || (v3 = *(unsigned char *)(v19 + 0x578), ext_08309530(v8 + (unsigned int)v3 * 0xc))))) {
      if ((*v18 != *(char *)(v21 * 0x1b4 + v7 + 0x578)) && (*(char *)(v7 + 0x100e)))
        ext_082d5cdc();
      v5 = 1;
      goto label_82df70a;
    }
    v19 += 0x1b4;
  }
  v5 = 0;
label_82df70a:
  if (*(char *)(v7 + 0x297)) { // branch-flip
    ext_082d5d0c();
    v16 = 2;
  }
  else {
    if (!v5 && !(*(uint32_t *)0x82df980) && !v4 && !v6) {
      ext_082d5d0c();
      if (*(int *)&v18[0x11c]) {
        ext_081fd344(0,0x82df984,0);
        v11 = *(unsigned int *)&v18[0x11c];
        (*(uint32_t *)0x82df96c) = (*(uint32_t *)0x82df96c) + -1;
        ext_0830a070(v11);
        ext_08309150(*(unsigned int *)&v18[0x11c]);
        *(unsigned int *)&v18[0x11c] = 0;
      }
      v17 = *(int *)&v18[0x138];
      if (v17) {
        (*(uint32_t *)0x82df988) = (*(uint32_t *)0x82df988) + '\xff';
        ext_081fd344(1,0x82df98c,2,v17,ext_08309170(v17));
        ext_0830a070(*(unsigned int *)&v18[0x138]);
        ext_08309150(*(unsigned int *)&v18[0x138]);
        *(unsigned int *)&v18[0x138] = 0;
      }
      *(unsigned int *)(v7 + 0x2f8) = *(unsigned int *)((int)a0 + v1 + 4);
      v9 = 0x82df990;
      *(char *)(v7 + 0x304) = 1;
      ext_08309de0(v9,(int)a0 + v1 + 8,6);
      *(char *)(v7 + 0x319) = ((char *)a0)[v1 + 0xe];
      *(char *)(v7 + 0x31a) = ((char *)a0)[v1 + 0xf];
      *(char *)(v7 + 0x31b) = ((char *)a0)[v1 + 0x10];
      goto label_82df726;
    }
    v16 = 1;
  }
  ext_082dabb8(v18,v16);
  ext_08309150(*(unsigned int *)((int)a0 + v1 + 4));
label_82df726:
  if (*(int *)&v18[0x11c]) {
    ext_081fd344(0,0x82df968);
    v11 = *(unsigned int *)&v18[0x11c];
    (*(uint32_t *)0x82df96c) = (*(uint32_t *)0x82df96c) + -1;
    ext_0830a070(v11);
    ext_08309150(*(unsigned int *)&v18[0x11c]);
    *(unsigned int *)&v18[0x11c] = 0;
  }
  if (!*(int *)&v18[0x138])
    return 0;
  ext_0830a070(*(int *)&v18[0x138]);
  ext_08309150(*(unsigned int *)&v18[0x138]);
  *(unsigned int *)&v18[0x138] = 0;
}
