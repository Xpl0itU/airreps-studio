#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081eda08();
uint32_t ext_081eda1c();
uint32_t ext_081edac4();
uint32_t ext_081edbe2();
uint32_t ext_081edc78();
uint32_t ext_081edcb2();
uint32_t ext_081edf74();
uint32_t ext_081ee06a();
uint32_t ext_081ee0a4();
uint32_t ext_081ee0fa();
uint32_t ext_081f424a();
uint32_t ext_081f4288();
uint32_t ext_081f6d74();
uint32_t ext_081f6e08();
uint32_t ext_081f6e94();
uint32_t ext_081f7560();
uint32_t ext_082665c0();
uint32_t ext_08309de0();
uint32_t ext_08309e10();
uint32_t fn_081ee8ee(unsigned char *a0, uint32_t a1, uint32_t a2)
{
  unsigned char *v1; // tmp
  unsigned char v2; // r3
  unsigned char v3; // r3
  unsigned short v4; // r3
  unsigned int v5; // r10
  char *v6; // r0
  int v7; // r0
  char *v8; // r0
  unsigned int v9; // r0
  int v10; // r0
  char *v11; // r0
  char *v12; // r7
  unsigned int v13; // r0
  unsigned int v14; // r0
  char *v15; // r0
  char *v16; // r0
  int v17; // r0
  int v18; // r0
  int v19; // r0
  char *v20; // r0
  int v21; // r0
  char *v22; // r0
  int v23; // r0
  int v24; // r0
  int v25; // r0
  char *v26; // r0
  int v27; // r0
  char *v28; // r8
  int v29; // r0
  int v30; // r0
  int v31; // r0
  int v32; // r0
  unsigned int v33; // r1
  unsigned int v34; // r2
  unsigned int v35; // r3
  unsigned int v36; // r3
  char v37; // r4
  char v38; // r4
  char v39; // r5
  unsigned int v40; // r5
  unsigned int v41; // r5
  int v42; // r5
  unsigned char *v43; // r5
  unsigned int v44; // r5
  char *v45; // r6
  char v46; // r7
  int v47; // r7
  unsigned char *v48; // r8
  unsigned char *v49; // r8
  int v50; // r9
  unsigned int v51; // r11
  unsigned int v52; // stack - 0x38
  unsigned int v53; // stack - 0x3c
  unsigned short v54; // stack - 0x32
  unsigned int v55; // stack - 0x30
  unsigned char v56; // stack - 0x2c
  char v57; // stack - 0x33
  unsigned short v58; // stack - 0x1e
  unsigned char v59; // stack - 0x20
  char v60; // stack - 0x34
  unsigned short v61; // stack - 0x2a
  unsigned int v62; // stack - 0x28
  unsigned int v63; // stack - 0x24
  unsigned int v64; // stack - 0x40
  unsigned short v65; // stack - 0x3e
  char v66; // stack - 0x2b
  unsigned char v67; // stack - 0x1f
  
  if ((a0[1] != 0x5a) && (a0[1] != 0x5c))
    return NULL;
  v4 = *(unsigned short *)&a0[4];
  if (v4 <= 0x404) {
    if ((v4 <= 0x3ff) || (5 <= (unsigned int)v4 - 0x400))
      return NULL;
    switch(v4) {
      case 0x400:
        v6 = (char *)ext_081f424a(*a0 >> 4,0x5b,0x400,8);
        if (v6) {
          v7 = ext_081edf74(a0[6],*(unsigned int *)&a0[9],*(unsigned short *)&a0[7]);
          if (!v7)
            v7 = ext_081eda08(*(unsigned int *)&a0[9],&a0[0xd],*(unsigned short *)&a0[7],a0[6]);
          *v6 = v7;
        }
        return v6;
      case 0x401:
        return NULL;
      case 0x403:
        v8 = (char *)ext_081f424a(*a0 >> 4,0x5b,0x403,0x108);
        if (v8) {
          v8[1] = a0[6];
          v8[2] = 0;
          *(unsigned int *)&v8[4] = *(unsigned int *)&a0[8];
          v2 = a0[6];
          v9 = *(unsigned int *)&a0[8];
          *v8 = ext_081eda1c(v9,&v8[8],0x100,v2);
        }
        return v8;
      case 0x404:
        v62 = a2;
        v11 = (char *)ext_081f424a(*a0 >> 4,0x5b,0x404,1);
        if (v11) {
          v63 = ext_081edf74(a0[6],*(unsigned int *)&a0[0xb],*(unsigned int *)&a0[7]);
          if (!v63) {
            v58 = (unsigned short)(0x81ee414 >> 0x10);
            v67 = (unsigned char)(0x81ee414 >> 8);
            v59 = (unsigned char)0x81ee414;
            v62 = a2;
            v63 = ext_081edac4(a0[6],*(unsigned int *)&a0[7],*(unsigned int *)&a0[0xb],*a0 >> 4);
            if (v63) { // branch-flip
              if (v63 == 5)
                v63 = 0;
            }
            else {
              v58 = 0;
              v67 = 0;
              v59 = 1;
              v62 = *a0 >> 4;
              v63 = a2;
              v63 = ext_081ee0a4(0,a0[6],*(unsigned int *)&a0[7],*(unsigned int *)&a0[0xb]);
            }
          }
          *v11 = v63;
        }
        return v11;
      
    }
    v58 = v40 >> 0x10;
    v67 = v40 >> 8;
    v59 = v40;
    v41 = 0;
    v53 = (unsigned int)(undefined3)v53;
    ext_082665c0(&v52,0,0x10);
    if ((a0 != NULL) && (v45 = (char *)ext_081f424a(*a0 >> 4,0x5b,0x402,(unsigned int)a0[7] * 4 + 3,a2), v45)) {
      v45[2] = 0;
      v46 = 1;
      v48 = &a0[0xd];
      for (; v41 < a0[7]; v41 = v41 + 1) {
        (&v52)[v41] = *(unsigned int *)&a0[v41 * 0x105 + 9];
        v10 = ext_081edc78((int)&v53 + 3,v48,0x100,a0[6]);
        if ((v10) || (v1 = &v48[-5], v48 = &v48[0x105], v53 >> 0x18 != (unsigned int)*v1)) {
          ext_08309e10(0x81ee384,0x81ee388,4,*(unsigned int *)&a0[v41 * 0x105 + 9],v41,a0[v41 * 0x105 + 8],v53 >> 0x18);
          v42 = 10;
          v46 = 10;
          goto label_81ee278;
        }
        v46 = 0;
      }
      v42 = 0;
label_81ee278:
      ext_08309de0(&v45[3],&v52,(unsigned int)a0[7] << 2);
      v5 = 0x81ee390;
      if (v42 != 10) { // branch-flip
        if (!v42) {
          for (v44 = 0; v2 = a0[6], v44 < a0[7]; v44 = v44 + 1) {
            v47 = v44 * 0x105;
            v33 = *(unsigned int *)&a0[v47 + 9];
            if (!ext_081edf74(v2,v33,0x100)) {
              v2 = a0[6];
              v33 = *(unsigned int *)&a0[v47 + 9];
              if (ext_081eda08(v33,&(&a0[0xd])[v47],0x100,v2)) {
                v46 = 1;
                goto label_81ee2d8;
              }
              v45[2] = v45[2] + '\x01';
            }
          }
          v46 = 0;
        }
      }
      else {
        v49 = a0;
        for (v51 = 0; v51 < a0[7]; v51 = v51 + 1) {
          ext_08309e10(0x81ee384,v5,3,v51,v49[8],*(unsigned int *)&a0[v51 * 0x105 + 9]);
          v43 = v49;
          for (v50 = 0; v50 != 0x100; v50 = v50 + 0x10) {
            ext_08309e10(0x81ee384,0x81ee38c,0x11,v51,v43[0xd],v43[0xe],v43[0xf],v43[0x10],v43[0x11],v43[0x12],v43[0x13],v43[0x14],v43[0x15],v43[0x16],v43[0x17],v43[0x18],v43[0x19],v43[0x1a],v43[0x1b],v43[0x1c]);
            v43 = &v43[0x10];
          }
          v49 = &v49[0x105];
        }
      }
label_81ee2d8:
      v45[1] = a0[6];
      if (!a0[7])
        v46 = 3;
      *v45 = v46;
    }
    else {
      v45 = NULL;
    }
    return v45;
  }
  if (4 <= ((unsigned int)v4 - 0x430 & 0xffff))
    return NULL;
  if (3 < (unsigned int)v4 - 0x430)
    return NULL;
  switch((unsigned int)*(unsigned char *)(v4 + 0x81ee4f4) * 2 + 0x81ee924) {
    case 0x81ee57c:
      v52 = a2;
      v15 = (char *)ext_081f424a(*a0 >> 4,0x5b,0x430,1);
      if (v15) {
        if (a0[7]) { // branch-flip
          v52 = 0;
          v54 = 0;
          v57 = 0;
          v60 = 4;
          v58 = 0;
          v67 = 0;
          v59 = 0;
          v55 = a2;
          v18 = ext_081f6d74(&Stackffffffe4,&v58,0x430,*a0 >> 4);
          v37 = (char)v18;
          if (!v18) {
            dat_1 = a0[6];
            dat_2 = a0[7];
            v67 = a0[8];
            dat_3 = v67;
            v55 = v58;
            v59 = a0[6];
            v54 = (unsigned short)(a2 >> 0x10);
            v57 = (char)(a2 >> 8);
            v60 = (char)a2;
            v52 = *a0 >> 4;
            v61 = 0;
            v66 = 0;
            v56 = 1;
            v62 = 1;
            v19 = ext_081f7560(&v59,2,1,0x430);
            v37 = (char)v19;
            if (v19)
              ext_081f6e94(v58);
          }
        }
        else {
          v52 = a2;
          v16 = (char *)ext_081f424a(*a0 >> 4,0x5d,0x430,4);
          if (v16) { // branch-flip
            *v16 = 0;
            v16[1] = a0[6];
            v16[2] = a0[7];
            v16[3] = a0[8];
            v17 = ext_081ee06a(v16,a2,1);
            v37 = (char)v17;
            if (v17)
              ext_081f4288(v16);
          }
          else {
            v37 = 4;
          }
        }
        *v15 = v37;
      }
      return v15;
    case 0x81ee65e:
      v20 = (char *)ext_081f424a(*a0 >> 4,0x5b,0x431,1,a2);
      if (v20) {
        v52 = a0[7];
        if (v52) { // branch-flip
          v52 = 0;
          v54 = 0;
          v57 = 0;
          v60 = 0;
          v53 = 0;
          v64 = 0;
          v55 &= 0xffffff00;
          v24 = ext_081f6d74(&v53,&Stackffffffc2,0x431,*a0 >> 4,0,0x2b,a2);
          v65 = (unsigned short)(v64 >> 0x10);
          v39 = (char)v24;
          if (!v24) {
            *(unsigned char *)(v53 + 1) = a0[6];
            *(unsigned char *)(v53 + 2) = a0[7];
            *(unsigned int *)(v53 + 3) = *(unsigned int *)&a0[8];
            *(unsigned int *)(v53 + 7) = *(unsigned int *)&a0[0xc];
            v60 = (char)(*(unsigned int *)&a0[8] >> 0x18);
            v52._1_3_ = (undefined3)*(unsigned int *)&a0[8];
            v52 = CONCAT31(SUB43(v52,1),a0[6]);
            v36 = *(unsigned int *)&a0[0xc];
            *(char *)&v55 = (char)(v36 >> 0x18);
            v54 = (unsigned short)(v36 >> 8);
            v57 = (char)v36;
            v25 = ext_081f7560(&v52,9,1,0x431,*a0 >> 4,a2,v64 >> 0x10,1,1);
            v39 = (char)v25;
            if (v25)
              ext_081f6e94(v65);
          }
        }
        else {
          ext_082665c0(&v60,0,0x1c);
          v21 = ext_081edbe2(&v52,*(unsigned int *)&a0[8],*(unsigned int *)&a0[0xc],a0[6]);
          v39 = (char)v21;
          if (!v21) {
            v22 = (char *)ext_081f424a(*a0 >> 4,0x5d,0x431,0x2b,a2);
            if (v22) { // branch-flip
              *v22 = 0;
              v22[2] = a0[7];
              v22[1] = a0[6];
              *(unsigned int *)&v22[3] = *(unsigned int *)&a0[8];
              *(unsigned int *)&v22[7] = *(unsigned int *)&a0[0xc];
              ext_08309de0(&v22[0xb],&v52);
              v23 = ext_081ee06a(v22,a2,1);
              v39 = (char)v23;
              if (v23)
                ext_081f4288(v22);
            }
            else {
              v39 = 4;
            }
          }
        }
        *v20 = v39;
      }
      return v20;
    case 0x81ee78c:
      v26 = (char *)ext_081f424a(*a0 >> 4,0x5b,0x433,1,a2);
      v66 = 0;
      v56 = 0;
      if (!v26)
        return NULL;
      if (a0[7]) { // branch-flip
        v63 = 0;
        v58 = 0;
        v67 = 0;
        v59 = 0;
        v62 = 0;
        v61 = 0;
        v30 = ext_081edcb2(0,&v56,*(unsigned int *)&a0[8],*(unsigned int *)&a0[0xc],a0[6]);
        v38 = (char)v30;
        if (!v30) {
          v31 = ext_081f6d74(&v62,&v61,0x433,*a0 >> 4,0,(unsigned short)(CONCAT11(v66,v56) + 0xd),a2);
          v38 = (char)v31;
          if (!v31) {
            *(unsigned char *)(v62 + 1) = a0[6];
            *(unsigned short *)(v62 + 0xb) = CONCAT11(v66,v56);
            *(unsigned char *)(v62 + 2) = a0[7];
            *(unsigned int *)(v62 + 3) = *(unsigned int *)&a0[8];
            *(unsigned int *)(v62 + 7) = *(unsigned int *)&a0[0xc];
            v59 = *(unsigned int *)&a0[8] >> 0x18;
            v63._1_3_ = (undefined3)*(unsigned int *)&a0[8];
            v63 = CONCAT31(SUB43(v63,1),a0[6]);
            v58 = *(unsigned int *)&a0[0xc] >> 8;
            v67 = *(unsigned int *)&a0[0xc];
            v53 = 1;
            v52 = 1;
            v32 = ext_081f7560(&v63,9,1,0x433,*a0 >> 4,a2,v61);
            v38 = (char)v32;
            if (v32)
              ext_081f6e94(v61);
          }
        }
      }
      else {
        v27 = ext_081edcb2(0,&v56,*(unsigned int *)&a0[8],*(unsigned int *)&a0[0xc],a0[6]);
        v38 = (char)v27;
        if (!v27) {
          v28 = (char *)ext_081f424a(*a0 >> 4,0x5d,0x433,(unsigned short)(CONCAT11(v66,v56) + 0xd),a2);
          if (v28) { // branch-flip
            *(unsigned short *)&v28[0xb] = CONCAT11(v66,v56);
            v29 = ext_081edcb2(&v28[0xd],&v28[0xb],*(unsigned int *)&a0[8],*(unsigned int *)&a0[0xc],a0[6]);
            if (!v29) {
              *v28 = 0;
              v28[1] = a0[6];
              v28[2] = a0[7];
              *(unsigned int *)&v28[3] = *(unsigned int *)&a0[8];
              *(unsigned int *)&v28[7] = *(unsigned int *)&a0[0xc];
              v29 = ext_081ee06a(v28,a2,1);
              v38 = (char)v29;
              if (!v29) goto label_81ee836;
            }
            v38 = (char)v29;
            ext_081f4288(v28);
          }
          else {
            v38 = 4;
          }
        }
      }
label_81ee836:
      *v26 = v38;
      return v26;
    
  }
  v12 = (char *)ext_081f424a(*a0 >> 4,0x5b,0x432,1,a2);
  v55 = 0;
  v54 = 0;
  v57 = 0;
  if (!v12)
    return NULL;
  v13 = ext_081edf74(a0[6],*(unsigned int *)&a0[0xb],*(unsigned int *)&a0[7]);
  if (!v13) {
    v3 = *a0;
    v63 &= 0xffffff00;
    v61 = 0;
    v66 = 0;
    v56 = 0;
    v62 = v13;
    if (ext_081f6d74(&v55,&v54,0x432,v3 >> 4,1,0x13,a2)) {
      *v12 = 4;
      goto label_81ee488;
    }
    *(unsigned char *)(v55 + 1) = a0[6];
    *(unsigned int *)(v55 + 2) = *(unsigned int *)&a0[7];
    *(unsigned int *)(v55 + 6) = *(unsigned int *)&a0[0xb];
    *(unsigned char *)(v55 + 10) = a0[0xf];
    *(unsigned int *)(v55 + 0xb) = *(unsigned int *)&a0[0x10];
    *(unsigned int *)(v55 + 0xf) = *(unsigned int *)&a0[0x14];
    v35 = *(int *)&a0[0x10];
    if (v35) { // branch-flip
      *(char *)&v63 = (char)(v35 >> 0x18);
      v56 = a0[0xf];
      v34 = *(unsigned int *)&a0[0x14];
      *(char *)&v62 = (char)(v34 >> 0x18);
      v62 = CONCAT31((undefined3)v35,(char)v62);
      v61 = (unsigned short)(v34 >> 8);
      v66 = (char)v34;
      v13 = ext_081f7560(&v56,9,1,0x432,*a0 >> 4,a2,v54,1,1);
    }
    else {
      v13 = ext_081f6e08(&v57,v54,a2,0,2,1);
    }
    if (!v13) {
      v13 = ext_081edac4(a0[6],*(unsigned int *)&a0[7],*(unsigned int *)&a0[0xb],*a0 >> 4,a2,0,0x81ee578,v54);
      if (v13) { // branch-flip
        if (v13 == 5) {
          *v12 = 0;
          return v12;
        }
      }
      else {
        v14 = ext_081ee0fa(0,a0[6],*(unsigned int *)&a0[7],*(unsigned int *)&a0[0xb],*a0 >> 4,a2,1,v54);
        v55 = v13;
        v13 = v14;
      }
    }
  }
  *v12 = v13;
  if (!v13)
    return v12;
label_81ee488:
  if (v55)
    ext_081f6e94(v54);
  return v12;
}
