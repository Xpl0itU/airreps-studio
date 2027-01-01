#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081d9ce4();
uint32_t ext_08309260();
uint32_t ext_08309de0();
uint32_t fn_081d9ddc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
  unsigned char v1; // stack + 0xa
  unsigned short v2; // r8
  unsigned int v3; // r0
  unsigned int v4; // r0
  unsigned int v5; // r0
  unsigned int v6; // r0
  int **v7; // r2
  void (*v8)(unsigned int,int **); // r3
  unsigned int v9; // r4
  unsigned int v10; // r4
  int v11; // r5
  unsigned int *v12; // r6
  unsigned int v13; // r7
  bool v14; // zr
  bool v15; // cy
  unsigned int v16; // stack + 0x0
  unsigned short v17; // r2
  unsigned int v18; // stack + 0x8
  unsigned short v19; // stack + 0xa
  int *v20; // r1
  unsigned int v21; // stack + 0x10
  int *v22; // stack + 0x14
  
label_81d9ddc:
  v5 = 6;
label_81d9dde:
  v8 = *(void (**)(unsigned int,int **))(v11 + v9 * 4 + 4);
  if (!v8) goto label_81d9d16;
  v7 = (int **)*(int **)(v11 + (v9 + 0x18) * 4);
label_81d9f5a:
  (*v8)(v5,v7); // crossjump-dupe
