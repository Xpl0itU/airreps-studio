/*
 * func_082824b0 — S865 CM4 image, flash 0x082824B0, 696 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082824b0  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082824b4  sub sp, #0x34
 *   0x082824b6  strd r2, r3, [sp, #0x24]
 *   0x082824ba  mov r5, r0
 *   0x082824bc  mov r8, r1
 *   0x082824be  cbnz r1, #0x82824d0
 *   0x082824c0  ldr r2, [pc, #0x2a4]
 *   0x082824c2  movw r3, #0x223
 *   0x082824c6  add.w r1, r2, #0x45
 *   0x082824ca  mov r0, r8
 *   0x082824cc  bl #0x81fc7fc
 *   0x082824d0  ldr r6, [pc, #0x298]
 *   0x082824d2  ldr r3, [pc, #0x29c]
 *   0x082824d4  ldr r1, [r6]
 *   0x082824d6  ldr.w r4, [r3, r5, lsl #2]
 *   0x082824da  ldr r7, [pc, #0x298]
 *   0x082824dc  cmp r5, #2
 *   0x082824de  ite ne
 *   0x082824e0  add.w r1, r1, r5, lsl #2
 *   0x082824e4  ldrd fp, r1, [r1, #0x28]
 *   0x082824e8  sub.w r4, r8, r4
 *   0x082824ec  itt ne
 *   0x082824ee  ldr.w fp, [r1, #4]
 *   0x082824f2  ldr r1, [r1, #0xc]
 *   0x082824f4  ldr r0, [r4, #-0x4]
 *   0x082824f8  str r1, [sp, #0x1c]
 *   0x082824fa  ldrb r2, [r7]
 *   0x082824fc  ldr r1, [sp, #0x1c]
 *   0x082824fe  bic r3, r0, #0xc0000000
 *   0x08282502  subs r3, r3, r2
 *   0x08282504  add r1, fp
 *   0x08282506  cmp r2, #4
 *   0x08282508  add.w sb, r4, r3
 *   0x0828250c  str r1, [sp, #0x20]
 *   0x0828250e  bne #0x828253c
 *   0x08282510  ldr r2, [pc, #0x264]
 *   0x08282512  ldrh.w r1, [sb, #2]
 *   0x08282516  ldrh r2, [r2]
 *   0x08282518  cmp r1, r2
 *   0x0828251a  mov sl, sb
 *   0x0828251c  beq #0x8282568
 *   0x0828251e  ldr r3, [r4, r3]
 *   0x08282520  strd sb, r3, [sp, #0xc]
 *   0x08282524  ldr r3, [sp, #0x28]
 *   0x08282526  str r3, [sp, #8]
 *   0x08282528  ldr r3, [sp, #0x24]
 *   0x0828252a  strd r0, r3, [sp]
 *   0x0828252e  ldr r1, [pc, #0x24c]
 *   0x08282530  ldr r0, [pc, #0x24c]
 *   0x08282532  mov r3, r8
 *   0x08282534  movs r2, #6
 *   0x08282536  bl #0x81fc2e4
 *   0x0828253a  b #0x828256e
 *   0x0828253c  ldr r1, [pc, #0x238]
 *   0x0828253e  str r3, [sp, #0x2c]
 *   0x08282540  mov r0, sb
 *   0x08282542  bl #0x8283808
 *   0x08282546  mov.w sl, #0
 *   0x0828254a  ldr r2, [r4, #-0x4]
 *   0x0828254e  ldr r3, [sp, #0x2c]
 *   0x08282550  cmp r0, #0
 *   0x08282552  beq.w #0x8282748
 *   0x08282556  ldr r3, [r4, r3]
 *   0x08282558  strd sb, r3, [sp, #0xc]
 *   0x0828255c  ldr r3, [sp, #0x28]
 *   0x0828255e  str r3, [sp, #8]
 *   0x08282560  ldr r3, [sp, #0x24]
 *   0x08282562  strd r2, r3, [sp]
 *   0x08282566  b #0x828252e
 *   0x08282568  lsrs r2, r0, #0x1e
 *   0x0828256a  cmp r2, #1
 *   0x0828256c  bne #0x828251e
 *   0x0828256e  ldr r3, [r4, #-0x4]
 *   0x08282572  lsrs r3, r3, #0x1e
 *   0x08282574  cmp r3, #1
 *   0x08282576  beq #0x8282588
 *   0x08282578  ldr r2, [pc, #0x208]
 *   0x0828257a  movw r3, #0x242
 *   0x0828257e  add.w r1, r2, #0x45
 *   0x08282582  movs r0, #0
 *   0x08282584  bl #0x81fc7fc
 *   0x08282588  ldr r3, [r4, #-0x4]
 *   0x0828258c  ldr r2, [sp, #0x20]
 *   0x0828258e  bic r3, r3, #0xc0000000
 *   0x08282592  add r3, r4
 *   0x08282594  cmp r3, r2
 *   0x08282596  bls #0x82825a8
 *   0x08282598  ldr r2, [pc, #0x1ec]
 *   0x0828259a  movw r3, #0x243
 *   0x0828259e  add.w r1, r2, #0x45
 *   0x082825a2  movs r0, #0
 *   0x082825a4  bl #0x81fc7fc
 *   0x082825a8  ldrb r2, [r7]
 *   0x082825aa  cmp r2, #4
 *   0x082825ac  bne.w #0x8282752
 *   0x082825b0  ldr r3, [pc, #0x1c4]
 *   0x082825b2  ldrh.w r2, [sl, #2]
 *   0x082825b6  ldrh r3, [r3]
 *   0x082825b8  cmp r2, r3
 *   0x082825ba  beq #0x82825cc
 *   0x082825bc  ldr r2, [pc, #0x1cc]
 *   0x082825be  movw r3, #0x246
 *   0x082825c2  add.w r1, r2, #0x45
 *   0x082825c6  movs r0, #0
 *   0x082825c8  bl #0x81fc7fc
 *   0x082825cc  ldrh.w r2, [sl]
 *   0x082825d0  ldrh r3, [r4, #-0x4]
 *   0x082825d4  cmp r2, r3
 *   0x082825d6  beq #0x82825e8
 *   0x082825d8  ldr r2, [pc, #0x1b4]
 *   0x082825da  mov.w r3, #0x248
 *   0x082825de  add.w r1, r2, #0x45
 *   0x082825e2  movs r0, #0
 *   0x082825e4  bl #0x81fc7fc
 *   0x082825e8  bl #0x829688c
 *   0x082825ec  cbnz r5, #0x8282600
 *   0x082825ee  ldr r1, [r6]
 *   0x082825f0  ldr r2, [r4, #-0x4]
 *   0x082825f4  ldr r3, [r1, #0x34]
 *   0x082825f6  bic r2, r2, #0xc0000000
 *   0x082825fa  adds r3, #4
 *   0x082825fc  add r3, r2
 *   0x082825fe  str r3, [r1, #0x34]
 *   0x08282600  ldr r3, [r4, #-0x4]
 *   0x08282604  bic sb, r3, #0xc0000000
 *   0x08282608  ldrb r3, [r7]
 *   0x0828260a  str sb, [r4, #-0x4]
 *   0x0828260e  cmp r3, #4
 *   0x08282610  bne.w #0x8282732
 *   0x08282614  ldr r2, [sp, #0x20]
 *   0x08282616  add.w r3, r4, sb
 *   0x0828261a  cmp r3, r2
 *   0x0828261c  sub.w r8, r4, #4
 *   0x08282620  bhs #0x8282690
 *   0x08282622  blo #0x8282634
 *   0x08282624  ldr r2, [pc, #0x16c]
 *   0x08282626  movw r3, #0x259
 *   0x0828262a  add.w r1, r2, #0x45
 *   0x0828262e  movs r0, #0
 *   0x08282630  bl #0x81fc7fc
 *   0x08282634  ldr.w r1, [r4, sb]
 *   0x08282638  lsrs r0, r1, #0x1e
 *   0x0828263a  bne #0x8282690
 *   0x0828263c  ldr r2, [r4, #-0x4]
 *   0x08282640  bic r3, r2, #0xc0000000
 *   0x08282644  adds r3, #4
 *   0x08282646  bic r1, r1, #0xc0000000
 *   0x0828264a  add r3, r1
 *   0x0828264c  ldr r2, [sp, #0x1c]
 *   0x0828264e  str r3, [r4, #-0x4]
 *   0x08282652  bic r3, r3, #0xc0000000
 *   0x08282656  cmp r3, r2
 *   0x08282658  blo #0x8282668
 *   0x0828265a  ldr r2, [pc, #0x13c]
 *   0x0828265c  movw r3, #0x25e
 *   0x08282660  add.w r1, r2, #0x45
 *   0x08282664  bl #0x81fc7fc
 *   0x08282668  ldr r2, [r4, #-0x4]
 *   0x0828266c  ldrb r1, [r7]
 *   0x0828266e  bic r3, r2, #0xc0000000
 *   0x08282672  subs r3, r3, r1
 *   0x08282674  adds r1, r4, r3
 *   0x08282676  strh r2, [r4, r3]
 *   0x08282678  ldr r3, [pc, #0xfc]
 *   0x0828267a  ldr r3, [r3]
 *   0x0828267c  strh r3, [r1, #2]
 *   0x0828267e  ldr r3, [r6]
 *   0x08282680  cmp r5, #2
 *   0x08282682  itet ne
 *   0x08282684  add.w r3, r3, r5, lsl #2
 *   0x08282688  str.w r8, [r3, #0x30]
 *   0x0828268c  str.w r8, [r3, #0x14]
 *   0x08282690  ldrb r3, [r7]
 *   0x08282692  sub.w r2, r8, fp
 *   0x08282696  adds r1, r3, #4
 *   0x08282698  cmp r2, r1
 *   0x0828269a  bls #0x8282732
 *   0x0828269c  sub.w r3, r8, r3
 *   0x082826a0  ldrh.w sb, [r3]
 *   0x082826a4  rsb.w sb, sb, #-0xff0100
 *   0x082826a8  add.w sb, sb, #0xff0000
 *   0x082826ac  add.w sb, sb, #0xfc
 *   0x082826b0  add.w sl, r8, sb
 *   0x082826b4  cmp fp, sl
 *   0x082826b6  bls #0x82826c8
 *   0x082826b8  ldr r2, [pc, #0xe0]
 *   0x082826ba  mov.w r3, #0x270
 *   0x082826be  add.w r1, r2, #0x45
 *   0x082826c2  movs r0, #0
 *   0x082826c4  bl #0x81fc7fc
 *   0x082826c8  ldr.w r2, [r8, sb]
 *   0x082826cc  lsrs r0, r2, #0x1e
 *   0x082826ce  bne #0x8282732
 *   0x082826d0  ldr r3, [r4, #-0x4]
 *   0x082826d4  bic r3, r3, #0xc0000000
 *   0x082826d8  adds r3, #4
 *   0x082826da  add r3, r2
 *   0x082826dc  bic r3, r3, #0xc0000000
 *   0x082826e0  and r2, r2, #0xc0000000
 *   0x082826e4  orrs r3, r2
 *   0x082826e6  ldr r2, [sp, #0x1c]
 *   0x082826e8  str.w r3, [r8, sb]
 *   0x082826ec  bic r3, r3, #0xc0000000
 *   0x082826f0  cmp r3, r2
 *   0x082826f2  blo #0x8282702
 *   0x082826f4  ldr r2, [pc, #0xa8]
 *   0x082826f6  movw r3, #0x275
 *   0x082826fa  add.w r1, r2, #0x45
 *   0x082826fe  bl #0x81fc7fc
 *   0x08282702  ldr.w r2, [r8, sb]
 *   0x08282706  ldrb r3, [r7]
 *   0x08282708  bic r1, r2, #0xc0000000
 *   0x0828270c  rsb.w r3, r3, #4
 *   0x08282710  add r3, r1
 *   0x08282712  add.w r1, sl, r3
 *   0x08282716  strh.w r2, [sl, r3]
 *   0x0828271a  ldr r3, [pc, #0x5c]
 *   0x0828271c  ldr r3, [r3]
 *   0x0828271e  strh r3, [r1, #2]
 *   0x08282720  ldr r3, [r6]
 *   0x08282722  cmp r5, #2
 *   0x08282724  itet ne
 *   0x08282726  add.w r3, r3, r5, lsl #2
 *   0x0828272a  str.w sl, [r3, #0x30]
 *   0x0828272e  str.w sl, [r3, #0x14]
 *   0x08282732  bl #0x82968cc
 *   0x08282736  ldr r0, [r6]
 *   0x08282738  add.w r5, r0, r5, lsl #2
 *   0x0828273c  ldr r3, [r5, #0x40]
 *   0x0828273e  subs r3, #1
 *   0x08282740  str r3, [r5, #0x40]
 *   0x08282742  add sp, #0x34
 *   0x08282744  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08282748  lsrs r1, r2, #0x1e
 *   0x0828274a  cmp r1, #1
 *   0x0828274c  bne.w #0x8282556
 *   0x08282750  b #0x828256e
 *   0x08282752  ldr r1, [pc, #0x24]
 *   0x08282754  mov r0, sb
 *   0x08282756  bl #0x8283808
 *   0x0828275a  cmp r0, #0
 *   0x0828275c  beq.w #0x82825e8
 *   0x08282760  ldr r2, [pc, #0x40]
 *   0x08282762  movw r3, #0x24a
 *   0x08282766  b #0x82825de
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082824b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082824b0;
L082824b0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 972)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r3;
    r5 = r0;
    r8 = r1;
    if (r1 != 0) goto L082824d0;
L082824c0:
    r2 = 0x060DEFD3u;
    r3 = 0x0223u;
    r1 = r2 + 0x00000045u;
    r0 = r8;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082824d0:
    r6 = 0x142416FCu;
    r3 = 0x142418A8u;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + (r5 << 2)));
    r7 = 0x142416F8u;
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r1 = r1 + sh_lsl(r5, 2u);
    }
    if (fZ) {
        r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 40));
        r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r1 + 40)) + 4);
    }
    r4 = r8 - r4;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    }
    if (!fZ) {
        r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    }
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = *(volatile uint32_t *)((_frame + 964));
    r3 = (r0 & ~0xC0000000u);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = r1 + r11;
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r4 + r3;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r1;
    if (!fZ) goto L0828253c;
L08282510:
    r2 = 0x142416F4u;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r9 + 2));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r9;
    if (fZ) goto L08282568;
L0828251e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    *(volatile uint32_t *)((_frame + 948)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = r3;
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r3;
L0828252e:
    r1 = 0x060298E2u;
    r0 = 0x0830F7ACu;
    r3 = r8;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    goto L0828256e;
L0828253c:
    r1 = 0x142416F4u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = r9;
    r0 = ext_08283808(r0, r1, r2, r3);
    r10 = 0x00000000u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r3 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08282748;
L08282556:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    *(volatile uint32_t *)((_frame + 948)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 948)) + 4) = r3;
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 936)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 936)) + 4) = r3;
    goto L0828252e;
L08282568:
    r2 = sh_lsr(r0, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828251e;
L0828256e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r3 = sh_lsr(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08282588;
L08282578:
    r2 = 0x060DF01Cu;
    r3 = 0x0242u;
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08282588:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r2 = *(volatile uint32_t *)((_frame + 968));
    r3 = (r3 & ~0xC0000000u);
    r3 = r3 + r4;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082825a8;
L08282598:
    r2 = 0x060DF095u;
    r3 = 0x0243u;
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082825a8:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282752;
L082825b0:
    r3 = 0x142416F4u;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + 2));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082825cc;
L082825bc:
    r2 = 0x060DF11Bu;
    r3 = 0x0246u;
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082825cc:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082825e8;
L082825d8:
    r2 = 0x060DF19Du;
    r3 = 0x00000248u;
L082825de:
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082825e8:
    r0 = ext_0829688c(r0, r1, r2, r3);
    if (r5 != 0) goto L08282600;
L082825ee:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 52));
    r2 = (r2 & ~0xC0000000u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 + r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 52)) = (uint32_t)r3;
L08282600:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r9 = (r3 & ~0xC0000000u);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4)) = (uint32_t)r9;
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282732;
L08282614:
    r2 = *(volatile uint32_t *)((_frame + 968));
    r3 = r4 + r9;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r4 - 0x00000004u;
    if (fC) goto L08282690;
L08282622:
    if (!fC) goto L08282634;
L08282624:
    r2 = 0x060DF2A3u;
    r3 = 0x0259u;
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08282634:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r9));
    r0 = sh_lsr(r1, 0x0000001Eu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L08282690;
L0828263c:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r3 = (r2 & ~0xC0000000u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = (r1 & ~0xC0000000u);
    r3 = r3 + r1;
    r2 = *(volatile uint32_t *)((_frame + 964));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4)) = (uint32_t)r3;
    r3 = (r3 & ~0xC0000000u);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08282668;
L0828265a:
    r2 = 0x060DF313u;
    r3 = 0x025Eu;
    r1 = r2 + 0x00000045u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08282668:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = (r2 & ~0xC0000000u);
    { int64_t _d = (int64_t)(r3) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r1)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r4) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint16_t)r2;
    r3 = 0x142416F4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r3 + sh_lsl(r5, 2u);
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48)) = (uint32_t)r8;
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r8;
    }
L08282690:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = r8 - r11;
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08282732;
L0828269c:
    r3 = r8 - r3;
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r9 = 0xFF00FF00u - r9;
    r9 = r9 + 0x00FF0000u;
    r9 = r9 + 0x000000FCu;
    r10 = r8 + r9;
    { int64_t _d = (int64_t)(r11) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r10)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082826c8;
L082826b8:
    r2 = 0x060DF382u;
    r3 = 0x00000270u;
    r1 = r2 + 0x00000045u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082826c8:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + r9));
    r0 = sh_lsr(r2, 0x0000001Eu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L08282732;
L082826d0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + -4));
    r3 = (r3 & ~0xC0000000u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 + r2;
    r3 = (r3 & ~0xC0000000u);
    r2 = (r2 & 0xC0000000u);
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint32_t *)((_frame + 964));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + r9)) = (uint32_t)r3;
    r3 = (r3 & ~0xC0000000u);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fC) goto L08282702;
L082826f4:
    r2 = 0x060DF3EEu;
    r3 = 0x0275u;
    r1 = r2 + 0x00000045u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08282702:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + r9));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = (r2 & ~0xC0000000u);
    r3 = 0x00000004u - r3;
    r3 = r3 + r1;
    r1 = r10 + r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + r3)) = (uint16_t)r2;
    r3 = 0x142416F4u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r3 + sh_lsl(r5, 2u);
    }
    if (fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 48)) = (uint32_t)r10;
    }
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint32_t)r10;
    }
L08282732:
    r0 = ext_082968cc(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r5 = r0 + sh_lsl(r5, 2u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 64));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 64)) = (uint32_t)r3;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08282748:
    r1 = sh_lsr(r2, 0x0000001Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282556;
L08282750:
    goto L0828256e;
L08282752:
    r1 = 0x142416F4u;
    r0 = r9;
    r0 = ext_08283808(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082825e8;
L08282760:
    r2 = 0x060DF21Fu;
    r3 = 0x024Au;
    goto L082825de;
    return r0;
}
