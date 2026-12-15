/*
 * func_082e61a4 — S865 CM4 image, flash 0x082E61A4, 518 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082e61a4  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082e61a8  sub sp, #0x1c
 *   0x082e61aa  mov r4, r0
 *   0x082e61ac  ldrh.w r7, [sp, #0x40]
 *   0x082e61b0  str r3, [sp]
 *   0x082e61b2  strd r7, r1, [sp, #4]
 *   0x082e61b6  mov sb, r1
 *   0x082e61b8  mov r5, r2
 *   0x082e61ba  ldr r1, [pc, #0x1f0]
 *   0x082e61bc  mov r8, r3
 *   0x082e61be  movs r2, #4
 *   0x082e61c0  mov r3, r0
 *   0x082e61c2  movs r0, #2
 *   0x082e61c4  bl #0x81fd344
 *   0x082e61c8  cmp r4, #1
 *   0x082e61ca  bhi #0x82e62bc
 *   0x082e61cc  ldr r6, [pc, #0x1e0]
 *   0x082e61ce  movs r3, #0x44
 *   0x082e61d0  mla r3, r3, r4, r6
 *   0x082e61d4  ldrh.w ip, [r3, #0x3c]
 *   0x082e61d8  cmp.w sb, #0
 *   0x082e61dc  bne #0x82e61fc
 *   0x082e61de  cbnz r5, #0x82e61fc
 *   0x082e61e0  cmp r7, ip
 *   0x082e61e2  beq.w #0x82e6326
 *   0x082e61e6  ldrh r2, [r3, #0x3e]
 *   0x082e61e8  cmp r2, r7
 *   0x082e61ea  beq.w #0x82e638e
 *   0x082e61ee  ldrh.w r3, [r3, #0x40]
 *   0x082e61f2  cmp r3, r7
 *   0x082e61f4  bne.w #0x82e6392
 *   0x082e61f8  movs r2, #2
 *   0x082e61fa  b #0x82e6328
 *   0x082e61fc  ldr r1, [pc, #0x1b4]
 *   0x082e61fe  ldr r2, [pc, #0x1b8]
 *   0x082e6200  ldr r3, [pc, #0x1b8]
 *   0x082e6202  ldrb.w r0, [sp, #0x44]
 *   0x082e6206  str.w sb, [r1, r4, lsl #2]
 *   0x082e620a  cmp r7, ip
 *   0x082e620c  str.w r5, [r2, r4, lsl #2]
 *   0x082e6210  strb r0, [r3, r4]
 *   0x082e6212  mov sl, r1
 *   0x082e6214  mov sb, r2
 *   0x082e6216  mov fp, r3
 *   0x082e6218  beq #0x82e6276
 *   0x082e621a  movs r3, #0x44
 *   0x082e621c  mla r3, r3, r4, r6
 *   0x082e6220  ldrh r2, [r3, #0x3e]
 *   0x082e6222  cmp r2, r7
 *   0x082e6224  beq #0x82e628e
 *   0x082e6226  ldrh.w r3, [r3, #0x40]
 *   0x082e622a  cmp r3, r7
 *   0x082e622c  beq #0x82e6292
 *   0x082e622e  movs r3, #0x44
 *   0x082e6230  mla r3, r3, r4, r6
 *   0x082e6234  ldrh r5, [r3, #0x3c]
 *   0x082e6236  cbnz r5, #0x82e6296
 *   0x082e6238  movs r3, #0x22
 *   0x082e623a  mla r3, r3, r4, r5
 *   0x082e623e  add.w r3, r6, r3, lsl #1
 *   0x082e6242  mov r2, r5
 *   0x082e6244  strh r7, [r3, #0x3c]
 *   0x082e6246  mov r1, r8
 *   0x082e6248  mov r0, r4
 *   0x082e624a  bl #0x82e6124
 *   0x082e624e  ldrb.w r0, [fp, r4]
 *   0x082e6252  bl #0x81fd1ec
 *   0x082e6256  cmp r7, #0xff
 *   0x082e6258  mov fp, r0
 *   0x082e625a  beq #0x82e6270
 *   0x082e625c  mov r0, r7
 *   0x082e625e  bl #0x82d0d34
 *   0x082e6262  cbnz r0, #0x82e62c8
 *   0x082e6264  ldr r1, [pc, #0x158]
 *   0x082e6266  mov r3, r7
 *   0x082e6268  movs r2, #1
 *   0x082e626a  mov r0, r2
 *   0x082e626c  bl #0x81fd344
 *   0x082e6270  cmp r5, #3
 *   0x082e6272  bne #0x82e6286
 *   0x082e6274  b #0x82e62a0
 *   0x082e6276  movs r5, #0
 *   0x082e6278  mov r2, r5
 *   0x082e627a  mov r1, r8
 *   0x082e627c  mov r0, r4
 *   0x082e627e  bl #0x82e6124
 *   0x082e6282  cmp r5, #3
 *   0x082e6284  beq #0x82e622e
 *   0x082e6286  movs r0, #0
 *   0x082e6288  add sp, #0x1c
 *   0x082e628a  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082e628e  movs r5, #1
 *   0x082e6290  b #0x82e6278
 *   0x082e6292  movs r5, #2
 *   0x082e6294  b #0x82e6278
 *   0x082e6296  ldrh r2, [r3, #0x3e]
 *   0x082e6298  cbz r2, #0x82e62c0
 *   0x082e629a  ldrh.w r3, [r3, #0x40]
 *   0x082e629e  cbz r3, #0x82e62c4
 *   0x082e62a0  movs r0, #0x44
 *   0x082e62a2  mla r4, r0, r4, r6
 *   0x082e62a6  ldr r1, [pc, #0x11c]
 *   0x082e62a8  ldrh.w r3, [r4, #0x40]
 *   0x082e62ac  str r3, [sp, #4]
 *   0x082e62ae  ldrh r3, [r4, #0x3e]
 *   0x082e62b0  str r3, [sp]
 *   0x082e62b2  ldrh r3, [r4, #0x3c]
 *   0x082e62b4  movs r2, #3
 *   0x082e62b6  movs r0, #2
 *   0x082e62b8  bl #0x81fd344
 *   0x082e62bc  movs r0, #0xff
 *   0x082e62be  b #0x82e6288
 *   0x082e62c0  movs r5, #1
 *   0x082e62c2  b #0x82e6238
 *   0x082e62c4  movs r5, #2
 *   0x082e62c6  b #0x82e6238
 *   0x082e62c8  adds r0, #6
 *   0x082e62ca  bl #0x82d5578
 *   0x082e62ce  cbnz r0, #0x82e62d8
 *   0x082e62d0  ldr r1, [pc, #0xf4]
 *   0x082e62d2  mov r3, r7
 *   0x082e62d4  movs r2, #1
 *   0x082e62d6  b #0x82e626a
 *   0x082e62d8  ldr r0, [r0, #0xc]
 *   0x082e62da  add.w r8, sp, #0x10
 *   0x082e62de  mov r1, r8
 *   0x082e62e0  adds r0, #0x48
 *   0x082e62e2  bl #0x8309e20
 *   0x082e62e6  ldr r2, [sp, #0x10]
 *   0x082e62e8  ldr.w sl, [sl, r4, lsl #2]
 *   0x082e62ec  bic r2, r2, #0xf0000000
 *   0x082e62f0  bic r2, r2, #3
 *   0x082e62f4  str r2, [sp, #0x10]
 *   0x082e62f6  cmp.w sl, #0
 *   0x082e62fa  beq #0x82e630a
 *   0x082e62fc  movs r3, #0
 *   0x082e62fe  str r3, [sp]
 *   0x082e6300  ldm.w r8, {r1, r2}
 *   0x082e6304  mov r3, fp
 *   0x082e6306  movs r0, #4
 *   0x082e6308  blx sl
 *   0x082e630a  ldr.w sb, [sb, r4, lsl #2]
 *   0x082e630e  cmp.w sb, #0
 *   0x082e6312  beq #0x82e6270
 *   0x082e6314  movs r3, #0
 *   0x082e6316  str r3, [sp]
 *   0x082e6318  str r7, [sp, #4]
 *   0x082e631a  ldm.w r8, {r1, r2}
 *   0x082e631e  mov r3, fp
 *   0x082e6320  movs r0, #4
 *   0x082e6322  blx sb
 *   0x082e6324  b #0x82e6270
 *   0x082e6326  mov r2, r5
 *   0x082e6328  movs r1, #0x22
 *   0x082e632a  mla r1, r1, r4, r2
 *   0x082e632e  adds r1, #0x1c
 *   0x082e6330  add.w r1, r6, r1, lsl #1
 *   0x082e6334  movs r5, #0
 *   0x082e6336  strh r5, [r1, #4]
 *   0x082e6338  add.w r1, r4, r4, lsl #4
 *   0x082e633c  add r1, r2
 *   0x082e633e  mov r3, r2
 *   0x082e6340  str.w r5, [r6, r1, lsl #2]
 *   0x082e6344  movs r1, #0x44
 *   0x082e6346  muls r1, r4, r1
 *   0x082e6348  adds r0, r2, #1
 *   0x082e634a  adds r3, #4
 *   0x082e634c  add.w r0, r1, r0, lsl #3
 *   0x082e6350  add.w r3, r1, r3, lsl #3
 *   0x082e6354  add r0, r6
 *   0x082e6356  add r3, r6
 *   0x082e6358  cmp r2, #3
 *   0x082e635a  str r5, [r0, #4]
 *   0x082e635c  str r5, [r3, #4]
 *   0x082e635e  beq #0x82e6392
 *   0x082e6360  add r6, r1
 *   0x082e6362  ldrh r3, [r6, #0x3c]
 *   0x082e6364  cmp r3, #0
 *   0x082e6366  bne #0x82e6286
 *   0x082e6368  ldrh r3, [r6, #0x3e]
 *   0x082e636a  cmp r3, #0
 *   0x082e636c  bne #0x82e6286
 *   0x082e636e  ldrh.w r5, [r6, #0x40]
 *   0x082e6372  cmp r5, #0
 *   0x082e6374  bne #0x82e6286
 *   0x082e6376  ldr r1, [pc, #0x54]
 *   0x082e6378  mov r2, r5
 *   0x082e637a  movs r0, #2
 *   0x082e637c  bl #0x81fd344
 *   0x082e6380  ldr r3, [pc, #0x30]
 *   0x082e6382  str.w r5, [r3, r4, lsl #2]
 *   0x082e6386  ldr r3, [pc, #0x30]
 *   0x082e6388  str.w r5, [r3, r4, lsl #2]
 *   0x082e638c  b #0x82e6286
 *   0x082e638e  movs r2, #1
 *   0x082e6390  b #0x82e6328
 *   0x082e6392  movs r0, #0x44
 *   0x082e6394  mla r4, r0, r4, r6
 *   0x082e6398  ldr r1, [pc, #0x34]
 *   0x082e639a  ldrh.w r3, [r4, #0x40]
 *   0x082e639e  str r3, [sp, #4]
 *   0x082e63a0  ldrh r3, [r4, #0x3e]
 *   0x082e63a2  str r3, [sp]
 *   0x082e63a4  ldrh r3, [r4, #0x3c]
 *   0x082e63a6  movs r2, #3
 *   0x082e63a8  b #0x82e62b6
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd1ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6124(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e20(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline __attribute__((always_inline)) uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline __attribute__((always_inline)) uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) uint32_t sh_rrx(uint32_t v, uint32_t c)
{   _shc = (int)(v & 1u); return (c << 31) | (v >> 1); }
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t func_082e61a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = 0;
    uint32_t r5 = 0;
    uint32_t r6 = 0;
    uint32_t r7 = 0;
    uint32_t r8 = 0;
    uint32_t r9 = 0;
    uint32_t r10 = 0;
    uint32_t r11 = 0;
    uint32_t r12 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L082e61a4;
L082e61a4:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r7 = *(volatile uint16_t *)((_frame + 1024));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 964)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 964)) + 4) = r1;
    r9 = r1;
    r5 = r2;
    r1 = 0x060D2BCEu;
    r8 = r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082e62bc;
L082e61cc:
    r6 = 0x14246614u;
    r3 = 0x00000044u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r4 + r6;
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 60));
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e61fc;
L082e61de:
    if (r5 != 0) goto L082e61fc;
L082e61e0:
    { int64_t _d = (int64_t)(r7) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r12)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e6326;
L082e61e6:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 62));
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e638e;
L082e61ee:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 64));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e6392;
L082e61f8:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e6328;
L082e61fc:
    r1 = 0x14246604u;
    r2 = 0x1424660Cu;
    r3 = 0x142465E8u;
    r0 = *(volatile uint8_t *)((_frame + 1028));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + (r4 << 2))) = (uint32_t)r9;
    { int64_t _d = (int64_t)(r7) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r12)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + (r4 << 2))) = (uint32_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r4)) = (uint8_t)r0;
    r10 = r1;
    r9 = r2;
    r11 = r3;
    if (fZ) goto L082e6276;
L082e621a:
    r3 = 0x00000044u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r4 + r6;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 62));
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e628e;
L082e6226:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 64));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e6292;
L082e622e:
    r3 = 0x00000044u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r4 + r6;
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 60));
    if (r5 != 0) goto L082e6296;
L082e6238:
    r3 = 0x00000022u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r4 + r5;
    r3 = r6 + sh_lsl(r3, 1u);
    r2 = r5;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 60)) = (uint16_t)r7;
    r1 = r8;
    r0 = r4;
    r0 = ext_082e6124(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + r4));
    r0 = ext_081fd1ec(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x000000FFu)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = r0;
    if (fZ) goto L082e6270;
L082e625c:
    r0 = r7;
    r0 = ext_082d0d34(r0, r1, r2, r3);
    if (r0 != 0) goto L082e62c8;
L082e6264:
    r1 = 0x060D2CCDu;
    r3 = r7;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082e626a:
    r0 = r2;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082e6270:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e6286;
L082e6274:
    goto L082e62a0;
L082e6276:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082e6278:
    r2 = r5;
    r1 = r8;
    r0 = r4;
    r0 = ext_082e6124(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e622e;
L082e6286:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082e6288:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082e628e:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e6278;
L082e6292:
    r5 = 0x00000002u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e6278;
L082e6296:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 62));
    if (r2 == 0) goto L082e62c0;
L082e629a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 64));
    if (r3 == 0) goto L082e62c4;
L082e62a0:
    r0 = 0x00000044u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0 * r4 + r6;
    r1 = 0x060D2C45u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 62));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082e62b6:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082e62bc:
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e6288;
L082e62c0:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e6238;
L082e62c4:
    r5 = 0x00000002u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e6238;
L082e62c8:
    { uint64_t _s = (uint64_t)(r0) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082d5578(r0, r1, r2, r3);
    if (r0 != 0) goto L082e62d8;
L082e62d0:
    r1 = 0x060D2D13u;
    r3 = r7;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e626a;
L082e62d8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    r8 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r1 = r8;
    { uint64_t _s = (uint64_t)(r0) + (0x00000048u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000048u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309e20(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 976));
    r10 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10 + (r4 << 2)));
    r2 = (r2 & ~0xF0000000u);
    r2 = (r2 & ~0x00000003u);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e630a;
L082e62fc:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r8 + 0);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r8 + 4);
    r3 = r11;
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r10)(r0, r1, r2, r3);
L082e630a:
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + (r4 << 2)));
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e6270;
L082e6314:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r7;
    r1 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r8 + 0);
    r2 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)r8 + 4);
    r3 = r11;
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r9)(r0, r1, r2, r3);
    goto L082e6270;
L082e6326:
    r2 = r5;
L082e6328:
    r1 = 0x00000022u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 * r4 + r2;
    { uint64_t _s = (uint64_t)(r1) + (0x0000001Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000001Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = r6 + sh_lsl(r1, 1u);
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 4)) = (uint16_t)r5;
    r1 = r4 + sh_lsl(r4, 4u);
    r1 = r1 + r2;
    r3 = r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + (r1 << 2))) = (uint32_t)r5;
    r1 = 0x00000044u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r1 + sh_lsl(r0, 3u);
    r3 = r1 + sh_lsl(r3, 3u);
    r0 = r0 + r6;
    r3 = r3 + r6;
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r5;
    if (fZ) goto L082e6392;
L082e6360:
    r6 = r6 + r1;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 60));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e6286;
L082e6368:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 62));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e6286;
L082e636e:
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 64));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082e6286;
L082e6376:
    r1 = 0x060D2DC5u;
    r2 = r5;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x14246604u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r4 << 2))) = (uint32_t)r5;
    r3 = 0x1424660Cu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r4 << 2))) = (uint32_t)r5;
    goto L082e6286;
L082e638e:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e6328;
L082e6392:
    r0 = 0x00000044u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0 * r4 + r6;
    r1 = 0x060D2D58u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 62));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 60));
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e62b6;
    return r0;
}
