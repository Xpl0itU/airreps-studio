#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint64_t ulonglong;
typedef int64_t slonglong;
uint32_t fn_081ca1ac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
  bool v1; // tmp
  unsigned int v2; // tmp
  int v3; // tmp
  int v4; // tmp
  bool v5; // cy
  bool v6; // cy
  unsigned int v7; // tmp
  unsigned int v8; // tmp
  unsigned char v9; // tmp
  unsigned int v10; // tmp
  bool v11; // tmp
  unsigned int v12; // r0
  unsigned int v13; // r0
  unsigned int v14; // r0
  unsigned int v15; // r0
  unsigned int v16; // r0
  unsigned int v17; // r1
  int v18; // r1
  unsigned int v19; // r1
  unsigned int v20; // r1
  unsigned int v21; // r1
  unsigned int v22; // r1
  unsigned int v23; // r2
  int v24; // r2
  int v25; // r2
  unsigned int v26; // r3
  int v27; // r3
  int v28; // r3
  unsigned int v29; // r4
  unsigned int v30; // r4
  int v31; // r4
  int v32; // r4
  unsigned int v33; // r4
  unsigned int v34; // r5
  unsigned int v35; // r12
  unsigned int v36; // lr
  bool v37; // zr
  bool v38; // zr
  bool v39; // zr
  bool v40; // zr
  bool v41; // zr
  bool v42; // cy
  bool v43; // cy
  bool v44; // cy
  bool v45; // cy
  bool v46; // ov
  
  v29 = a1 << 1;
  v37 = ((a1 ^ a3) & 0x7fffffff) == 0;
  v38 = v37 && a0 == a2;
  if (!v37 || a0 != a2)
    v38 = v29 == 0 && a0 == 0;
  if (!v38)
    v38 = !(a3 << 1) && a2 == 0;
  v3 = (int)v29 >> 0x15;
  if (!v38)
    v38 = v3 == -1;
  v4 = (int)(a3 << 1) >> 0x15;
  if (!v38)
    v38 = v4 == -1;
  if (v38) {
    if (v3 == -1 || v4 == -1) {
      v12 = a2;
      v22 = a3;
      if (v3 == -1) {
        v12 = a0;
        v22 = a1;
      }
      if (v3 != -1 || v4 != -1) {
        a2 = v12;
        a3 = v22;
      }
      v11 = (v22 & 0xfffff) == 0;
      v41 = v12 == 0 && v11;
      if (v12 == 0 && v11)
        v41 = a2 == 0 && !(a3 & 0xfffff);
      if (!v41 || v22 != a3)
        v22 |= 0x80000;
      return CONCAT44(v22,v12);
    }
    if ((a1 ^ a3) & 0x7fffffff || a0 != a2) {
      if (v29 == 0 && a0 == 0) {
        a0 = a2;
        a1 = a3;
      }
      return CONCAT44(a1,a0);
    }
    if (a1 != a3)
      return 0;
    if (!((a1 & 0x7fffffff) >> 0x14)) {
      v6 = (a0 & 0x80000000) != 0;
      v21 = a1 * 2 + (unsigned int)v6;
      if (CARRY4(a1,a1) || CARRY4(a1 * 2,(unsigned int)v6))
        v21 |= 0x80000000;
      return CONCAT44(v21,a0 << 1);
    }
    if (v29 <= 0xffbfffff)
      return CONCAT44(a1 + 0x100000,a0);
    a1 &= 0x80000000;
    return (unsigned long long)(a1 | 0x7ff00000) << 0x20;
  }
  v30 = (a1 & 0x7fffffff) >> 0x14;
  v2 = (a3 & 0x7fffffff) >> 0x14;
  v34 = v2 - v30;
  v39 = v34 != 0;
  if (v2 < v30)
    v34 = -v34;
  v13 = a0;
  v17 = a1;
  if (v39 && v30 <= v2) {
    v30 += v34;
    v13 = a2;
    v17 = a3;
    a2 = a0;
    a3 = a1;
  }
  if (0x37 <= v34)
    return CONCAT44(v17,v13);
  v18 = v17 & 0xfffff | 0x100000;
  if (v17 & 0x80000000) {
    v42 = v13 != 0;
    v13 = -v13;
    v18 = -v18 - (unsigned int)v42;
  }
  v26 = a3 & 0xfffff | 0x100000;
  if (a3 & 0x80000000) {
    v43 = a2 != 0;
    a2 = -a2;
    v26 = -v26 - (unsigned int)v43;
  }
  if (v30 == v34) {
    v26 ^= 0x100000;
    if (v30) // branch-flip
      v34 -= 1;
    else {
      v18 ^= 0x100000;
      v30 = 1;
    }
  }
  v36 = -v34 + 0x20;
  if (0x21 <= (int)v34) { // branch-flip
    v35 = (unsigned int)(-v34 + 0x40 & 0xff) < 32u ? (unsigned int)v26 << (-v34 + 0x40 & 0xff) : 0u;
    if (a2)
      v35 |= 2;
    v26 = (int)v26 >> (v34 - 0x20 & 0xff);
    v15 = v13 + v26;
    v18 += ((int)v26 >> 0x1f) + (unsigned int)CARRY4(v13,v26);
  }
  else {
    v35 = (unsigned int)(v36 & 0xff) < 32u ? (unsigned int)a2 << (v36 & 0xff) : 0u;
    a2 >>= v34 & 0xff;
    v14 = v13 + a2;
    v23 = (unsigned int)(v36 & 0xff) < 32u ? (unsigned int)v26 << (v36 & 0xff) : 0u;
    v15 = v14 + v23;
    v18 = v18 + CARRY4(v13,a2) + ((int)v26 >> (v34 & 0xff)) + (unsigned int)CARRY4(v14,v23);
  }
  a1 = v18 & 0x80000000;
  v19 = v18;
  if (v18 <= -1) {
    v44 = v35 == 0;
    v35 = -v35;
    v8 = -v15;
    v15 = -(unsigned int)!v44 - v15;
    v19 = -(unsigned int)(v44 <= v8) - v18;
  }
  if (0x100000 <= v19) {
    v31 = v30 - 1;
    if (0x200000 <= v19) {
      v7 = v19 & 1;
      v19 >>= 1;
      v9 = v15;
      v15 = (unsigned int)(v7 != 0) << 0x1f | v15 >> 1;
      v35 = (unsigned int)(v9 & 1) << 0x1f | v35 >> 1;
      v31 = v30;
      if (0xffc00000 <= v30 * 0x200000) {
        return (unsigned long long)(a1 | 0x7ff00000) << 0x20;
      }
    }
label_81ca2b8:
    v45 = 0x80000000 <= v35;
    if (v35 == 0x80000000)
      v45 = (v15 & 1) != 0;
    return CONCAT44(v19 + v31 * 0x100000 + (unsigned int)CARRY4(v15,(unsigned int)v45) | a1,v15 + v45);
  }
  v5 = (v35 & 0x80000000) != 0;
  v35 <<= 1;
  v10 = v15 * 2;
  v1 = CARRY4(v15,v15);
  v15 = v15 * 2 + (unsigned int)v5;
  v19 = v19 * 2 + (unsigned int)(v1 || CARRY4(v10,(unsigned int)v5));
  v31 = v30 - 2;
  if (v30 - 1 && 0xfffff < v19) goto label_81ca2b8;
  v16 = v15;
  v20 = v19;
  if (!v19) {
    v16 = 0;
    v20 = v15;
  }
  v27 = LZCOUNT(v20);
  if (!v19)
    v27 += 0x20;
  v28 = v27 - 0xb;
  v46 = SBORROW4(v28,0x20);
  v24 = v27 - 0x2b;
  v40 = v24 == 0;
  v25 = v24;
  if (v28 <= 0x1f) {
    v46 = SCARRY4(v24,0xc);
    v25 = v27 - 0x1f;
    v40 = v25 == 0;
    if (!v40 && -0xc <= v24) {
      v16 = (unsigned int)(v28 & 0xff) < 32u ? (unsigned int)v20 << (v28 & 0xff) : 0u;
      v20 >>= 0xc - v25 & 0xff;
      goto label_81ca330;
    }
    v24 = v28;
  }
  if (v40 || v25 < 0 != v46)
    v35 = 0x20 - v24;
  v20 = (unsigned int)(v24 & 0xff) < 32u ? (unsigned int)v20 << (v24 & 0xff) : 0u;
  if (v40 || v25 < 0 != v46) {
    v20 |= v16 >> (v35 & 0xff);
    v16 = (unsigned int)(v24 & 0xff) < 32u ? (unsigned int)v16 << (v24 & 0xff) : 0u;
  }
label_81ca330:
  if (v28 <= v31)
    return CONCAT44(v20 + (v31 - v28) * 0x100000 | a1,v16);
  v32 = ~(v31 - v28);
  if (v32 <= 0x1e) {
    if (v32 - 0x13 && -0xc <= (int)(v32 - 0x1f)) {
      v33 = 0xc - (v32 - 0x13);
      return CONCAT44(v18,v16 >> (0x20 - v33 & 0xff) | ((unsigned int)(v33 & 0xff) < 32u ? (unsigned int)v20 << (v33 & 0xff) : 0u)) & 0x80000000ffffffff;
    }
    v32 += 1;
    return CONCAT44(a1 | v20 >> (v32 & 0xff),v16 >> (v32 & 0xff) | ((unsigned int)(0x20 - v32 & 0xff) < 32u ? (unsigned int)v20 << (0x20 - v32 & 0xff) : 0u));
  }
  return CONCAT44(v18,v20 >> (v32 - 0x1f & 0xff)) & 0x80000000ffffffff;
}
