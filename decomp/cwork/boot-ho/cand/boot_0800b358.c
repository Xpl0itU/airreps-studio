/*
 * boot_0800b358 — boot region, flash 0x0800B358, entry of shared-body
 * unit span [0x0800B358, 0x0800B5E8).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800b358  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0800b35c  vpush {d8}
 *   0x0800b360  sub sp, #0x1c
 *   0x0800b362  mov r7, r2
 *   0x0800b364  str r3, [sp]
 *   0x0800b366  ldr r3, [r0]
 *   0x0800b368  ldr r2, [r0, #0x14]
 *   0x0800b36a  mvns r3, r3
 *   0x0800b36c  cmp r2, r3
 *   0x0800b36e  mov r4, r0
 *   0x0800b370  beq.w #0x800b5ae
 *   0x0800b374  b #0x800b374
 *   0x0800b376  ldr.w r6, [r5, #0x1ac]
 *   0x0800b37a  lsls r6, r6, #1
 *   0x0800b37c  subs r3, r6, #1
 *   0x0800b37e  and.w r3, r3, r8
 *   0x0800b382  subs r6, r6, r3
 *   0x0800b384  ldr r3, [sp]
 *   0x0800b386  cmp r6, r3
 *   0x0800b388  it hs
 *   0x0800b38a  mov r6, r3
 *   0x0800b38c  mov.w sb, #1
 *   0x0800b390  movs r1, #0
 *   0x0800b392  mov r0, r4
 *   0x0800b394  str.w sb, [r5, #0x688]
 *   0x0800b398  bl #0x800aff8
 *   0x0800b39c  adds r0, #0x79
 *   0x0800b39e  beq #0x800b390
 *   0x0800b3a0  bl #0x800a348
 *   0x0800b3a4  ldrb.w r3, [r5, #0x684]
 *   0x0800b3a8  mov sl, r0
 *   0x0800b3aa  cbz r3, #0x800b3b2
 *   0x0800b3ac  bl #0x800b7b8
 *   0x0800b3b0  b #0x800b390
 *   0x0800b3b2  movs r3, #2
 *   0x0800b3b4  str.w r3, [r5, #0x688]
 *   0x0800b3b8  lsls r3, r7, #4
 *   0x0800b3ba  bpl #0x800b4a8
 *   0x0800b3bc  ldr r2, [pc, #0x214]
 *   0x0800b3be  mov r3, r7
 *   0x0800b3c0  adds r1, r7, r6
 *   0x0800b3c2  cmp r3, r1
 *   0x0800b3c4  bne #0x800b49e
 *   0x0800b3c6  ldr.w fp, [pc, #0x20c]
 *   0x0800b3ca  movs r3, #1
 *   0x0800b3cc  strb.w r3, [r4, #0xc4]
 *   0x0800b3d0  mov r0, r4
 *   0x0800b3d2  bl #0x800a400
 *   0x0800b3d6  mov r0, r8
 *   0x0800b3d8  bl #0x800a4ac
 *   0x0800b3dc  ldrb.w r2, [r4, #0xc5]
 *   0x0800b3e0  cmp r2, #4
 *   0x0800b3e2  ldr.w r2, [r4, #0xb0]
 *   0x0800b3e6  mov.w r3, #1
 *   0x0800b3ea  ldrb.w sb, [r2]
 *   0x0800b3ee  bne #0x800b4b6
 *   0x0800b3f0  orr.w sb, sb, r0, lsl #8
 *   0x0800b3f4  lsrs r0, r0, #0x18
 *   0x0800b3f6  strb.w r0, [sp, #0x14]
 *   0x0800b3fa  mov r1, r7
 *   0x0800b3fc  adds r2, r6, r3
 *   0x0800b3fe  add r0, sp, #0x14
 *   0x0800b400  cmp r3, #4
 *   0x0800b402  mov r7, r1
 *   0x0800b404  beq #0x800b40a
 *   0x0800b406  cmp r3, r2
 *   0x0800b408  blo #0x800b4ac
 *   0x0800b40a  cmp r6, #3
 *   0x0800b40c  mov r3, r6
 *   0x0800b40e  it lo
 *   0x0800b410  movs r3, #3
 *   0x0800b412  subs r3, #3
 *   0x0800b414  str r3, [sp, #4]
 *   0x0800b416  ldr r3, [pc, #0x1c0]
 *   0x0800b418  ldr r2, [sp, #0x14]
 *   0x0800b41a  str r2, [r3, #4]
 *   0x0800b41c  ldr r2, [sp, #4]
 *   0x0800b41e  movs r0, #8
 *   0x0800b420  bl #0x800a360
 *   0x0800b424  ldr r3, [pc, #0x1b0]
 *   0x0800b426  ldr r2, [pc, #0x1b4]
 *   0x0800b428  str.w sb, [r3]
 *   0x0800b42c  ldrb.w r3, [r4, #0xc5]
 *   0x0800b430  adds r3, #1
 *   0x0800b432  add r3, r6
 *   0x0800b434  str r3, [r2, #0x10]
 *   0x0800b436  movs r3, #0
 *   0x0800b438  str r3, [r2, #0x14]
 *   0x0800b43a  ldrh.w r0, [r4, #0xc6]
 *   0x0800b43e  movs r3, #1
 *   0x0800b440  strb.w r3, [r5, #0x685]
 *   0x0800b444  bl #0x800b634
 *   0x0800b448  ldrh.w r0, [r4, #0xc6]
 *   0x0800b44c  bl #0x800b5e8
 *   0x0800b450  subs r3, r6, #1
 *   0x0800b452  add.w r2, fp, r3
 *   0x0800b456  mov r0, sl
 *   0x0800b458  ldrb.w r3, [fp, r3]
 *   0x0800b45c  str r2, [sp, #8]
 *   0x0800b45e  str r3, [sp, #0xc]
 *   0x0800b460  bl #0x800b7b8
 *   0x0800b464  movs r3, #4
 *   0x0800b466  str.w r3, [r5, #0x688]
 *   0x0800b46a  ldr r3, [sp, #8]
 *   0x0800b46c  mov.w sb, #0
 *   0x0800b470  ldrb.w fp, [r3]
 *   0x0800b474  strd sb, sb, [sp, #0x10]
 *   0x0800b478  bl #0x800a348
 *   0x0800b47c  ldr.w r3, [r4, #0xb0]
 *   0x0800b480  vmov s16, r0
 *   0x0800b484  ldrb r1, [r3, #0x10]
 *   0x0800b486  mov r0, r4
 *   0x0800b488  bl #0x800b650
 *   0x0800b48c  ldrb.w r3, [r5, #0x684]
 *   0x0800b490  add.w sl, r8, r6
 *   0x0800b494  cbz r3, #0x800b4e4
 *   0x0800b496  ldrb.w r3, [r5, #0x685]
 *   0x0800b49a  cbnz r3, #0x800b4cc
 *   0x0800b49c  b #0x800b49c
 *   0x0800b49e  ldrb r0, [r3], #1
 *   0x0800b4a2  strb r0, [r2], #1
 *   0x0800b4a6  b #0x800b3c2
 *   0x0800b4a8  mov fp, r7
 *   0x0800b4aa  b #0x800b3ca
 *   0x0800b4ac  ldrb r7, [r1], #1
 *   0x0800b4b0  strb r7, [r3, r0]
 *   0x0800b4b2  adds r3, #1
 *   0x0800b4b4  b #0x800b400
 *   0x0800b4b6  bic r0, r0, #0xff
 *   0x0800b4ba  orr.w sb, sb, r0
 *   0x0800b4be  mov r2, r6
 *   0x0800b4c0  mov r1, r7
 *   0x0800b4c2  movs r0, #4
 *   0x0800b4c4  bl #0x800a360
 *   0x0800b4c8  str r6, [sp, #4]
 *   0x0800b4ca  b #0x800b424
 *   0x0800b4cc  ldr r3, [pc, #0x110]
 *   0x0800b4ce  ldrb.w fp, [r3]
 *   0x0800b4d2  cmp.w fp, #0
 *   0x0800b4d6  bne #0x800b590
 *   0x0800b4d8  mov r0, r4
 *   0x0800b4da  bl #0x800afac
 *   0x0800b4de  mov r3, fp
 *   0x0800b4e0  mov sb, r3
 *   0x0800b4e2  b #0x800b514
 *   0x0800b4e4  ldr.w r2, [r4, #0xac]
 *   0x0800b4e8  ldrb r2, [r2]
 *   0x0800b4ea  ands r0, r2
 *   0x0800b4ec  bne #0x800b4e0
 *   0x0800b4ee  ldr.w r3, [r5, #0x68c]
 *   0x0800b4f2  ldrb sb, [sl, #-0x1]
 *   0x0800b4f6  strb.w r0, [r5, #0x685]
 *   0x0800b4fa  cmp r3, #2
 *   0x0800b4fc  it hi
 *   0x0800b4fe  str.w r0, [r5, #0x68c]
 *   0x0800b502  str.w r0, [r5, #0x688]
 *   0x0800b506  movs r3, #0
 *   0x0800b508  cmp fp, sb
 *   0x0800b50a  ite eq
 *   0x0800b50c  mov.w sb, #1
 *   0x0800b510  mov.w sb, #-1
 *   0x0800b514  vmov r0, s16
 *   0x0800b518  bl #0x800b7b8
 *   0x0800b51c  cbz r3, #0x800b54c
 *   0x0800b51e  mov r0, r3
 *   0x0800b520  add r1, sp, #0x10
 *   0x0800b522  bl #0x800c0e0
 *   0x0800b526  movs r3, #0
 *   0x0800b528  cmp r3, #0x3b
 *   0x0800b52a  bls #0x800b594
 *   0x0800b52c  bl #0x800a348
 *   0x0800b530  ldr r2, [pc, #0xac]
 *   0x0800b532  movs r3, #0
 *   0x0800b534  strb r3, [r2]
 *   0x0800b536  bl #0x800b7b8
 *   0x0800b53a  add r1, sp, #0x14
 *   0x0800b53c  movs r0, #1
 *   0x0800b53e  bl #0x800c0e0
 *   0x0800b542  ldr.w r3, [r5, #0x718]
 *   0x0800b546  adds r3, #1
 *   0x0800b548  str.w r3, [r5, #0x718]
 *   0x0800b54c  mov r0, r4
 *   0x0800b54e  bl #0x800ac48
 *   0x0800b552  movs r3, #5
 *   0x0800b554  str.w r3, [r5, #0x688]
 *   0x0800b558  cbz r0, #0x800b5a4
 *   0x0800b55a  mov.w sb, #-1
 *   0x0800b55e  ldr r3, [sp, #4]
 *   0x0800b560  add r7, r3
 *   0x0800b562  ldr r3, [sp]
 *   0x0800b564  cmp.w sb, #1
 *   0x0800b568  sub.w r3, r3, r6
 *   0x0800b56c  str r3, [sp]
 *   0x0800b56e  beq #0x800b5ce
 *   0x0800b570  ldr r3, [sp, #8]
 *   0x0800b572  ldr r2, [sp, #0xc]
 *   0x0800b574  ldrb r3, [r3]
 *   0x0800b576  cmp r3, r2
 *   0x0800b578  beq #0x800b5be
 *   0x0800b57a  movs r3, #0
 *   0x0800b57c  strb.w r3, [r4, #0xc4]
 *   0x0800b580  mvn sb, #1
 *   0x0800b584  mov r0, sb
 *   0x0800b586  add sp, #0x1c
 *   0x0800b588  vpop {d8}
 *   0x0800b58c  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0800b590  movs r3, #1
 *   0x0800b592  b #0x800b514
 *   0x0800b594  add r1, sp, #0x14
 *   0x0800b596  movs r0, #1
 *   0x0800b598  bl #0x800c0e0
 *   0x0800b59c  ldrd r2, r3, [sp, #0x10]
 *   0x0800b5a0  subs r3, r3, r2
 *   0x0800b5a2  b #0x800b528
 *   0x0800b5a4  cmp.w sb, #0
 *   0x0800b5a8  beq.w #0x800b464
 *   0x0800b5ac  b #0x800b55e
 *   0x0800b5ae  ldr r5, [pc, #0x34]
 *   0x0800b5b0  mov r8, r1
 *   0x0800b5b2  mov.w sb, #0
 *   0x0800b5b6  ldr r3, [sp]
 *   0x0800b5b8  cmp r3, #0
 *   0x0800b5ba  bne.w #0x800b376
 *   0x0800b5be  movs r3, #0
 *   0x0800b5c0  cmp.w sb, #1
 *   0x0800b5c4  strb.w r3, [r4, #0xc4]
 *   0x0800b5c8  it eq
 *   0x0800b5ca  mov sb, r3
 *   0x0800b5cc  b #0x800b584
 *   0x0800b5ce  mov r8, sl
 *   0x0800b5d0  b #0x800b5b6
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800a348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a360(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a400(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a4ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800ac48(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800afac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800aff8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b5e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b634(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b7b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800c0e0(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_0800b358"), used))
uint32_t boot_0800b358(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s16 = 0;
    uint32_t s17 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0800b358;
L0800b358:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 980) = s16;
    *(uint32_t *)(_frame + 984) = s17;
    r7 = r2;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r3 = ~r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (fZ) goto L0800b5ae;
L0800b374:
    goto L0800b374;
L0800b376:
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 428));
    r6 = sh_lsl(r6, 0x00000001u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (r3 & r8);
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = *(volatile uint32_t *)((_frame + 952));
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = r3;
    }
    r9 = 0x00000001u;
L0800b390:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1672)) = (uint32_t)r9;
    r0 = ext_0800aff8(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000079u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000079u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L0800b390;
L0800b3a0:
    r0 = ext_0800a348(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1668));
    r10 = r0;
    if (r3 == 0) goto L0800b3b2;
L0800b3ac:
    r0 = ext_0800b7b8(r0, r1, r2, r3);
    goto L0800b390;
L0800b3b2:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1672)) = (uint32_t)r3;
    r3 = sh_lsl(r7, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800b4a8;
L0800b3bc:
    r2 = 0x04015698u;
    r3 = r7;
    { uint64_t _s = (uint64_t)(r7) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
L0800b3c2:
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b49e;
L0800b3c6:
    r11 = 0x04015698u;
L0800b3ca:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 196)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_0800a400(r0, r1, r2, r3);
    r0 = r8;
    r0 = ext_0800a4ac(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 197));
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r3 = 0x00000001u;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    if (!fZ) goto L0800b4b6;
L0800b3f0:
    r9 = (r9 | sh_lsl(r0, 8u));
    r0 = sh_lsr(r0, 0x00000018u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)((_frame + 972)) = (uint8_t)r0;
    r1 = r7;
    { uint64_t _s = (uint64_t)(r6) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
L0800b400:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r1;
    if (fZ) goto L0800b40a;
L0800b406:
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L0800b4ac;
L0800b40a:
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fC) {
        r3 = 0x00000003u;
    }
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = 0xA0070800u;
    r2 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)((_frame + 956));
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800a360(r0, r1, r2, r3);
L0800b424:
    r3 = 0xA0070800u;
    r2 = 0xA0070000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r9;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 197));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 + r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint32_t)r3;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 198));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1669)) = (uint8_t)r3;
    r0 = ext_0800b634(r0, r1, r2, r3);
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 198));
    r0 = ext_0800b5e8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = r11 + r3;
    r0 = r10;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r11 + r3));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
L0800b464:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1672)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 960));
    r9 = 0x00000000u;
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint32_t *)((_frame + 968)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r9;
    r0 = ext_0800a348(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    s16 = r0;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r0 = r4;
    r0 = ext_0800b650(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1668));
    r10 = r8 + r6;
    if (r3 == 0) goto L0800b4e4;
L0800b496:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1669));
    if (r3 != 0) goto L0800b4cc;
L0800b49c:
    goto L0800b49c;
L0800b49e:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r0;
    r2 += 1;
    goto L0800b3c2;
L0800b4a8:
    r11 = r7;
    goto L0800b3ca;
L0800b4ac:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r0)) = (uint8_t)r7;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800b400;
L0800b4b6:
    r0 = (r0 & ~0x000000FFu);
    r9 = (r9 | r0);
    r2 = r6;
    r1 = r7;
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800a360(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r6;
    goto L0800b424;
L0800b4cc:
    r3 = 0x040094EFu;
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b590;
L0800b4d8:
    r0 = r4;
    r0 = ext_0800afac(r0, r1, r2, r3);
    r3 = r11;
L0800b4e0:
    r9 = r3;
    goto L0800b514;
L0800b4e4:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = (r0 & r2);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b4e0;
L0800b4ee:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1676));
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + -1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1669)) = (uint8_t)r0;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fC && !fZ)) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1676)) = (uint32_t)r0;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1672)) = (uint32_t)r0;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r11) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r9)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r9 = 0x00000001u;
    }
    if (!fZ) {
        r9 = 0xFFFFFFFFu;
    }
L0800b514:
    r0 = s16;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
    if (r3 == 0) goto L0800b54c;
L0800b51e:
    r0 = r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000010u;
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800b528:
    { int64_t _d = (int64_t)(r3) - (0x0000003Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Bu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0800b594;
L0800b52c:
    r0 = ext_0800a348(r0, r1, r2, r3);
    r2 = 0x040094EFu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1816));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1816)) = (uint32_t)r3;
L0800b54c:
    r0 = r4;
    r0 = ext_0800ac48(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1672)) = (uint32_t)r3;
    if (r0 == 0) goto L0800b5a4;
L0800b55a:
    r9 = 0xFFFFFFFFu;
L0800b55e:
    r3 = *(volatile uint32_t *)((_frame + 956));
    r7 = r7 + r3;
    r3 = *(volatile uint32_t *)((_frame + 952));
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 - r6;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    if (fZ) goto L0800b5ce;
L0800b570:
    r3 = *(volatile uint32_t *)((_frame + 960));
    r2 = *(volatile uint32_t *)((_frame + 964));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800b5be;
L0800b57a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 196)) = (uint8_t)r3;
    r9 = ~0x00000001u;
L0800b584:
    r0 = r9;
    s16 = *(uint32_t *)(_frame + 980);
    s17 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800b590:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0800b514;
L0800b594:
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + 0x00000014u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 968));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L0800b528;
L0800b5a4:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800b464;
L0800b5ac:
    goto L0800b55e;
L0800b5ae:
    r5 = 0x04015000u;
    r8 = r1;
    r9 = 0x00000000u;
L0800b5b6:
    r3 = *(volatile uint32_t *)((_frame + 952));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800b376;
L0800b5be:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 196)) = (uint8_t)r3;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r9 = r3;
    }
    goto L0800b584;
L0800b5ce:
    r8 = r10;
    goto L0800b5b6;
    return r0;
}
