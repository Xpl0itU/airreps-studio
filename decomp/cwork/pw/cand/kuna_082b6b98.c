#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081fd344();
uint32_t ext_08267dd4();
uint32_t ext_0829b5d8();
uint32_t ext_0829d128();
uint32_t ext_082aeae2();
uint32_t ext_082af5d8();
uint32_t ext_082b5c10();
uint32_t ext_082b5c38();
uint32_t ext_082b5c58();
uint32_t ext_082b5cb0();
uint32_t ext_082b5cec();
uint32_t ext_082b5d94();
uint32_t ext_082b6508();
uint32_t ext_082b6658();
uint32_t ext_082cf654();
uint32_t ext_082d08a4();
uint32_t ext_082d0b10();
uint32_t ext_082d0d34();
uint32_t ext_082d0d90();
uint32_t ext_082d1942();
uint32_t ext_082d198a();
uint32_t ext_082d287c();
uint32_t ext_082d2ac4();
uint32_t ext_082d2b0a();
uint32_t ext_082d2c16();
uint32_t ext_082d2cc6();
uint32_t ext_082d2d38();
uint32_t ext_082d2e0c();
uint32_t ext_082d2e18();
uint32_t ext_083090a0();
uint32_t ext_08309150();
uint32_t fn_082b6b98(unsigned char *a0)
{
  char v1; // r2
  char v2; // r0
  char v3; // r0
  char v4; // r1
  unsigned short v5; // r3
  unsigned short v6; // r0
  bool v7; // zr
  int *v8; // r10
  unsigned int v9; // r11
  unsigned char v10; // r0
  int v11; // r0
  unsigned short *v12; // r0
  int v13; // stack - 0x34
  unsigned int v14; // stack - 0x38
  unsigned short *v15; // r0
  unsigned short *v16; // r0
  unsigned char v17; // r3
  unsigned char v18; // r3
  char v19; // r2
  unsigned char v20; // r3
  unsigned short *v21; // r5
  unsigned int v22; // r4
  unsigned char *v23; // r9
  unsigned int v24; // r5
  int v25; // r6
  int v26; // r7
  unsigned int v27; // r8
  int v28; // r9
  
  v9 = 0x82b6eac;
  v8 = 0x82b6e90;
  v26 = (*(uint32_t *)0x82b6e90);
  v1 = *(char *)(v26 + 4);
  v25 = *(int *)(v26 + 0x1b0);
  v7 = 1;
  v27 = 0;
label_82b6bc0:
  if (v7) {
    while( true ) {
      v2 = *(char *)(*v8 + 4);
      if (!ext_082d2d38((unsigned char)v2,a0))
        return 1;
      if (!*(int *)&a0[4]) {
        v12 = (unsigned short *)ext_082d2ac4(v26 + 400,0x406);
        *(unsigned short **)&a0[4] = v12;
        if ((v12 != NULL) && (v6 = *(unsigned short *)((int)v12 + *v12 + 3), v25 != ext_082d0d34(v6))) {
          ext_083090a0(v26 + 400,*(unsigned int *)&a0[4]);
          *(unsigned int *)&a0[4] = 0;
        }
      }
      switch(*a0) {
        case 0:
          if (*(int *)&a0[4]) goto label_82b6bce;
          *(unsigned short *)&a0[8] = ext_082cf654(0x24);
          ext_082d2e0c(&a0[0x10],4,10000);
          v20 = 1;
          break;
        case 1:
          ext_082b6508(ext_082d2e18(a0),v26,v25);
          *(unsigned int *)(v26 + 0xe4) = 0x82b6e94;
          *(char *)(v26 + 0xe8) = 1;
          ext_082d198a(&a0[0x10]);
          v18 = 2;
          goto label_82b6c16;
        case 2:
          goto label_82b6c24;
        case 3:
          v23 = *(unsigned char **)(v25 + 0x58);
          v16 = (unsigned short *)ext_082d2c16(v26 + 400,7);
          if (v16) {
            ext_081fd344(0,0x82b6e9c);
            *(unsigned short *)&a0[8] = ext_0829b5d8(0xc);
            *a0 = 4;
            goto label_82b6cb0;
          }
          if (!ext_082b5cec(v23))
            return v27;
          ext_081fd344(0,0x82b6ea0,0);
          ext_082b5cb0(v23,v26);
          for (v24 = 0; v24 != 3; v24 = v24 + 1) {
            if ((*(unsigned char *)(v26 + 0xd) != v24) && ((int)((unsigned int)v23[v24 + 6] << 0x1f) <= -1)) {
              v13 = ext_082af5d8(7);
              v14 = ext_082d0b10(v24 & 0xff);
              if (v13) { // branch-flip
                ext_082d0d90(v14,0,v13);
                ext_082b5cb0(v23,v14);
              }
              else {
                ext_08267dd4(v9,0x82b6ea4,0x768);
              }
            }
          }
          v10 = ext_082b5c38(v23,3);
          *v23 = *v23 & 0xf7 | (v10 & 1) << 3;
          v20 = 4;
          *(unsigned short *)&a0[8] = ext_0829b5d8(0xc);
          break;
        case 4:
          ext_0829d128(ext_082d2e18(a0),(unsigned char)v1,v25);
          **(unsigned char **)(v25 + 0x58) = **(unsigned char **)(v25 + 0x58) | 8;
          v18 = 5;
label_82b6c16:
          *a0 = v18;
          return v27;
        case 5:
          v15 = (unsigned short *)ext_082d287c(*v8 + 400,0x19,7);
          if (v15)
            *(unsigned short *)(v25 + 0x2a) = *(unsigned short *)((int)v15 + *v15 + 2);
          return v27; // warn: funcboundflow: fall-through reached the next function entry; truncating flow here
        case 6:
          ext_082b6658(ext_082d2e18(a0),v26,v25);
          *(unsigned int *)(v26 + 0xe4) = 0x82b6ea8;
          v22 = *(unsigned int *)(v25 + 0x58);
          if (!ext_082b5c38(v22,3))
            ext_082b5c10(v22,1);
          *(char *)(v25 + 0xc) = 3;
          return 2;
        case 7:
          v16 = (unsigned short *)ext_082d287c(v26 + 400,0x21,5);
          if (!v16)
            return v27;
          *(char *)(v26 + 0xe8) = 3;
          v7 = 0;
          *(unsigned short *)(v25 + 0x2a) = *(unsigned short *)((int)v16 + *v16 + 0xe);
          *(char *)(v25 + 0xc) = 3;
          v27 = 2;
          goto label_82b6c6e;
        case 8:
          v21 = *(unsigned short **)&a0[4];
          v3 = *(char *)(v26 + 4);
          v5 = *v21;
          v19 = ((char *)v21)[v5 + 5];
          if (!ext_082aeae2((unsigned char)v3,0x20,(unsigned char)v19,0))
            return 1;
          v19 = (*(int *)&a0[4]) ? 0x44 : ((char *)v21)[v5 + 5]; // branch-flip
          *(char *)(v25 + 0xe) = v19;
          *(char *)(v26 + 0xe8) = 3;
          v20 = 9;
          break;
        case 9:
          v4 = *(char *)(v25 + 0xe);
          if (!ext_082b5d94(v25,(unsigned char)v4))
            return 1;
          v21 = *(unsigned short **)&a0[4];
          if (v21) {
            *(char *)(v25 + 0xe) = ((char *)v21)[*v21 + 5];
            ext_08309150(*(unsigned int *)&a0[4]);
            *(unsigned int *)&a0[4] = 0;
          }
          ext_082d08a4(v25);
          v23 = *(unsigned char **)(v25 + 0x58);
          *(char *)(v25 + 0xc) = 1;
          if (!ext_082b5c58(v23))
            *v23 = *v23 & 0xf7;
label_82b6bce:
          *(unsigned int *)(v26 + 0x1b0) = 0;
          return 2;
        default:
          ext_08267dd4(v9,0x82b6f60,0x7de);
          return v27;
        
      }
      *a0 = v20;
    }
  }
  return v27;
label_82b6c24:
  v28 = v26 + 400;
  v16 = (unsigned short *)ext_082d287c(v28,0x20,3);
  if (v16) { // branch-flip
    ext_082d1942(&a0[0x18]);
    *(char *)(v26 + 0xe8) = 2;
    v17 = (*(int *)&a0[4]) ? 8 : 3; // branch-flip
    *a0 = v17;
    v7 = 1;
    *(unsigned char *)(*(int *)(v25 + 0x58) + 9) = (unsigned char)(1 << *(signed char *)(v26 + 0xd)) | *(unsigned char *)(*(int *)(v25 + 0x58) + 9);
    ext_081fd344(0,0x82b6e98,1);
  }
  else {
    v11 = ext_082d2cc6(v28,0x1f);
    if (!v11) {
      v16 = (unsigned short *)ext_082d2b0a(v28,0x1f);
      if (!v16) {
        if (*(int *)&a0[4]) {
        }
        return v27; // warn: funcboundflow: fall-through reached the next function entry; truncating flow here
      }
      v11 = 0x11;
    }
    *(char *)(v25 + 0xe) = v11;
    *(char *)(v26 + 0xe8) = 3;
    *a0 = 9;
    if (*(int *)&a0[4]) {
      *(char *)(v25 + 0xe) = 0x44;
      ext_08309150(*(unsigned int *)&a0[4]);
      *(unsigned int *)&a0[4] = 0;
    }
label_82b6cb0:
    v7 = 1;
  }
label_82b6c6e:
  if (v16)
    ext_08309150(v16);
  goto label_82b6bc0;
}
