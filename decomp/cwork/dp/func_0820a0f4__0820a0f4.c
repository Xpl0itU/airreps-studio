/*
 * func_0820a0f4 — S865 CM4 image, flash 0x0820A0F4, 586 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0820a0f4  push.w {r4, r5, r6, r7, r8, lr}
 *   0x0820a0f8  sub sp, #0x40
 *   0x0820a0fa  mov r3, r0
 *   0x0820a0fc  mov r4, r0
 *   0x0820a0fe  str r1, [sp]
 *   0x0820a100  ldr r0, [pc, #0x23c]
 *   0x0820a102  ldr r1, [pc, #0x240]
 *   0x0820a104  movs r2, #2
 *   0x0820a106  bl #0x8309260
 *   0x0820a10a  ldr r3, [pc, #0x23c]
 *   0x0820a10c  cmp r4, r3
 *   0x0820a10e  beq.w #0x820a2b2
 *   0x0820a112  adds r3, #1
 *   0x0820a114  cmp r4, r3
 *   0x0820a116  beq.w #0x820a332
 *   0x0820a11a  subs r3, #2
 *   0x0820a11c  cmp r4, r3
 *   0x0820a11e  bne.w #0x820a338
 *   0x0820a122  movs r3, #0
 *   0x0820a124  ldr r0, [pc, #0x224]
 *   0x0820a126  str r3, [sp, #0x24]
 *   0x0820a128  movs r2, #6
 *   0x0820a12a  add r1, sp, #0x24
 *   0x0820a12c  strh.w r3, [sp, #0x28]
 *   0x0820a130  bl #0x820c188
 *   0x0820a134  ldr r4, [pc, #0x214]
 *   0x0820a136  mov r6, r0
 *   0x0820a138  cmp r0, #0
 *   0x0820a13a  bne #0x820a23c
 *   0x0820a13c  movs r3, #0xc
 *   0x0820a13e  mov r1, r0
 *   0x0820a140  str r0, [sp, #0x2c]
 *   0x0820a142  movs r2, #0xe
 *   0x0820a144  add r0, sp, #0x30
 *   0x0820a146  str r3, [sp, #0x1c]
 *   0x0820a148  bl #0x82665c0
 *   0x0820a14c  ldr r3, [pc, #0x200]
 *   0x0820a14e  ldr r1, [pc, #0x204]
 *   0x0820a150  ldrh r3, [r3]
 *   0x0820a152  ldr r0, [pc, #0x1ec]
 *   0x0820a154  strh.w r3, [sp, #0x18]
 *   0x0820a158  mov r2, r6
 *   0x0820a15a  strb.w r6, [sp, #0x1a]
 *   0x0820a15e  bl #0x8309260
 *   0x0820a162  add r2, sp, #0x1c
 *   0x0820a164  add r1, sp, #0x2c
 *   0x0820a166  movw r0, #0x1854
 *   0x0820a16a  bl #0x81e63e0
 *   0x0820a16e  cbnz r0, #0x820a1c8
 *   0x0820a170  add r6, sp, #0x2c
 *   0x0820a172  mov r7, r4
 *   0x0820a174  mov r5, r0
 *   0x0820a176  cmp r5, #6
 *   0x0820a178  add.w r6, r6, #2
 *   0x0820a17c  bne #0x820a1a6
 *   0x0820a17e  ldrb r3, [r4, #5]
 *   0x0820a180  str r3, [sp, #0x10]
 *   0x0820a182  ldrb r3, [r4, #4]
 *   0x0820a184  str r3, [sp, #0xc]
 *   0x0820a186  ldrb r3, [r4, #3]
 *   0x0820a188  str r3, [sp, #8]
 *   0x0820a18a  ldrb r3, [r4, #2]
 *   0x0820a18c  str r3, [sp, #4]
 *   0x0820a18e  ldrb r3, [r4, #1]
 *   0x0820a190  str r3, [sp]
 *   0x0820a192  ldrb r3, [r4]
 *   0x0820a194  ldr r1, [pc, #0x1c0]
 *   0x0820a196  mov r2, r5
 *   0x0820a198  ldr r0, [pc, #0x1a4]
 *   0x0820a19a  bl #0x8309260
 *   0x0820a19e  movs r0, #0
 *   0x0820a1a0  add sp, #0x40
 *   0x0820a1a2  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0820a1a6  ldrb r3, [r6, #-0x2]
 *   0x0820a1aa  strb.w r3, [sp, #0x18]
 *   0x0820a1ae  movs r2, #0x10
 *   0x0820a1b0  ldrb r3, [r6, #-0x1]
 *   0x0820a1b4  strb.w r3, [sp, #0x19]
 *   0x0820a1b8  movs r1, #0
 *   0x0820a1ba  add r0, sp, #0x18
 *   0x0820a1bc  bl #0x8306788
 *   0x0820a1c0  adds r5, #1
 *   0x0820a1c2  strb r0, [r7], #1
 *   0x0820a1c6  b #0x820a176
 *   0x0820a1c8  bl #0x81d7148
 *   0x0820a1cc  cmp r0, #0
 *   0x0820a1ce  beq #0x820a27a
 *   0x0820a1d0  ldr r1, [pc, #0x188]
 *   0x0820a1d2  mov r2, r6
 *   0x0820a1d4  ldr r0, [pc, #0x168]
 *   0x0820a1d6  bl #0x8309260
 *   0x0820a1da  b #0x820a19e
 *   0x0820a1dc  bl #0x81d719c
 *   0x0820a1e0  cbz r0, #0x820a1ec
 *   0x0820a1e2  movs r2, #0
 *   0x0820a1e4  mov r1, r6
 *   0x0820a1e6  mov r0, r7
 *   0x0820a1e8  bl #0x8309260
 *   0x0820a1ec  subs r5, #1
 *   0x0820a1ee  ands r5, r5, #0xff
 *   0x0820a1f2  add r0, sp, #0x20
 *   0x0820a1f4  bne #0x820a1dc
 *   0x0820a1f6  bl #0x81d719c
 *   0x0820a1fa  cbz r0, #0x820a206
 *   0x0820a1fc  ldr r1, [pc, #0x160]
 *   0x0820a1fe  ldr r0, [pc, #0x140]
 *   0x0820a200  mov r2, r5
 *   0x0820a202  bl #0x8309260
 *   0x0820a206  ldr r3, [sp, #0x20]
 *   0x0820a208  strb r3, [r4]
 *   0x0820a20a  lsrs r2, r3, #8
 *   0x0820a20c  strb r2, [r4, #1]
 *   0x0820a20e  lsrs r2, r3, #0x10
 *   0x0820a210  lsrs r3, r3, #0x18
 *   0x0820a212  strb r2, [r4, #2]
 *   0x0820a214  strb r3, [r4, #3]
 *   0x0820a216  add r0, sp, #0x20
 *   0x0820a218  bl #0x81d719c
 *   0x0820a21c  cbz r0, #0x820a228
 *   0x0820a21e  ldr r1, [pc, #0x144]
 *   0x0820a220  ldr r0, [pc, #0x11c]
 *   0x0820a222  movs r2, #0
 *   0x0820a224  bl #0x8309260
 *   0x0820a228  ldr r3, [sp, #0x20]
 *   0x0820a22a  strb r3, [r4, #4]
 *   0x0820a22c  lsrs r3, r3, #8
 *   0x0820a22e  bic r3, r3, #0x30
 *   0x0820a232  orn r3, r3, #0x3f
 *   0x0820a236  strb r3, [r4, #5]
 *   0x0820a238  bl #0x81d717c
 *   0x0820a23c  ldr r1, [pc, #0x10c]
 *   0x0820a23e  ldr r7, [pc, #0x10c]
 *   0x0820a240  ldr.w r8, [pc, #0x16c]
 *   0x0820a244  movs r2, #6
 *   0x0820a246  mov r0, r1
 *   0x0820a248  movs r5, #0
 *   0x0820a24a  bl #0x8309de0
 *   0x0820a24e  movs r2, #0xe
 *   0x0820a250  mov r1, r5
 *   0x0820a252  add r0, sp, #0x30
 *   0x0820a254  str r5, [sp, #0x2c]
 *   0x0820a256  bl #0x82665c0
 *   0x0820a25a  add r6, sp, #0x2c
 *   0x0820a25c  cmp r5, #6
 *   0x0820a25e  bne #0x820a282
 *   0x0820a260  add r0, sp, #0x2c
 *   0x0820a262  bl #0x81cb184
 *   0x0820a266  add r1, sp, #0x2c
 *   0x0820a268  mov r2, r0
 *   0x0820a26a  movw r0, #0x1854
 *   0x0820a26e  bl #0x81e640c
 *   0x0820a272  cbz r0, #0x820a296
 *   0x0820a274  ldr r1, [pc, #0xf0]
 *   0x0820a276  movs r2, #0
 *   0x0820a278  b #0x820a1d4
 *   0x0820a27a  ldr r6, [pc, #0xf0]
 *   0x0820a27c  ldr r7, [pc, #0xc0]
 *   0x0820a27e  movs r5, #0x1f
 *   0x0820a280  b #0x820a1ec
 *   0x0820a282  mov r0, r6
 *   0x0820a284  ldrb r3, [r7], #1
 *   0x0820a288  mov r2, r8
 *   0x0820a28a  movs r1, #3
 *   0x0820a28c  bl #0x83062e0
 *   0x0820a290  adds r5, #1
 *   0x0820a292  adds r6, #2
 *   0x0820a294  b #0x820a25c
 *   0x0820a296  ldrb r3, [r4, #5]
 *   0x0820a298  str r3, [sp, #0x10]
 *   0x0820a29a  ldrb r3, [r4, #4]
 *   0x0820a29c  str r3, [sp, #0xc]
 *   0x0820a29e  ldrb r3, [r4, #3]
 *   0x0820a2a0  str r3, [sp, #8]
 *   0x0820a2a2  ldrb r3, [r4, #2]
 *   0x0820a2a4  str r3, [sp, #4]
 *   0x0820a2a6  ldrb r3, [r4, #1]
 *   0x0820a2a8  str r3, [sp]
 *   0x0820a2aa  ldr r1, [pc, #0xc4]
 *   0x0820a2ac  ldr r3, [pc, #0x9c]
 *   0x0820a2ae  mov r2, r5
 *   0x0820a2b0  b #0x820a198
 *   0x0820a2b2  ldr r3, [pc, #0xc0]
 *   0x0820a2b4  ldrb r3, [r3]
 *   0x0820a2b6  add.w r2, r3, r3, lsl #2
 *   0x0820a2ba  rsb r2, r3, r2, lsl #3
 *   0x0820a2be  ldr r3, [pc, #0xb8]
 *   0x0820a2c0  movs r1, #0
 *   0x0820a2c2  ldr r0, [r3]
 *   0x0820a2c4  bl #0x820c180
 *   0x0820a2c8  ldr r3, [pc, #0xb0]
 *   0x0820a2ca  ldrb r2, [r3]
 *   0x0820a2cc  movs r3, #0x34
 *   0x0820a2ce  muls r2, r3, r2
 *   0x0820a2d0  ldr r3, [pc, #0xac]
 *   0x0820a2d2  movs r1, #0
 *   0x0820a2d4  ldr r0, [r3]
 *   0x0820a2d6  bl #0x820c180
 *   0x0820a2da  movs r2, #8
 *   0x0820a2dc  movs r1, #0
 *   0x0820a2de  ldr r0, [pc, #0xa4]
 *   0x0820a2e0  bl #0x820c180
 *   0x0820a2e4  movs r2, #8
 *   0x0820a2e6  movs r1, #0
 *   0x0820a2e8  ldr r0, [pc, #0x9c]
 *   0x0820a2ea  bl #0x820c180
 *   0x0820a2ee  movs r2, #8
 *   0x0820a2f0  movs r1, #0
 *   0x0820a2f2  ldr r0, [pc, #0x98]
 *   0x0820a2f4  bl #0x820c180
 *   0x0820a2f8  movs r2, #0x1e
 *   0x0820a2fa  movs r1, #0
 *   0x0820a2fc  ldr r0, [pc, #0x90]
 *   0x0820a2fe  bl #0x820c180
 *   0x0820a302  movs r2, #0x28
 *   0x0820a304  movs r1, #0
 *   0x0820a306  ldr r0, [pc, #0x8c]
 *   0x0820a308  bl #0x820c180
 *   0x0820a30c  ldr r3, [pc, #0x88]
 *   0x0820a30e  ldr r0, [pc, #0x8c]
 *   0x0820a310  movs r1, #0
 *   0x0820a312  strb r1, [r3]
 *   0x0820a314  ldr r3, [pc, #0x88]
 *   0x0820a316  movs r2, #2
 *   0x0820a318  strb r1, [r3]
 *   0x0820a31a  bl #0x820c180
 *   0x0820a31e  ldr r3, [pc, #0x84]
 *   0x0820a320  ldr r0, [r3]
 *   0x0820a322  cmp r0, #0
 *   0x0820a324  beq.w #0x820a19e
 *   0x0820a328  ldr r4, [r0]
 *   0x0820a32a  bl #0x8209d0c
 *   0x0820a32e  mov r0, r4
 *   0x0820a330  b #0x820a322
 *   0x0820a332  ldr r1, [pc, #0x74]
 *   0x0820a334  movs r2, #0
 *   0x0820a336  b #0x820a1d4
 *   0x0820a338  ldr r1, [pc, #0x70]
 *   0x0820a33a  movs r2, #0
 *   0x0820a33c  b #0x820a1d4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d7148(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d717c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d719c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e63e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e640c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08209d0c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c180(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c188(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083062e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08306788(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0820a0f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0820a0f4;
L0820a0f4:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    r4 = r0;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r1;
    r0 = 0x08338CA4u;
    r1 = 0x0606CB7Cu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x24000002u;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820a2b2;
L0820a112:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820a332;
L0820a11a:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820a338;
L0820a122:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14232990u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r3;
    r0 = ext_0820c188(r0, r1, r2, r3);
    r4 = 0x14232990u;
    r6 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820a23c;
L0820a13c:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000030u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x0830A61Fu;
    r1 = 0x0606CBD1u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08338CA4u;
    *(volatile uint16_t *)((_frame + 960)) = (uint16_t)r3;
    r2 = r6;
    *(volatile uint8_t *)((_frame + 962)) = (uint8_t)r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000002Cu;
    r0 = 0x1854u;
    r0 = ext_081e63e0(r0, r1, r2, r3);
    if (r0 != 0) goto L0820a1c8;
L0820a170:
    r6 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000002Cu;
    r7 = r4;
    r5 = r0;
L0820a176:
    { int64_t _d = (int64_t)(r5) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000006u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 + 0x00000002u;
    if (!fZ) goto L0820a1a6;
L0820a17e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x0606CC25u;
    r2 = r5;
L0820a198:
    r0 = 0x08338CA4u;
    r0 = ext_08309260(r0, r1, r2, r3);
L0820a19e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0820a1a6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -2));
    *(volatile uint8_t *)((_frame + 960)) = (uint8_t)r3;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -1));
    *(volatile uint8_t *)((_frame + 961)) = (uint8_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000018u;
    r0 = ext_08306788(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7)) = (uint8_t)r0;
    r7 += 1;
    goto L0820a176;
L0820a1c8:
    r0 = ext_081d7148(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820a27a;
L0820a1d0:
    r1 = 0x0606CC8Eu;
    r2 = r6;
L0820a1d4:
    r0 = 0x08338CA4u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0820a19e;
L0820a1dc:
    r0 = ext_081d719c(r0, r1, r2, r3);
    if (r0 == 0) goto L0820a1ec;
L0820a1e2:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
L0820a1ec:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = (r5 & 0x000000FFu);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000020u;
    if (!fZ) goto L0820a1dc;
L0820a1f6:
    r0 = ext_081d719c(r0, r1, r2, r3);
    if (r0 == 0) goto L0820a206;
L0820a1fc:
    r1 = 0x0606CD1Fu;
    r0 = 0x08338CA4u;
    r2 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
L0820a206:
    r3 = *(volatile uint32_t *)((_frame + 968));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    r2 = sh_lsr(r3, 0x00000008u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r2;
    r2 = sh_lsr(r3, 0x00000010u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = sh_lsr(r3, 0x00000018u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000020u;
    r0 = ext_081d719c(r0, r1, r2, r3);
    if (r0 == 0) goto L0820a228;
L0820a21e:
    r1 = 0x0606CD6Bu;
    r0 = 0x08338CA4u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L0820a228:
    r3 = *(volatile uint32_t *)((_frame + 968));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
    r3 = sh_lsr(r3, 0x00000008u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 & ~0x00000030u);
    r3 = (r3 | ~0x0000003Fu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r3;
    r0 = ext_081d717c(r0, r1, r2, r3);
L0820a23c:
    r1 = 0x14232990u;
    r7 = 0x14232990u;
    r8 = 0x083101B4u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r1;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000030u;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r5;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r6 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000002Cu;
L0820a25c:
    { int64_t _d = (int64_t)(r5) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000006u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0820a282;
L0820a260:
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000002Cu;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000002Cu;
    r2 = r0;
    r0 = 0x1854u;
    r0 = ext_081e640c(r0, r1, r2, r3);
    if (r0 == 0) goto L0820a296;
L0820a274:
    r1 = 0x0606CDB7u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820a1d4;
L0820a27a:
    r6 = 0x0606CCD3u;
    r7 = 0x08338CA4u;
    r5 = 0x0000001Fu;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820a1ec;
L0820a282:
    r0 = r6;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r7 += 1;
    r2 = r8;
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_083062e0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L0820a25c;
L0820a296:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r1 = 0x0606CE08u;
    r3 = 0x14232990u;
    r2 = r5;
    goto L0820a198;
L0820a2b2:
    r3 = 0x142329E0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = r3 + sh_lsl(r3, 2u);
    r2 = sh_lsl(r2, 3u) - r3;
    r3 = 0x142329DCu;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_0820c180(r0, r1, r2, r3);
    r3 = 0x142329D0u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = 0x00000034u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x142329CCu;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_0820c180(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x142329B8u;
    r0 = ext_0820c180(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x142329C4u;
    r0 = ext_0820c180(r0, r1, r2, r3);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x142329D4u;
    r0 = ext_0820c180(r0, r1, r2, r3);
    r2 = 0x0000001Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14232998u;
    r0 = ext_0820c180(r0, r1, r2, r3);
    r2 = 0x00000028u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x14232A18u;
    r0 = ext_0820c180(r0, r1, r2, r3);
    r3 = 0x142329E2u;
    r0 = 0x14232996u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r1;
    r3 = 0x142329E1u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r1;
    r0 = ext_0820c180(r0, r1, r2, r3);
    r3 = 0x1423298Cu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
L0820a322:
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0820a19e;
L0820a328:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = ext_08209d0c(r0, r1, r2, r3);
    r0 = r4;
    goto L0820a322;
L0820a332:
    r1 = 0x0606CE72u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820a1d4;
L0820a338:
    r1 = 0x0606CEB9u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0820a1d4;
    return r0;
}
