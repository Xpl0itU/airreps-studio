#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081fc5bc();
uint32_t ext_0827946c();
uint32_t ext_08279482();
uint32_t fn_0832fd1a(uint32_t a0, uint32_t a1, uint32_t a2)
{
  unsigned char v1; // tmp
  unsigned char v2; // r4
  short v3; // tmp
  unsigned short v4; // r4
  short v5; // tmp
  short v6; // tmp
  char v7; // tmp
  char v8; // tmp
  char v9; // tmp
  char v10; // tmp
  char v11; // tmp
  int v12; // r1
  int v13; // r5
  int v14; // r5
  int v15; // r4
  int v16; // r4
  int v17; // r5
  int v18; // r4
  char *v19; // r0
  int v20; // r0
  int v21; // r0
  char *v22; // r1
  char *v23; // r1
  int v24; // r1
  int v25; // r1
  unsigned int v26; // r2
  int v27; // r2
  int v28; // r2
  unsigned int v29; // r2
  unsigned int v30; // r3
  unsigned int v31; // r3
  unsigned int v32; // r3
  unsigned int v33; // r3
  int v34; // r4
  int v35; // r4
  int v36; // r4
  int v37; // r4
  int v38; // r4
  int v39; // r5
  int *v40; // r5
  unsigned int v41; // r5
  int v42; // r5
  int v43; // r5
  int v44; // r5
  int v45; // r5
  int v46; // r6
  int v47; // r6
  int v48; // r6
  int v49; // r6
  int v50; // r6
  unsigned int v51; // r6
  int v52; // r6
  int v53; // r6
  int v54; // r7
  int v55; // r7
  int *v56; // r7
  int v57; // r7
  unsigned int v58; // r7
  unsigned int v59; // r8
  unsigned int v60; // r10
  int v61; // stack + 0x0
  int v62; // r3
  int v63; // stack + 0x14
  unsigned int v64; // stack + 0x24
  int v65; // stack + 0x38
  int v66; // stack + 0x3c
  int v67; // stack + 0x40
  int v68; // stack + 0x44
  char v69; // r3
  int v70; // stack + 0x48
  int v71; // stack + 0x4c
  int v72; // stack + 0x50
  int v73; // stack + 0x54
  int v74; // stack + 0x58
  int v75; // stack + 0x5c
  int v76; // stack + 0x60
  int v77; // stack + 0x64
  int v78; // stack + 0x6c
  int v79; // stack + 0x70
  int v80; // stack + 0x74
  char v81; // stack + 0x78
  char *v82; // r10
  int v83; // stack + 0x7c
  int v84; // stack + 0x80
  int v85; // stack + 0x84
  int v86; // stack + 0x8c
  int v87; // stack + 0x90
  int v88; // stack + 0x94
  
  while( true ) {
    *(char *)(v34 + 0xc) = v54;
    *(int *)(v46 + 0x34) = a2;
    v55 = v54 + v39;
    v27 = a2 + 0x4d;
    v36 = *(short *)(a1 + v39);
    *(int *)(a0 + 0x54) = v36;
    *(int *)(v46 + 0x14) = v36;
    v62 = *(int *)(v36 + 4);
    *(int *)(v39 + 0x30) = v46;
    if (!v55) break;
    v40 = (int *)(int)*(short *)(a0 + v55);
    v7 = (char)a0;
    *(char *)(v55 + 0x10) = v7;
    if (!a1) {
      *(short *)v40 = 0;
      v47 = *v40;
      *(char *)(a0 + 0xc) = v7;
      *(int *)(v47 + 0x34) = v27;
      v12 = 0x832fed8;
      v56 = (int *)(v62 * v55 + (int)v40);
      v3 = *(short *)v40;
      v8 = (char)(v3 * 2);
      *(char *)(v47 + 9) = v8;
      v15 = 0x832ff10;
      v13 = 0x832fee8;
      *(int **)(v3 * 2 + v12) = v56;
      *(char *)(v15 + 9) = v13;
      *(int *)(a0 + 0x44) = v12;
      *(short *)(v47 + v13) = v47;
      v24 = v56[0x19];
      *(char *)(v15 + v24) = v8;
      *(int *)(v47 + 0x14) = a2 + 0x9a;
      *(char *)(v13 + 0xd) = v47;
      *(int *)(v15 + 0x54) = v47;
      *(char *)(v47 + 9) = v15 << 1;
      v16 = 0x832ff34;
      v14 = 0x832ff0c;
      *(int *)(0x832ff0c + 0x14) = a0;
      v48 = *(int *)(v14 + 100);
      v41 = *(unsigned int *)(v16 + 0x44);
      *(char *)(v16 + 0xd) = v24;
      v49 = *(int *)(v16 + 0x14);
      *(unsigned int *)(v16 + 0x14) = *(unsigned int *)(v48 + 0x14);
      v57 = *(int *)(v41 + 100);
      *(int *)(v41 + 0x30) = v49;
      *(char *)(a0 + 0xc) = v7;
      *(int *)(v49 + 0x34) = a2 + 0x9a;
      v37 = *(short *)(v24 + v41);
      v50 = *(int *)(v41 + 100);
      *(char *)(a2 + 0xfc) = (char)*(unsigned int *)(a0 + 0x74);
      *(char *)(v37 + 9) = a2 + 0xe7;
      *(char *)(v37 + 0x11) = v24;
      *(char *)(v37 + v41) = v41;
      *(int *)(v50 + 0x44) = a0;
      *(int *)(v41 + 0x30) = v50;
      *(char *)(a0 + 0xc) = v7;
      *(int *)(v50 + 0x34) = a2 + 0xe7;
      v4 = *(unsigned short *)(v24 + v41);
      *(unsigned int *)(v50 + 0x54) = v57 + v41 * 2;
      v28 = v50 * (a2 + 0x134);
      *(char *)(v50 + 9) = v4;
      v51 = v41 >> 0x17;
      v20 = (int)v51 >> 3;
      *(char *)(v51 + 9) = v41 >> 0xf;
      v17 = 0x832ff78;
      *(unsigned int *)(0x832ff78 + 0x30) = v51;
      v9 = (char)v20;
      *(char *)(v20 + 0xc) = v9;
      *(int *)(v51 + 0x34) = v28;
      v38 = *(short *)(0x832fff0 + v17);
      *(int *)(0x832fff0 + 0x14) = v38;
      *(int *)(v38 + 0x54) = v28 + 0x4d;
      *(char *)(v51 + 9) = v38 << 1;
      *(unsigned int *)(0x832ffcc + 0x30) = v51;
      *(char *)(v20 + 0xc) = v9;
      *(int *)(v51 + 0x34) = v28 + 0x4d;
      v52 = *(int *)(0x832ff68 + 0x74);
      v1 = *(unsigned char *)(v20 + 1);
      v31 = *(unsigned int *)(0x832ff68 + 4);
      v25 = *(int *)(0x832ff68 + 100);
      *(int *)(0x832ff68 + 0x54) = 0x832ffc0 + v17 + 0x832ffcc;
      *(int *)(v1 + 0x30) = v52;
      *(char *)(v20 + 0xc) = v9;
      *(int *)(v52 + 0x34) = v28 + 0x9a;
      v18 = 0x832ff88;
      v42 = *(short *)(v25 + 0x832fff8);
      *(int *)(v20 + 0x34) = v25;
      *(char *)(v52 + 0x11) = v31;
      *(int *)(v42 * v18 + 0x24) = v25;
      v32 = *(unsigned int *)(v52 + 4);
      *(int *)(v42 + 0x54) = v42;
      *(char *)(v42 + 0x11) = v52;
      *(int *)(v42 + 0x30) = v52;
      *(char *)(v20 + 0xc) = v9;
      *(int *)(v52 + 0x34) = v28 + 0xe7;
      *(int *)(v28 + 0x188) = 0x832ffac;
      *(char *)(v52 + 0x11) = v32;
      v43 = *(int *)(v25 + 0x74);
      *(int *)(0x832ffac + 0x54) = 0x832ffac;
      *(int *)(v43 + 0x30) = v52;
      *(char *)(v20 + 0xc) = v9;
      *(int *)(v52 + 0x34) = v28 + 0x134;
      v21 = *(int *)(v28 + 0x1b5);
      *(int *)(*(short *)(v25 + 0x8330038) + 100) = v52;
      v10 = (char)(0x832ffc8 << 1);
      *(char *)(v52 + 9) = v10;
      *(int *)(v52 + 0x54) = v21;
      *(int *)(v52 + 0x14) = v28 + 0x181;
      v58 = *(unsigned int *)(0x8330054 + 100);
      v44 = *(int *)(0x83300e0 + 0x74);
      *(int *)(*(int *)(v52 + 0x14) + 0x54) = *(int *)(v52 + 0x14);
      *(int *)(v44 + 0x30) = v52;
      *(char *)(v21 + 0xc) = v21;
      *(int *)(v52 + 0x34) = v28 + 0x181;
      v5 = *(short *)(0x83300e0 + 0x8330070);
      *(int *)(v21 + 0x34) = 0x83300e0;
      *(char *)(v5 + 0x15) = (char)0x8330000;
      *(char *)(v21 + 0x11) = v10;
      *(char *)(v52 + 9) = (char)(0x8330000 * 2);
      *(short *)(0x8330000 * 2 + 0x833008c) = (short)v58 + (short)v44;
      v33 = *(unsigned int *)(0x8330014 + 0x74);
      *(int *)(0x833008c + 0x30) = v52;
      v53 = v52 + 3;
      v11 = (char)v33;
      *(char *)(v52 + 0xc) = v11;
      *(char *)(0x83300ac + 5) = v53;
      v45 = *(int *)(v52 + 0x17);
      v2 = *(unsigned char *)(v52 + 8);
      *(int *)(v45 + 0x30) = v53;
      *(char *)(v21 * 0x1000 + 0xc) = 0;
      *(unsigned int *)(v52 + 0x37) = (unsigned int)v2;
      v6 = *(short *)(0x83300fc + 0x83300c4);
      *(unsigned int *)(v2 + 0xa1) = v33;
      *(char *)(0x8330050 + 0x15) = v11;
      v29 = *(unsigned int *)(v52 + 0x17);
      v2 = *(unsigned char *)(v52 + 8);
      *(int *)(v6 + 0x30) = v53;
      *(char *)(v2 + 9) = (char)*(unsigned int *)(0x833011c + 0x54);
      *(unsigned int *)(v2 + 0x54) = 0x3a;
      *(unsigned char *)(v2 + 0x3a) = v2;
      *(char *)((unsigned int)v2 * 2 + 0x11) = v29;
      *(int *)(0x83300fc + 0x70) = (v53 + v45) * 0x2000 + -0xb8;
      halt_baddata(); // warn: Bad instruction - Truncating control flow here
    }
    v39 = v27 >> 0x10;
    v54 = v27 + a0;
    a1 = v39 - a0;
    a0 = 0x1f;
    a2 = 0x21;
    v34 = 0x23;
  }
  v61 = v39;
  v63 = v62;
  v65 = v36;
  v66 = v36;
  v67 = v36;
  v68 = v36;
  v70 = v36;
  v71 = v36;
  v72 = v36;
  v73 = v36;
  v74 = v36;
  v75 = v36;
  v76 = v36;
  v77 = v36;
  v78 = v36;
  v79 = v36;
  v80 = v36;
  v82 = (char *)v36;
  v83 = v36;
  v84 = v36;
  v85 = v36;
  v86 = v36;
  v87 = v36;
  v88 = v36;
  ext_081fc5bc(a0,a1,v27);
  if (v36 <= (signed char)v81) // branch-flip
    ext_08279482(v39,&Stack00000048);
  else {
    ext_08279482(v39,&Stack00000068);
    ext_0827946c(&Stack00000068,0x827961c,&Stack00000048);
  }
  if ('\0' <= (signed char)v69) // branch-flip
    ext_08279482(&Stack00000048,&Stack00000058);
  else {
    ext_08279482(&Stack00000048,&Stack00000068);
    ext_0827946c(&Stack00000068,0x827961c,&Stack00000058);
  }
  v35 = (int)(v60 + 0xf) >> 4;
  v26 = v60 & 0xf;
  if (v35) { // branch-flip
    if (!v26) {
      v22 = &Stack00000048;
      v19 = (char *)((v35 + -1) * 0x10);
      goto label_8279558;
    }
  }
  else {
    v35 = 1;
  }
  v19 = &Stack00000038;
  v23 = v19;
  for (v30 = 0; v30 != 0x10; v30 = v30 + 1) {
    if (v26 <= v30) { // branch-flip
      if (v26 != v30) // branch-flip
        *v23 = 0;
      else {
        *v23 = 0x80;
      }
    }
    else {
      *v23 = *(char *)((v35 + -1) * 0x10 + v30);
    }
    v23 = &v23[1];
  }
  v22 = &Stack00000058;
label_8279558:
  ext_0827946c(v19,v22,&Stack00000028);
  v82 = &Stack00000018;
  v83 = 0x10;
  v86 = 0x10;
  v78 = 0x10;
  for (v59 = 0; v59 < (unsigned int)(v35 - 1U); v59 = v59 + 1) {
    ext_0827946c();
    ext_081fc5bc(&Stack00000068,v39);
  }
  ext_0827946c();
  ext_081fc5bc(&Stack00000068,v39);
}
