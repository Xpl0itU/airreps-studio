#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t ext_081d97f4();
uint32_t ext_081d994c();
uint32_t ext_081e640c();
uint32_t ext_081f2d7c();
uint32_t ext_081f2df4();
uint32_t ext_081f2e48();
uint32_t ext_081f2f08();
uint32_t ext_081fdb00();
uint32_t ext_081fe100();
uint32_t ext_0820e158();
uint32_t ext_08221b84();
uint32_t ext_0824079c();
uint32_t ext_08240854();
uint32_t ext_0824d360();
uint32_t ext_0824d578();
uint32_t ext_08255668();
uint32_t ext_08255704();
uint32_t ext_08257d90();
uint32_t ext_08257dc4();
uint32_t ext_08257e1c();
uint32_t ext_08258040();
uint32_t ext_082580ec();
uint32_t ext_082581d4();
uint32_t ext_082582c4();
uint32_t ext_082582e8();
uint32_t ext_082582fc();
uint32_t ext_08258470();
uint32_t ext_082584dc();
uint32_t ext_082665c0();
uint32_t ext_082fd8c8();
uint32_t ext_08309260();
uint32_t fn_082584ec(char **a0, uint32_t a1, uint32_t a2, short *a3)
{
  char v1; // r6
  char v2; // r1
  char v3; // r7
  short v4; // tmp
  short v5; // tmp
  short v6; // tmp
  short v7; // tmp
  short v8; // tmp
  short v9; // r6
  short v10; // tmp
  char *v11; // r4
  unsigned int v12; // r2
  unsigned int v13; // r1
  char *v14; // r3
  int v15; // r0
  int v16; // stack - 0x44
  short *v17; // r0
  int v18; // r0
  unsigned int v19; // stack - 0x44
  int v20; // r7
  int v21; // r6
  unsigned int v22; // r0
  unsigned int v23; // r0
  unsigned int v24; // r1
  unsigned int v25; // r3
  unsigned int v26; // r3
  unsigned int v27; // r3
  char *v28; // r6
  unsigned int v29; // r0
  int v30; // r7
  short v31; // r8
  int v32; // r1
  short v33; // r9
  unsigned int v34; // stack - 0x30
  unsigned int v35; // stack - 0x38
  short *v36; // stack - 0x34
  int v37; // stack - 0x3c
  unsigned int v38; // stack - 0x2c
  int v39; // stack - 0x54
  int v40; // stack - 0x50
  unsigned int v41; // stack - 0x28
  unsigned int v42; // stack - 0x24
  
  v11 = 0x82587e8;
  if (a1 != 0x10) {
    if (a1 <= 0x10) {
      if (a1 != 1) { // branch-flip
        if (a1 != 7) {
          if (a1)
            return 0;
          if (!a2) {
            if (a0) {
              *a0 = 0x82587e8;
              ext_082665c0(v11,0,0x28);
              *(unsigned int *)&v11[8] = 0xff00ff;
              v13 = 0x82587fc;
              v12 = 0x82587f8;
              *(unsigned short *)&v11[0xc] = 0xff;
              *(unsigned short *)&v11[0x1e] = 0xff;
              v11[0x24] = '\xff';
              v11[0x25] = '\xff';
              v11[0x26] = '\xff';
              v11[0x27] = '\x7f';
              ext_081d97f4(0x10,v13,v12);
              ext_08258470();
              return 1;
            }
            return 1;
          }
          if (a2 == 1) {
            ext_081d994c(0x10);
            return 1;
          }
          return 1;
        }
        if (a2 != 0x8258800)
          return 0;
        v15 = ext_081fdb00();
        if (!a3)
          return 0;
        v28 = *a0;
        if (*(unsigned int *)&a3[4] & 0x100) {
          if (*(unsigned int *)&a3[6] & 0x100)
            return 0;
          v4 = *(short *)&v28[2];
          *(unsigned short *)&v28[0x1e] = 0xff;
          if ((int)*(short *)&v28[6] != (int)v4) {
            *(short *)&v28[6] = v4;
            ext_08257e1c(0,(int)v4,0x7fff,0);
          }
          v5 = *(short *)&v28[8];
          if ((int)*(short *)&v28[0xc] != (int)v5) {
            *(short *)&v28[0xc] = v5;
            ext_08257e1c(2,(int)v5,0x7fff,0);
          }
          v6 = *(short *)&v28[0xe];
          v7 = *(short *)&v28[0x14];
          if (((int)*(short *)&v28[0x12] != (int)v6) || ((int)*(short *)&v28[0x18] != (int)v7)) {
            *(short *)&v28[0x12] = v6;
            *(short *)&v28[0x18] = v7;
            ext_08257e1c(3,(int)v6,(int)v7,0);
          }
          if (v28[0x1c] != v28[0x1a]) {
            v28[0x1c] = v28[0x1a];
            if (v15 == 0x40) {
              ext_08240854(0x21,9);
              ext_0824079c(0,3,0x21,9,0,0,0,500);
              return 0;
            }
            return 0;
          }
          return 0;
        }
        if (0 <= (int)(*(unsigned int *)&a3[6] << 0x17))
          return 0;
        if (v15 != 0x20) {
          if (v15 == 0x40) {
            ext_082580ec(0,(int)*(short *)&v28[6],0x7fff);
            ext_082580ec(2,(int)*(short *)&v28[0xc],0x7fff);
            ext_082580ec(3,(int)*(short *)&v28[0x12],(int)*(short *)&v28[0x18]);
            return 0;
          }
          return 0;
        }
      }
      else {
        if (a2 != 2)
          return 0;
        if (((unsigned int)a3 & 0xff) == 1)
          return 0;
      }
      ext_08257dc4();
      return 0;
    }
    if (a1 != 0x21) {
      if (a1 != 0x22) {
        if (a1 != 0x12)
          return 0;
        v28 = *a0;
        v3 = 0x82587e8[0x20];
        ext_08309260(0x82587f0,0x82587ec,3,a2,*(unsigned int *)&a3[2],(unsigned char)*(char *)a3);
        if (a2 != 2) { // branch-flip
          if (a2 == 1) {
            v26 = *(unsigned int *)&a3[2];
            *(unsigned int *)&v28[0x24] = v26;
            v14 = 0x8258b28;
            if ((v26 & 0xfffffffd) != 4) { // branch-flip
              if (((v26 != 0x7fffffff) && (0x8258b28[8] = *(char *)a3, !v3)) && ((((*v14 && (!v14[4])) || ((v14[1] && (!v14[5])))) || ((v14[2] && (!v14[6]))))))
                ext_082582e8(1);
            }
            else {
              0x8258b28[9] = *(char *)a3;
            }
            v14 = 0x8258b28;
            if (*(char *)a3 != '\x04') {
              *(unsigned int *)&v28[8] = 0xff00ff;
              *(unsigned short *)&v28[0xc] = 0xff;
            }
            ext_081e640c(0xf317,v14,0xc);
          }
        }
        else {
          if (v3)
            ext_082582e8(0);
          *(unsigned short *)&v28[6] = 0;
          *(unsigned short *)&v28[0xc] = 0xff;
          *(unsigned short *)&v28[0x12] = 0;
          *(unsigned short *)&v28[0x18] = 0;
          v28[0x1c] = '\0';
        }
        ext_08257d90();
        if ((!ext_081fe100()) || (ext_081fdb00() == 0x40))
          ext_081f2e48(0,0,(*(uint32_t *)0x82587f4) != '\0');
        return 0;
      }
      v19 = ext_081fdb00();
      v20 = ext_0824d360();
      v21 = ext_0824d578();
      ext_08309260(0x8258b30,0x8258b40,4,v19,a2,v20,v21);
      switch(a2) {
        case 0x20:
        case 0x22:
          if (v21 == 1) {
            ext_082582c4(a2); // return-dupe
            return 1;
          }
          v24 = a2 & 0xff;
          if (v21) {
            v22 = 4;
            ext_081f2d7c(v22,v24); // return-dupe
            return 1;
          }
          break;
        case 0x21:
          if (v20) {
            ext_082582c4(a2);
            return 1;
          }
          break;
        case 0x23:
          if (((char *)a3)[1] == '\x02') {
            ext_082584dc(a3);
            return 1;
          }
          v2 = *(char *)a3;
          if ((v2 != '\x03') && (v2 != ' ')) {
            if (v20) {
              ext_082582fc(a3); // return-dupe
              return 1;
            }
          }
          else {
            if (v21 == 1) {
              ext_082582fc(a3);
              return 1;
            }
            if (v21) {
              v23 = 4;
              ext_081f2df4(v23,(unsigned char)v2,0); // return-dupe
              return 1;
            }
          }
          v23 = 1;
          ext_081f2df4(v23,(unsigned char)v2,0);
          return 1;
        default:
          return 1;
        
      }
      v24 = a2 & 0xff;
      v22 = 1;
      ext_081f2d7c(v22,v24);
      return 1;
    }
    v28 = *a0;
    v18 = ext_081fdb00();
    switch(a2) {
      case 0:
      case 2:
      case 3:
        v31 = (short)a3;
        if (a2) { // branch-flip
          if (a2 == 2) {
            if (*v28 == '\x02')
              return 1;
            if (((v18 != 0x20) || (*(short *)&v28[8] != 0xff)) || ((*(short *)&v28[0xc] == 1 && (v31 == 0))))
              *(short *)&v28[8] = v31;
            else {
              *(short *)&v28[8] = v31;
              ext_08257e1c(2,(int)*(short *)&v28[0xc],0x7fff,0);
            }
            goto label_82588f6;
          }
          if (a2 != 3) goto label_82588f6;
          v31 = *a3;
          v33 = a3[1];
          *(short *)&v28[0x14] = v33;
          *(short *)&v28[0xe] = v31;
          ext_08258040(1,(unsigned char)*(char *)&a3[2]);
        }
        else {
          *(short *)&v28[2] = v31;
label_82588f6:
          v33 = 0;
        }
        if (ext_081fe100()) {
          if (v18 != 0x40) {
            if (v18 == 0x20) {
              v41 = 0;
              v42 = 0;
              v38 = CONCAT22(v33,v31);
              ext_08255668(0x21,a2,&v38,0xc);
              return 1;
            }
            return 1;
          }
          ext_082581d4(a2 & 0xff,v28); // return-dupe
          return 1;
        }
        if (a2) { // branch-flip
          if (a2 != 2) { // branch-flip
            if (a2 != 3)
              return 1;
            v32 = *(short *)&v28[0xe];
            if (((*(short *)&v28[0x12] == v32) && (*(short *)&v28[0x14] == *(short *)&v28[0x18])) || (0x8258b28[6]))
              return 1;
            v30 = *(short *)&v28[0x14];
            *(short *)&v28[0x12] = *(short *)&v28[0xe];
            *(short *)&v28[0x18] = *(short *)&v28[0x14];
            v29 = 3;
            v25 = 0;
          }
          else {
            v32 = *(short *)&v28[8];
            if ((*(short *)&v28[0xc] == v32) || (0x8258b28[5]))
              return 1;
            *(short *)&v28[0xc] = *(short *)&v28[8];
            v30 = 0x7fff;
            v29 = 2;
            v25 = 0;
          }
        }
        else {
          v32 = *(short *)&v28[2];
          if ((*(short *)&v28[6] == v32) || (0x8258b28[4]))
            return 1;
          *(short *)&v28[6] = *(short *)&v28[2];
          v30 = 0x7fff;
          v29 = 0;
          v25 = 0;
        }
        ext_08257e1c(v29,v32,v30,v25); // return-dupe
        return 1;
      case 4:
      case 5:
        if (!a3) // warn: funcboundflow: fall-through reached the next function entry; truncating flow here
          return 1;
        ext_08309260(0x8258b30,0x8258b34,2,v18,(unsigned char)*(char *)a3);
        v2 = *(char *)a3;
        v38 = (unsigned int)*(unsigned short *)((int)a3 + 1) << 0x10;
        v41 = CONCAT22(((unsigned short *)&v41)[1],*(unsigned short *)((int)a3 + 3));
        if (!ext_082fd8c8((unsigned char)v2,&v38,0)) {
          if (*(char *)a3 != '\x03') // branch-flip
            *(unsigned short *)&v28[6] = *(unsigned short *)((int)a3 + 1);
          else {
            *(unsigned short *)&v28[0x12] = *(unsigned short *)((int)a3 + 1);
            *(unsigned short *)&v28[0x18] = *(unsigned short *)((int)a3 + 3);
          }
          if (v18 == 0x40) {
            if (*(char *)a3) { // branch-flip
              if (*(char *)a3 != '\x03')
                return 1;
              ext_08240854(0x21,9);
              v27 = 9;
            }
            else {
              ext_08240854(0x21,7);
              v27 = 7;
            }
            ext_0824079c(0,3,0x21,v27,0,0,0,500);
            return 1;
          }
          return 1;
        }
        return 1;
      case 7:
        ext_081f2f08((int)*(short *)(0x8258b38 + 6));
        return 1;
      case 8:
        v24 = 0x20;
        break;
      case 9:
        ext_08309260(0x8258b30,0x8258b3c,1,v18);
        v24 = 0x22;
        break;
      default:
        return 1;
      
    }
    v22 = 3;
    ext_081f2d7c(v22,v24);
    return 1;
  }
  if (*(char *)a3 != 'S')
    return 0;
  v37 = 0;
  v35 = 0;
  v36 = NULL;
  v34 = 0;
  ext_08255704(a3,&v37,&v35,&v36,&v34);
  if (v37 != 0x21) {
    if (v37 != 0x22)
      return 0;
    if (!v36)
      return 0;
    if (v35 != 0x23)
      return 1;
    v38 = CONCAT22(((unsigned short *)&v38)[1],*v36);
    a3 = (short *)&v38;
    ext_082582fc(a3);
    return 1;
  }
  if (!v36)
    return 0;
  v28 = *a0;
  v16 = ext_08221b84();
  if (v35 == 6) {
    v1 = *(char *)v36;
    v8 = *(short *)((int)v36 + 1);
    ext_08309260(0x82587f0,0x8258804,3,v16,(unsigned char)v1,(int)v8);
    ext_08258040(0,(unsigned char)v1);
    *(short *)0x82587e8[0x1e] = v8;
    return 1;
  }
  v9 = *v36;
  v32 = v9;
  if (v35 == 0xb) {
    ext_08309260(0x82587f0,0x8258808,3,v16,v32,(unsigned char)*(char *)&v36[1]);
    *(short *)0x82587e8[0x1e] = v9;
    return 1;
  }
  v10 = v36[1];
  v30 = v10;
  v39 = v32;
  v40 = v30;
  ext_08309260(0x82587f0,0x825880c,4,v16,v35,v32,v30);
  if (v16 == 0x40) {
    if (v35) { // branch-flip
      if (v35 != 2) { // branch-flip
        if (v35 == 3) {
          *(short *)&v28[0x10] = v9;
          *(short *)&v28[0x16] = v10;
        }
      }
      else {
        if (*v28 == '\x02')
          return 1;
        *(short *)&v28[10] = v9;
      }
    }
    else {
      *(short *)&v28[4] = v9;
    }
    a2 = v35;
    ext_082581d4(a2 & 0xff,v28);
    return 1;
  }
  if (v16 != 0x20)
    return 1;
  v38 = 0;
  v29 = v35; // branch-flip
  if (v35) {
    if (v35 == 2) {
      if (*v28 == '\x02')
        return 1;
      *(short *)&v28[0xc] = v9;
      goto label_8258798;
    }
    if (v35 != 3) // branch-flip
      v29 = 0;
    else {
      *(short *)&v28[0x12] = v9;
      *(short *)&v28[0x18] = v10;
    }
  }
  else {
    *(short *)&v28[6] = v9;
label_8258798:
    v30 = 0x7fff;
  }
  ext_08309260(0x82587f0,0x8258810,2,*(unsigned int *)&v36[2],(unsigned short)v36[4],v39,v40);
  v17 = &v36[2];
  v25 = (ext_0820e158(v17,&v38)) ? 0 : v38; // branch-flip
  ext_08257e1c(v29,v32,v30,v25);
  return 1;
}
