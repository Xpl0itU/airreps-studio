/*
 * func_0824e3c8 — S865 CM4 image, flash 0x0824E3C8, 692 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0824e3c8  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x0824e3cc  sub sp, #0x54
 *   0x0824e3ce  bl #0x81fdb00
 *   0x0824e3d2  mov r6, r0
 *   0x0824e3d4  bl #0x824daec
 *   0x0824e3d8  movs r7, #0x1a
 *   0x0824e3da  mov r2, r7
 *   0x0824e3dc  movs r1, #0
 *   0x0824e3de  mov r5, r0
 *   0x0824e3e0  add r0, sp, #0x34
 *   0x0824e3e2  bl #0x82665c0
 *   0x0824e3e6  mov r2, r7
 *   0x0824e3e8  movs r1, #0
 *   0x0824e3ea  add r0, sp, #0x34
 *   0x0824e3ec  str r7, [sp, #0x24]
 *   0x0824e3ee  bl #0x82665c0
 *   0x0824e3f2  add r2, sp, #0x24
 *   0x0824e3f4  add r1, sp, #0x34
 *   0x0824e3f6  movw r0, #0xf304
 *   0x0824e3fa  bl #0x81e63e0
 *   0x0824e3fe  ldr r3, [sp, #0x24]
 *   0x0824e400  ldr r1, [pc, #0x278]
 *   0x0824e402  strd r7, r3, [sp]
 *   0x0824e406  mov r4, r0
 *   0x0824e408  mov r3, r0
 *   0x0824e40a  movs r2, #3
 *   0x0824e40c  ldr r0, [pc, #0x270]
 *   0x0824e40e  bl #0x8309260
 *   0x0824e412  adds r3, r4, #4
 *   0x0824e414  bne.w #0x824e534
 *   0x0824e418  mov r2, r7
 *   0x0824e41a  add r1, sp, #0x34
 *   0x0824e41c  movw r0, #0xf304
 *   0x0824e420  str r7, [sp, #0x24]
 *   0x0824e422  bl #0x81e640c
 *   0x0824e426  ldr r1, [pc, #0x25c]
 *   0x0824e428  mov r3, r0
 *   0x0824e42a  movs r2, #1
 *   0x0824e42c  ldr r0, [pc, #0x250]
 *   0x0824e42e  bl #0x8309260
 *   0x0824e432  ldr r1, [pc, #0x254]
 *   0x0824e434  add r2, sp, #0x24
 *   0x0824e436  movw r0, #0xf304
 *   0x0824e43a  bl #0x81e63e0
 *   0x0824e43e  bl #0x824dc94
 *   0x0824e442  bl #0x8221790
 *   0x0824e446  ldrb.w r3, [sp, #0x34]
 *   0x0824e44a  cmp r3, #1
 *   0x0824e44c  beq #0x824e54c
 *   0x0824e44e  movs r4, #1
 *   0x0824e450  movs r3, #0
 *   0x0824e452  cbz r5, #0x824e456
 *   0x0824e454  cbz r3, #0x824e482
 *   0x0824e456  cbz r4, #0x824e482
 *   0x0824e458  ldrb.w r3, [sp, #0x34]
 *   0x0824e45c  ldrb.w r2, [sp, #0x35]
 *   0x0824e460  add r3, r2
 *   0x0824e462  cmp r3, #2
 *   0x0824e464  bne #0x824e482
 *   0x0824e466  movs r2, #0xc
 *   0x0824e468  movs r1, #0
 *   0x0824e46a  add.w r0, sp, #0x42
 *   0x0824e46e  bl #0x82665c0
 *   0x0824e472  ldrb.w r3, [sp, #0x36]
 *   0x0824e476  cmp r3, #1
 *   0x0824e478  it ne
 *   0x0824e47a  mov.w r3, #0x100
 *   0x0824e47e  strh.w r3, [sp, #0x34]
 *   0x0824e482  ldrb.w sb, [sp, #0x35]
 *   0x0824e486  ldrb.w r8, [sp, #0x34]
 *   0x0824e48a  ldr r1, [pc, #0x200]
 *   0x0824e48c  ldr r0, [pc, #0x1f0]
 *   0x0824e48e  str.w r8, [sp]
 *   0x0824e492  mov r3, r6
 *   0x0824e494  movs r2, #4
 *   0x0824e496  strd sb, r5, [sp, #4]
 *   0x0824e49a  bl #0x8309260
 *   0x0824e49e  ldrb.w r3, [sp, #0x38]
 *   0x0824e4a2  str r3, [sp, #0x18]
 *   0x0824e4a4  ldrb.w r3, [sp, #0x39]
 *   0x0824e4a8  str r3, [sp, #0x14]
 *   0x0824e4aa  ldrb.w r3, [sp, #0x3a]
 *   0x0824e4ae  str r3, [sp, #0x10]
 *   0x0824e4b0  ldrb.w r3, [sp, #0x3b]
 *   0x0824e4b4  str r3, [sp, #0xc]
 *   0x0824e4b6  ldrb.w r3, [sp, #0x3c]
 *   0x0824e4ba  str r3, [sp, #8]
 *   0x0824e4bc  ldrb.w r3, [sp, #0x3d]
 *   0x0824e4c0  str r3, [sp, #4]
 *   0x0824e4c2  ldrb.w r3, [sp, #0x37]
 *   0x0824e4c6  ldr r1, [pc, #0x1c8]
 *   0x0824e4c8  ldr r0, [pc, #0x1b4]
 *   0x0824e4ca  str r3, [sp]
 *   0x0824e4cc  movs r2, #8
 *   0x0824e4ce  ldrb.w r3, [sp, #0x36]
 *   0x0824e4d2  bl #0x8309260
 *   0x0824e4d6  ldrb.w r3, [sp, #0x44]
 *   0x0824e4da  str r3, [sp, #0x18]
 *   0x0824e4dc  ldrb.w r3, [sp, #0x45]
 *   0x0824e4e0  str r3, [sp, #0x14]
 *   0x0824e4e2  ldrb.w r3, [sp, #0x46]
 *   0x0824e4e6  str r3, [sp, #0x10]
 *   0x0824e4e8  ldrb.w r3, [sp, #0x47]
 *   0x0824e4ec  str r3, [sp, #0xc]
 *   0x0824e4ee  ldrb.w r3, [sp, #0x48]
 *   0x0824e4f2  str r3, [sp, #8]
 *   0x0824e4f4  ldrb.w r3, [sp, #0x49]
 *   0x0824e4f8  str r3, [sp, #4]
 *   0x0824e4fa  ldrb.w r3, [sp, #0x43]
 *   0x0824e4fe  str r3, [sp]
 *   0x0824e500  ldr r1, [pc, #0x190]
 *   0x0824e502  ldrb.w r3, [sp, #0x42]
 *   0x0824e506  ldr r0, [pc, #0x178]
 *   0x0824e508  movs r2, #8
 *   0x0824e50a  bl #0x8309260
 *   0x0824e50e  cmp r5, #0
 *   0x0824e510  ite ne
 *   0x0824e512  movs r7, #2
 *   0x0824e514  movs r7, #1
 *   0x0824e516  bl #0x82652f0
 *   0x0824e51a  cmp r7, #0
 *   0x0824e51c  beq #0x824e5f6
 *   0x0824e51e  ldrb r3, [r0, #1]
 *   0x0824e520  cmp r3, #0
 *   0x0824e522  ite eq
 *   0x0824e524  movs r4, #1
 *   0x0824e526  movs r4, #2
 *   0x0824e528  cmp r7, #2
 *   0x0824e52a  add r4, r7
 *   0x0824e52c  bne #0x824e5f8
 *   0x0824e52e  adds r4, #1
 *   0x0824e530  uxtb r4, r4
 *   0x0824e532  b #0x824e5f8
 *   0x0824e534  cmp r4, #0
 *   0x0824e536  beq.w #0x824e432
 *   0x0824e53a  ldr r1, [pc, #0x15c]
 *   0x0824e53c  ldr r0, [pc, #0x140]
 *   0x0824e53e  mov r3, r4
 *   0x0824e540  movs r2, #1
 *   0x0824e542  bl #0x8309e10
 *   0x0824e546  add sp, #0x54
 *   0x0824e548  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x0824e54c  ldrb.w r3, [sp, #0x35]
 *   0x0824e550  cmp r3, #1
 *   0x0824e552  bne.w #0x824e44e
 *   0x0824e556  movs r2, #6
 *   0x0824e558  add r1, sp, #0x44
 *   0x0824e55a  add r0, sp, #0x38
 *   0x0824e55c  bl #0x83056a8
 *   0x0824e560  cmp r0, #0
 *   0x0824e562  bne.w #0x824e44e
 *   0x0824e566  ldrb.w r7, [sp, #0x3f]
 *   0x0824e56a  cmp r7, #1
 *   0x0824e56c  bne #0x824e582
 *   0x0824e56e  ldrb.w r2, [sp, #0x4b]
 *   0x0824e572  cbnz r2, #0x824e5c8
 *   0x0824e574  ldr r1, [pc, #0x124]
 *   0x0824e576  ldr r0, [pc, #0x108]
 *   0x0824e578  bl #0x830a300
 *   0x0824e57c  mov r4, r7
 *   0x0824e57e  mov r3, r4
 *   0x0824e580  b #0x824e452
 *   0x0824e582  cbnz r7, #0x824e5c4
 *   0x0824e584  ldrb.w r4, [sp, #0x4b]
 *   0x0824e588  cmp r4, #1
 *   0x0824e58a  bne #0x824e5de
 *   0x0824e58c  mov r2, r7
 *   0x0824e58e  ldr r1, [pc, #0x110]
 *   0x0824e590  ldr r0, [pc, #0xec]
 *   0x0824e592  bl #0x830a300
 *   0x0824e596  add.w r1, sp, #0x36
 *   0x0824e59a  movs r2, #0xc
 *   0x0824e59c  add r0, sp, #0x28
 *   0x0824e59e  strd r7, r7, [sp, #0x28]
 *   0x0824e5a2  str r7, [sp, #0x30]
 *   0x0824e5a4  bl #0x8309de0
 *   0x0824e5a8  add.w r1, sp, #0x42
 *   0x0824e5ac  movs r2, #0xc
 *   0x0824e5ae  add.w r0, sp, #0x36
 *   0x0824e5b2  bl #0x8309de0
 *   0x0824e5b6  movs r2, #0xc
 *   0x0824e5b8  add r1, sp, #0x28
 *   0x0824e5ba  add.w r0, sp, #0x42
 *   0x0824e5be  bl #0x8309de0
 *   0x0824e5c2  b #0x824e57e
 *   0x0824e5c4  cmp r7, #1
 *   0x0824e5c6  bne #0x824e5de
 *   0x0824e5c8  ldrb.w r2, [sp, #0x4b]
 *   0x0824e5cc  cmp r2, #1
 *   0x0824e5ce  bne #0x824e5de
 *   0x0824e5d0  ldr r1, [pc, #0xd0]
 *   0x0824e5d2  ldr r0, [pc, #0xac]
 *   0x0824e5d4  mov r3, r5
 *   0x0824e5d6  bl #0x830a300
 *   0x0824e5da  movs r4, #0
 *   0x0824e5dc  b #0x824e57e
 *   0x0824e5de  ldr r1, [pc, #0xc8]
 *   0x0824e5e0  ldr r0, [pc, #0x9c]
 *   0x0824e5e2  movs r2, #0
 *   0x0824e5e4  bl #0x830a300
 *   0x0824e5e8  ldrb.w r3, [sp, #0x36]
 *   0x0824e5ec  clz r3, r3
 *   0x0824e5f0  lsrs r3, r3, #5
 *   0x0824e5f2  movs r4, #1
 *   0x0824e5f4  b #0x824e452
 *   0x0824e5f6  movs r4, #1
 *   0x0824e5f8  ldr r1, [pc, #0xb0]
 *   0x0824e5fa  ldr r0, [pc, #0x84]
 *   0x0824e5fc  str r4, [sp]
 *   0x0824e5fe  mov r3, r7
 *   0x0824e600  movs r2, #2
 *   0x0824e602  bl #0x8309260
 *   0x0824e606  ldr r3, [pc, #0xa8]
 *   0x0824e608  ldr r0, [r3]
 *   0x0824e60a  ldrh r3, [r3, #4]
 *   0x0824e60c  strh.w r3, [sp, #0x2c]
 *   0x0824e610  movs r3, #0
 *   0x0824e612  str r0, [sp, #0x28]
 *   0x0824e614  mov r2, r3
 *   0x0824e616  add r1, sp, #0x28
 *   0x0824e618  mov r0, r4
 *   0x0824e61a  bl #0x8200e04
 *   0x0824e61e  cbz r5, #0x824e63c
 *   0x0824e620  cmp.w r8, #2
 *   0x0824e624  bls #0x824e63c
 *   0x0824e626  ldr r1, [pc, #0x8c]
 *   0x0824e628  ldr r0, [pc, #0x54]
 *   0x0824e62a  str r5, [sp]
 *   0x0824e62c  mov r3, r6
 *   0x0824e62e  movs r2, #2
 *   0x0824e630  bl #0x830a300
 *   0x0824e634  movs r0, #3
 *   0x0824e636  bl #0x8201074
 *   0x0824e63a  b #0x824e546
 *   0x0824e63c  orrs.w r3, r8, sb
 *   0x0824e640  bne #0x824e648
 *   0x0824e642  bl #0x824e398
 *   0x0824e646  b #0x824e546
 *   0x0824e648  mov r3, r6
 *   0x0824e64a  ldr r1, [pc, #0x6c]
 *   0x0824e64c  ldr r0, [pc, #0x30]
 *   0x0824e64e  movs r2, #1
 *   0x0824e650  bl #0x830a300
 *   0x0824e654  ldrb.w r3, [sp, #0x36]
 *   0x0824e658  cmp r3, #1
 *   0x0824e65a  bne #0x824e666
 *   0x0824e65c  ldrb.w r1, [sp, #0x3e]
 *   0x0824e660  add r0, sp, #0x38
 *   0x0824e662  bl #0x824de10
 *   0x0824e666  ldrb.w r3, [sp, #0x42]
 *   0x0824e66a  cmp r3, #1
 *   0x0824e66c  bne.w #0x824e546
 *   0x0824e670  ldrb.w r1, [sp, #0x4a]
 *   0x0824e674  add r0, sp, #0x44
 *   0x0824e676  bl #0x824de10
 *   0x0824e67a  b #0x824e546
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08200e04(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08201074(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221790(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824daec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824dc94(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824de10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0824e398(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082652f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083056a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0824e3c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0824e3c8;
L0824e3c8:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r6 = r0;
    r0 = ext_0824daec(r0, r1, r2, r3);
    r7 = 0x0000001Au;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r7;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000034u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = r7;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000034u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r7;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000024u;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000034u;
    r0 = 0xF304u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 948));
    r1 = 0x060A920Eu;
    *(volatile uint32_t *)((_frame + 912)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 912)) + 4) = r3;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    if (!fZ) goto L0824e534;
L0824e418:
    r2 = r7;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000034u;
    r0 = 0xF304u;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r7;
    r0 = ext_081e640c(r0, r1, r2, r3);
    r1 = 0x060A925Fu;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
L0824e432:
    r1 = 0x1423AF82u;
    r2 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000024u;
    r0 = 0xF304u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    r0 = ext_0824dc94(r0, r1, r2, r3);
    r0 = ext_08221790(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 964));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e54c;
L0824e44e:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824e452:
    if (r5 == 0) goto L0824e456;
L0824e454:
    if (r3 == 0) goto L0824e482;
L0824e456:
    if (r4 == 0) goto L0824e482;
L0824e458:
    r3 = *(volatile uint8_t *)((_frame + 964));
    r2 = *(volatile uint8_t *)((_frame + 965));
    r3 = r3 + r2;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e482;
L0824e466:
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000042u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 966));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000100u;
    }
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r3;
L0824e482:
    r9 = *(volatile uint8_t *)((_frame + 965));
    r8 = *(volatile uint8_t *)((_frame + 964));
    r1 = 0x060A945Du;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r8;
    r3 = r6;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 916)) = r9;
    *(volatile uint32_t *)((uint8_t *)((_frame + 916)) + 4) = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 968));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 969));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 970));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 971));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 972));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 973));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 967));
    r1 = 0x060A94BFu;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)((_frame + 966));
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 980));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 981));
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 982));
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 983));
    *(volatile uint32_t *)((_frame + 924)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 984));
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 985));
    *(volatile uint32_t *)((_frame + 916)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 979));
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r3;
    r1 = 0x060A9520u;
    r3 = *(volatile uint8_t *)((_frame + 978));
    r0 = 0x08339008u;
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r7 = 0x00000002u;
    }
    if (fZ) {
        r7 = 0x00000001u;
    }
    r0 = ext_082652f0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e5f6;
L0824e51e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r4 = 0x00000001u;
    }
    if (!fZ) {
        r4 = 0x00000002u;
    }
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + r7;
    if (!fZ) goto L0824e5f8;
L0824e52e:
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r4 & 0xFFu;
    goto L0824e5f8;
L0824e534:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0824e432;
L0824e53a:
    r1 = 0x060A92A6u;
    r0 = 0x08339008u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309e10(r0, r1, r2, r3);
L0824e546:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0824e54c:
    r3 = *(volatile uint8_t *)((_frame + 965));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e44e;
L0824e556:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000044u;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    r0 = ext_083056a8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e44e;
L0824e566:
    r7 = *(volatile uint8_t *)((_frame + 975));
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e582;
L0824e56e:
    r2 = *(volatile uint8_t *)((_frame + 987));
    if (r2 != 0) goto L0824e5c8;
L0824e574:
    r1 = 0x060A92EEu;
    r0 = 0x08339008u;
    r0 = ext_0830a300(r0, r1, r2, r3);
    r4 = r7;
L0824e57e:
    r3 = r4;
    goto L0824e452;
L0824e582:
    if (r7 != 0) goto L0824e5c4;
L0824e584:
    r4 = *(volatile uint8_t *)((_frame + 987));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e5de;
L0824e58c:
    r2 = r7;
    r1 = 0x060A934Cu;
    r0 = 0x08339008u;
    r0 = ext_0830a300(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000036u;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    *(volatile uint32_t *)((_frame + 952)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r7;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r7;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000042u;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000036u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000042u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    goto L0824e57e;
L0824e5c4:
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e5de;
L0824e5c8:
    r2 = *(volatile uint8_t *)((_frame + 987));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e5de;
L0824e5d0:
    r1 = 0x060A939Fu;
    r0 = 0x08339008u;
    r3 = r5;
    r0 = ext_0830a300(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824e57e;
L0824e5de:
    r1 = 0x060A9401u;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 966));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0824e452;
L0824e5f6:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0824e5f8:
    r1 = 0x060A9581u;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r4;
    r3 = r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x0830AC58u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint16_t *)((_frame + 956)) = (uint16_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r2 = r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    r0 = r4;
    r0 = ext_08200e04(r0, r1, r2, r3);
    if (r5 == 0) goto L0824e63c;
L0824e620:
    { int64_t _d = (int64_t)(r8) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000002u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0824e63c;
L0824e626:
    r1 = 0x060A95CEu;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r5;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08201074(r0, r1, r2, r3);
    goto L0824e546;
L0824e63c:
    r3 = (r8 | r9);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e648;
L0824e642:
    r0 = ext_0824e398(r0, r1, r2, r3);
    goto L0824e546;
L0824e648:
    r3 = r6;
    r1 = 0x060A9621u;
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 966));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e666;
L0824e65c:
    r1 = *(volatile uint8_t *)((_frame + 974));
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000038u;
    r0 = ext_0824de10(r0, r1, r2, r3);
L0824e666:
    r3 = *(volatile uint8_t *)((_frame + 978));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0824e546;
L0824e670:
    r1 = *(volatile uint8_t *)((_frame + 986));
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000044u;
    r0 = ext_0824de10(r0, r1, r2, r3);
    goto L0824e546;
    return r0;
}
