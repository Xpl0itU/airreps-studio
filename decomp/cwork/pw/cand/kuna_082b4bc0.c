#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081fd344();
uint32_t ext_08267dd4();
uint32_t ext_0829b5d8();
uint32_t ext_0829c710();
uint32_t ext_0829cd7a();
uint32_t ext_082afb5a();
uint32_t ext_082b4918();
uint32_t ext_082b49c8();
uint32_t ext_082b4a4c();
uint32_t ext_082cf654();
uint32_t ext_082d0e28();
uint32_t ext_082d11a0();
uint32_t ext_082d1942();
uint32_t ext_082d198a();
uint32_t ext_082d287c();
uint32_t ext_082d2b0a();
uint32_t ext_082d2cc6();
uint32_t ext_082d2d38();
uint32_t ext_082d2e0c();
uint32_t ext_082d2e18();
uint32_t ext_083090a0();
uint32_t ext_08309150();
uint32_t fn_082b4bc0(unsigned char *a0, uint32_t a1, uint32_t a2)
{
  char v1; // r1
  char v2; // r1
  char v3; // r8
  char v4; // r3
  unsigned short v5; // r3
  bool v6; // tmp
  int *v7; // r5
  unsigned short v8; // r0
  unsigned int v9; // r0
  unsigned int v10; // r0
  int v11; // r0
  unsigned short *v12; // r0
  int v13; // r0
  unsigned int v14; // r0
  unsigned short *v15; // r0
  int v16; // r0
  unsigned int v17; // r0
  int v18; // r0
  int v19; // r0
  unsigned int v20; // r2
  int v21; // r2
  unsigned char *v22; // r2
  int v23; // r2
  unsigned char v24; // r3
  unsigned char v25; // r3
  unsigned char v26; // r3
  char v27; // r3
  unsigned int v28; // r7
  int v29; // r11
  
  v7 = 0x82b4e98;
  v3 = *(char *)((*(uint32_t *)0x82b4e98) + 4);
  v6 = 1;
  v28 = 0;
  v22 = a0;
label_82b4bd6:
  if (!v6)
    return v28;
label_82b4bf4:
  if (!ext_082d2d38((unsigned char)v3,a0))
    return 1;
  switch(*a0) {
    case 0:
      *(unsigned short *)&a0[8] = ext_082cf654(3);
      ext_082d2e0c(&a0[0x10],4,40000);
      v25 = 1;
      break;
    case 1:
      ext_082b49c8(ext_082d2e18(a0));
      ext_082d198a(&a0[0x10]);
      v9 = ext_0829b5d8(6);
      v10 = (v9 <= (unsigned int)ext_0829b5d8(4)) ? 4 : 6; // branch-flip
      v8 = ext_0829b5d8(v10);
      v23 = *v7;
      *(unsigned short *)&a0[8] = v8;
      *(char *)(v23 + 0xe8) = 1;
      v20 = (*(char *)(v23 + 5) != '\x01') ? 0x82b4ea0 : 0x82b4e9c; // branch-flip
      *(unsigned int *)(v23 + 0xe4) = v20;
      v26 = 2;
label_82b4c72:
      *a0 = v26;
      return v28;
    case 2:
      goto label_82b4c76;
    case 3:
      *(unsigned int *)&a0[4] = ext_082d2e18(a0);
      *(unsigned short *)&a0[8] = ext_0829b5d8(6);
      ext_0829cd7a(*(unsigned int *)&a0[4],(unsigned char)v3);
      *a0 = 4;
      *(unsigned int *)&a0[4] = 0;
      return v28;
    case 4:
      v15 = (unsigned short *)ext_082d287c(*v7 + 400,0xe,7);
      if (!v15)
        return v28;
      *(short *)(*(int *)(*v7 + 0x118) + 0xc) = *(short *)((int)v15 + *v15 + 2) + *(short *)(*v7 + 0x96) + 10;
      ext_08309150(v15);
      v25 = 5;
      break;
    case 5:
      v23 = *v7;
      if (*(short *)(*(int *)(v23 + 0x118) + 4)) {
        v16 = ext_082b4a4c(v23);
        if (!v16)
          return 1;
        ext_082d11a0(v16,2);
        v17 = ext_082d2e18(a0);
        ext_0829c710((unsigned char)v3,v17,*v7);
        *(unsigned char *)(*v7 + 0xe) = *(unsigned char *)(*v7 + 0xe) | 8;
        v26 = 6;
        goto label_82b4c72;
      }
      v18 = ext_082b4a4c(v23);
      if (!v18)
        return 1;
      ext_082d11a0(v18,2);
      *(unsigned char *)(*v7 + 0xe) = *(unsigned char *)(*v7 + 0xe) & 0xf7;
      *a0 = 6;
      goto label_82b4bf4;
    case 6:
      v19 = ext_082d287c(*v7 + 400,0xf,7);
      if ((!v19) && ((int)((unsigned int)*(unsigned char *)(*v7 + 0xe) << 0x1c) <= -1))
        return v28;
      v23 = *v7;
      v1 = *(char *)(*(int *)(v23 + 0x118) + 5);
      v27 = (v1) ? (char)(1 << (unsigned int)(unsigned char)(v1 - 1)) : *(char *)(v23 + 0x112); // branch-flip
      *(char *)(v23 + 0x112) = v27;
      v2 = *(char *)(*(int *)(v23 + 0x118) + 4);
      v4 = (v2) ? (char)(1 << (unsigned int)(unsigned char)(v2 - 1)) : *(char *)(v23 + 0x111); // branch-flip
      *(char *)(v23 + 0x111) = v4;
      *(unsigned char *)(v23 + 0x114) = v4 == '\x80' | (*(char *)(v23 + 0x112) == '\x80') << 1 | *(unsigned char *)(v23 + 0x114) & 0xfc;
      if (v19)
        ext_08309150(v19);
      if (*(int *)&a0[0xc])
        ext_08309150(ext_082d2e18(a0));
      *(char *)(*v7 + 0xe8) = 3;
      return 2;
    default:
      ext_08267dd4(0x82b4f54,0x82b4f50,0x34f,*a0,v22,a1,a2);
      return v28;
    
  }
  *a0 = v25;
  goto label_82b4bf4;
label_82b4c76:
  v29 = *(int *)(*v7 + 0x118);
  v11 = ext_082d2cc6(*v7 + 400,0x16);
  *(char *)(v29 + 7) = v11;
  if (v11) {
    ext_08309150(ext_082d2e18(a0));
    *(char *)(*(int *)(*v7 + 0x118) + 7) = 0x1a;
    goto label_82b4ca2;
  }
  v12 = (unsigned short *)ext_082d2b0a(*v7 + 400,0x16);
  v6 = 0; // branch-flip
  if (v12) {
    ext_08309150(ext_082d2e18(a0));
    *(char *)(*(int *)(*v7 + 0x118) + 7) = 0x1a;
  }
  else {
    v12 = (unsigned short *)ext_082d287c(*v7 + 400,0x17,3);
    if (!v12) {
      v12 = (unsigned short *)ext_082d287c(*v7 + 400,0x18,3);
      if (v12) {
        v23 = *v7;
        if (!ext_082b4918(v12,v23)) {
          *(unsigned char *)(*v7 + 0xe) = *(unsigned char *)(*v7 + 0xe) & 0xf7;
          *a0 = 6;
          goto label_82b4d1c;
        }
        v5 = *v12;
        v21 = (unsigned int)*(unsigned short *)((int)v12 + v5 + 3) - (unsigned int)v12[4];
        if ((0 <= v21 * 0x10000) && (v21 % 0x10000 <= 0x7ffe)) {
          v14 = ext_082d2e18(a0);
          ext_0829c710((unsigned char)v3,v14,*v7);
          *(unsigned char *)(*v7 + 0xe) = *(unsigned char *)(*v7 + 0xe) | 8;
          *a0 = 6;
          goto label_82b4ce0;
        }
        *(char *)(*(int *)(*v7 + 0x118) + 7) = 0x28;
        v13 = ext_082afb5a(v12,0x28);
        if (!v13) {
          ext_083090a0(*v7 + 400,v12);
          v28 = 1;
          v6 = 0;
          goto label_82b4ca4;
        }
        v22 = (unsigned char *)(unsigned int)v12[4];
        ext_081fd344(0,0x82b4ea4,2,*(unsigned short *)((int)v12 + v5 + 3));
        ext_082d0e28(*v7 + 400,0x31,v13);
      }
label_82b4ca2:
      v6 = 0;
      goto label_82b4ca4;
    }
    v23 = *v7;
    v24 = (ext_082b4918(v12,v23)) ? 3 : 5; // branch-flip
    *a0 = v24;
label_82b4d1c:
    v6 = 1;
  }
label_82b4ce0:
  if (v12) {
    ext_08309150(v12);
    *(char *)(*v7 + 0xe8) = 2;
    ext_082d1942(&a0[0x18]);
  }
label_82b4ca4:
  v23 = *v7;
  if (*(char *)(*(int *)(v23 + 0x118) + 7)) { // branch-flip
    *(char *)(v23 + 0xe8) = 3;
    v28 = 2;
  }
  else {
    *(unsigned int *)(v23 + 0xe4) = 0x82b4ea8;
  }
  goto label_82b4bd6;
}