label_81d9d16:
  if (*v12 == v12[1])
    return 0;
  v10 = *v12 + 1;
  v17 = *(unsigned short *)&v12[v10 * 2];
  v7 = (int *)(unsigned int)v17;
  v19 = *(unsigned short *)((int)v12 + v10 * 8 + 2);
  v4 = v19;
  v20 = (int *)v12[v10 * 2 + 1];
  *v12 = v10 & 0x1f;
  v3 = 0x81da00c;
  v9 = ((unsigned int)v7 & 0xfff) >> 8;
  v1 = v19;
  if (v7 > (int *)0x60c) {
    if (v7 == (int **)0x8041) {
      v5 = 4;
      v9 = 0xb;
      goto label_81d9dde;
    }
    if (0x8042 <= v7) { // branch-flip
      if (v7 == (int **)0x8200) {
        if (*(void (**)(void))(v11 + 0xbc))
          (**(void (**)(void))(v11 + 0xbc))();
        goto label_81d9d16;
      }
      if ((int *)0x8200 < v7) {
        if (v7 != (int **)0x8704) {
          v6 = (int)v7 + 0x72cfU & 0xffff;
          v15 = v6 != 0;
          v14 = v6 == 1;
          goto label_81d9eea;
        }
        v5 = 4;
        goto label_81d9dde;
      }
      if (v7 == (int **)0x8081) {
        v2 = v19 >> 8;
        v13 = v1;
        v16 = v13;
        ext_08309260(0x81da068,0x81da064,2,v2);
        if (v2 == 1) {
          v5 = 0;
          if (v13 == 1) {
            v5 = 4;
            v9 = 0x13;
          }
          goto label_81d9dde;
        }
        if (v2 == 3) {
          v5 = 0;
          if (!v13) {
            v5 = 0xe;
            v9 = 7;
          }
          goto label_81d9dde;
        }
        goto label_81d9d16;
      }
      if ((v7 != (int **)0x8090) || (v8 = *(void (**)(unsigned int,int **))(v11 + 0x58), !v8)) goto label_81d9d16;
      v7 = (int *)&Stack0000000a;
    }
    else {
      if (v7 == (int **)0xc08) {
        v8 = *(void (**)(unsigned int,int **))(v11 + 0x3c);
        if (v8) {
          v7 = (int *)&Stack00000010;
          v21 = v4;
          v22 = v20;
          goto label_81d9f48;
        }
        goto label_81d9d16;
      }
      if (v7 <= (int *)0xc08) {
        if (v7 == (int **)0xb01) {
          v5 = (v4) ? 2 : 0; // branch-flip
          v9 = 0xd;
          goto label_81d9dde;
        }
        if (v7 <= (int *)0xb01) {
          if (v7 == (int **)0x706) goto label_81d9e5c;
          if (v7 == (int **)0x707) goto label_81d9ea0;
        }
        goto label_81d9d16;
      }
      if (v7 == (int **)0xc09) {
        v8 = *(void (**)(unsigned int,int **))(v11 + 0x3c);
        if (v8) {
          v5 = 0xe;
          v7 = (int **)&Stack00000010;
          v21 = v4;
          v22 = v20;
          (*v8)(v5,v7);
        }
        goto label_81d9d16;
      }
      if ((int *)0xc09 > v7) goto label_81d9d16;
      if (v7 <= (int *)0xd07) {
        if ((int *)0xd06 <= v7) goto label_81d9ece;
        goto label_81d9d16;
      }
      v15 = v7 != (int **)0xd34;
      v14 = v7 == (int **)0xd35;
label_81d9eea:
      if (!(!v15 || v14)) goto label_81d9d16;
label_81d9ece:
      v8 = *(void (**)(unsigned int,int **))(v11 + 0x34);
      if (!v8) goto label_81d9d16;
      if (*(int ***)(v11 + 0x90))
        **(int ***)(v11 + 0x90) = v20;
    }
    v5 = 0;
    goto label_81d9f5a;
  }
  if (v7 > (int *)0x605) {
    switch((unsigned int)v7) {
      case 0x606:
        ext_081d9ce4(v9,1);
        v8 = *(void (**)(unsigned int,int **))(v11 + v9 * 4 + 4);
        v5 = 3;
        if (!v8) goto label_81d9dde;
        v7 = *(int ***)(v11 + (v9 + 0x18) * 4);
label_81d9f48:
        v5 = 3;
        goto label_81d9f5a;
      case 0x607:
        goto label_81d9e5c;
      case 0x60a:
        v5 = 0xb;
        v8 = *(void (**)(unsigned int,int **))(v11 + v9 * 4 + 4);
        break;
      case 0x60b:
        v5 = 0xc;
        v8 = *(void (**)(unsigned int,int **))(v11 + v9 * 4 + 4);
        break;
      case 0x60c:
        v5 = 0xd;
        goto label_81d9dde;
      default:
        goto label_81d9d16;
      
    }
    v7 = (int **)v20;
    if (!v8) goto label_81d9dde;
    goto label_81d9f5a;
  }
  (v7 <= (int *)0x20d);
  if (v7 > (int *)0x205) {
    switch((unsigned int)v7) {
      case 0x206:
        goto label_81d9e5c;
      case 0x207:
        ext_08309de0(0x81da004,v20,8);
        v5 = 5;
        goto label_81d9dde;
      case 0x20a:
        goto label_81d9ddc;
      case 0x20b:
        v5 = 8;
        (*(uint32_t *)0x81da000) = v20;
        goto label_81d9dde;
      case 0x20c:
        v5 = 10;
        (*(uint32_t *)0x81da008) = v20;
        goto label_81d9dde;
      case 0x20d:
        v5 = 7;
        goto label_81d9dde;
      
    }
    goto label_81d9d16;
  }
  if (v7 != (int **)0x60) {
    if (0x61 <= v7) { // branch-flip
      if (v7 == (int **)0x76) goto label_81d9ece;
      if ((v7 == (int **)0x77) && (v8 = *(void (**)(unsigned int,int **))(v11 + 0x44), v8)) {
        **(unsigned int **)(v11 + 0xa0) = v4;
        v5 = (unsigned int)(signed char)v1;
        v7 = (int **)&Stack0000000c;
        (*v8)(v5,v7);
      }
    }
    else if ((v7 == (int **)0x3) && (v8 = *(void (**)(unsigned int,int **))(v11 + 0x4c), v8)) {
      v5 = 0xf;
      v7 = (int **)&Stack00000010;
      v21 = v4;
      (*v8)(v5,v7);
    }
    goto label_81d9d16;
  }
  v8 = *(void (**)(unsigned int,int **))(v11 + 4);
  if (!v8) goto label_81d9d16;
  v5 = (unsigned int)(signed char)v1;
  v7 = *(int ***)(v11 + 0x60);
  *v7 = v20;
  goto label_81d9f5a;
  if (v7 == (int **)0x30b) {
    (*(uint32_t *)0x81da000) = v20;
    if (!*(int *)(v11 + 0x14))
      v9 = 10;
    ext_08309260(v3,0x81da010,1,v20);
    v5 = 0x10;
    goto label_81d9dde;
  }
  if (0x30c <= v7) { // branch-flip
    if (v7 == (int **)0x507) {
label_81d9ea0:
      ext_081d9ce4(v9,1);
      v5 = 2;
      goto label_81d9dde;
    }
    if (((int *)0x508 <= v7) || (((unsigned int)v7 & 0xfffffeff) != 0x406)) goto label_81d9d16;
  }
  else if (v7 != (int **)0x306) {
    if (v7 == (int **)0x30a) {
      (*(uint32_t *)0x81da000) = v20;
      v5 = 9;
      if (v4 != 6) {
        v5 = 9;
        v9 = 9;
      }
      goto label_81d9dde;
    }
    goto label_81d9d16;
  }
label_81d9e5c:
  v5 = 4;
  if (v4 != 1)
    v5 = 0xffffffff;
  goto label_81d9dde;
}
