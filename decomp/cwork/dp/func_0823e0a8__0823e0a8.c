/*
 * func_0823e0a8 — S865 CM4 image, flash 0x0823E0A8, 680 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0823e0a8  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x0823e0ac  ldr r0, [pc, #0x2a0]
 *   0x0823e0ae  mov r4, r1
 *   0x0823e0b0  sub sp, #0x3c
 *   0x0823e0b2  mov r7, r2
 *   0x0823e0b4  mov r6, r3
 *   0x0823e0b6  movs r2, #1
 *   0x0823e0b8  mov r3, r1
 *   0x0823e0ba  ldr r1, [pc, #0x298]
 *   0x0823e0bc  bl #0x8309260
 *   0x0823e0c0  cmp r4, #1
 *   0x0823e0c2  bne #0x823e174
 *   0x0823e0c4  ldr r3, [pc, #0x290]
 *   0x0823e0c6  ldr r5, [pc, #0x294]
 *   0x0823e0c8  movs r4, #0
 *   0x0823e0ca  add r0, sp, #0x10
 *   0x0823e0cc  str r4, [r3]
 *   0x0823e0ce  str r4, [sp, #0xc]
 *   0x0823e0d0  bl #0x8309fb0
 *   0x0823e0d4  ldr r1, [pc, #0x288]
 *   0x0823e0d6  ldr r0, [r1]
 *   0x0823e0d8  str.w r7, [r5, r0, lsl #3]
 *   0x0823e0dc  add.w r5, r5, r0, lsl #3
 *   0x0823e0e0  cmp r0, #4
 *   0x0823e0e2  it ne
 *   0x0823e0e4  adds r4, r0, #1
 *   0x0823e0e6  str r6, [r5, #4]
 *   0x0823e0e8  ldr r0, [sp, #0x10]
 *   0x0823e0ea  str r4, [r1]
 *   0x0823e0ec  bl #0x830a390
 *   0x0823e0f0  add r0, sp, #0x24
 *   0x0823e0f2  bl #0x8309fb0
 *   0x0823e0f6  ldr r3, [pc, #0x26c]
 *   0x0823e0f8  ldr r4, [r3]
 *   0x0823e0fa  cbz r4, #0x823e11c
 *   0x0823e0fc  ldr r0, [sp, #0x24]
 *   0x0823e0fe  bl #0x830a390
 *   0x0823e102  ldr r0, [pc, #0x264]
 *   0x0823e104  bl #0x81e479c
 *   0x0823e108  mvn r3, #3
 *   0x0823e10c  ldr r1, [pc, #0x25c]
 *   0x0823e10e  ldr r0, [pc, #0x240]
 *   0x0823e110  movs r2, #1
 *   0x0823e112  bl #0x8309260
 *   0x0823e116  add sp, #0x3c
 *   0x0823e118  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x0823e11c  movs r2, #1
 *   0x0823e11e  ldr r0, [sp, #0x24]
 *   0x0823e120  str r2, [r3]
 *   0x0823e122  bl #0x830a390
 *   0x0823e126  ldr r3, [pc, #0x248]
 *   0x0823e128  ldr r5, [r3]
 *   0x0823e12a  bl #0x8309ec0
 *   0x0823e12e  str r4, [sp]
 *   0x0823e130  mov r2, r0
 *   0x0823e132  add r3, sp, #0xc
 *   0x0823e134  movs r1, #6
 *   0x0823e136  mov r0, r5
 *   0x0823e138  bl #0x8309850
 *   0x0823e13c  cmp r0, #1
 *   0x0823e13e  beq #0x823e15a
 *   0x0823e140  ldr r0, [pc, #0x230]
 *   0x0823e142  bl #0x81e479c
 *   0x0823e146  ldr r1, [pc, #0x230]
 *   0x0823e148  movw r2, #0x4c9
 *   0x0823e14c  add.w r0, r1, #0x41
 *   0x0823e150  bl #0x8267e20
 *   0x0823e154  mvn r3, #2
 *   0x0823e158  b #0x823e10c
 *   0x0823e15a  ldr r3, [sp, #0xc]
 *   0x0823e15c  cmp r3, #0
 *   0x0823e15e  beq #0x823e10c
 *   0x0823e160  ldr r3, [pc, #0x218]
 *   0x0823e162  mov.w r2, #0x10000000
 *   0x0823e166  str r2, [r3]
 *   0x0823e168  dsb sy
 *   0x0823e16c  isb sy
 *   0x0823e170  mov r3, r4
 *   0x0823e172  b #0x823e10c
 *   0x0823e174  cmp r4, #6
 *   0x0823e176  bne.w #0x823e29a
 *   0x0823e17a  ldr r5, [pc, #0x1dc]
 *   0x0823e17c  ldr r6, [pc, #0x200]
 *   0x0823e17e  movs r4, #0
 *   0x0823e180  movs r2, #0x14
 *   0x0823e182  mov r1, r4
 *   0x0823e184  add r0, sp, #0x10
 *   0x0823e186  str r4, [r5]
 *   0x0823e188  bl #0x82665c0
 *   0x0823e18c  ldrb r3, [r6]
 *   0x0823e18e  cmp r3, #2
 *   0x0823e190  mov r8, r5
 *   0x0823e192  bne #0x823e230
 *   0x0823e194  ldrh r3, [r6, #8]
 *   0x0823e196  ldr r1, [pc, #0x1ec]
 *   0x0823e198  ldr r0, [pc, #0x1b4]
 *   0x0823e19a  movs r2, #1
 *   0x0823e19c  bl #0x8309260
 *   0x0823e1a0  ldrh r3, [r6, #8]
 *   0x0823e1a2  cmp r3, #4
 *   0x0823e1a4  beq #0x823e1c2
 *   0x0823e1a6  movs r3, #8
 *   0x0823e1a8  add r0, sp, #0x10
 *   0x0823e1aa  strb.w r3, [sp, #0x11]
 *   0x0823e1ae  bl #0x823dff0
 *   0x0823e1b2  mov r4, r0
 *   0x0823e1b4  cbz r0, #0x823e1c2
 *   0x0823e1b6  mov r3, r0
 *   0x0823e1b8  ldr r1, [pc, #0x1cc]
 *   0x0823e1ba  ldr r0, [pc, #0x194]
 *   0x0823e1bc  movs r2, #1
 *   0x0823e1be  bl #0x830a300
 *   0x0823e1c2  ldrh r3, [r6, #8]
 *   0x0823e1c4  cmp r3, #0xf
 *   0x0823e1c6  bne #0x823e226
 *   0x0823e1c8  ldr r3, [r6, #0xc]
 *   0x0823e1ca  cmp r3, #0
 *   0x0823e1cc  beq #0x823e28e
 *   0x0823e1ce  ldrb r7, [r3]
 *   0x0823e1d0  subs r3, r7, #5
 *   0x0823e1d2  cmp r3, #9
 *   0x0823e1d4  bhi #0x823e294
 *   0x0823e1d6  mov r0, r7
 *   0x0823e1d8  bl #0x823fac8
 *   0x0823e1dc  mov r1, r0
 *   0x0823e1de  ldr r0, [pc, #0x1ac]
 *   0x0823e1e0  bl #0x81e479c
 *   0x0823e1e4  ldr r2, [pc, #0x1a8]
 *   0x0823e1e6  ldrb r3, [r2, #0x10]
 *   0x0823e1e8  cbnz r3, #0x823e246
 *   0x0823e1ea  ldr r1, [pc, #0x1a8]
 *   0x0823e1ec  ldr r0, [r1]
 *   0x0823e1ee  cbz r0, #0x823e246
 *   0x0823e1f0  ldrh.w r2, [r2, #9]
 *   0x0823e1f4  str r3, [sp]
 *   0x0823e1f6  mov.w r1, #0x3e8
 *   0x0823e1fa  muls r2, r1, r2
 *   0x0823e1fc  udiv r2, r2, r1
 *   0x0823e200  movs r1, #9
 *   0x0823e202  bl #0x8309850
 *   0x0823e206  cbnz r0, #0x823e246
 *   0x0823e208  ldr r0, [pc, #0x18c]
 *   0x0823e20a  bl #0x81e479c
 *   0x0823e20e  mvn r5, #2
 *   0x0823e212  mov r3, r7
 *   0x0823e214  movs r2, #2
 *   0x0823e216  ldr r1, [pc, #0x184]
 *   0x0823e218  ldr r0, [pc, #0x134]
 *   0x0823e21a  str r5, [sp]
 *   0x0823e21c  bl #0x8309260
 *   0x0823e220  ldr r3, [pc, #0x17c]
 *   0x0823e222  movs r2, #1
 *   0x0823e224  strb r2, [r3]
 *   0x0823e226  movs r3, #1
 *   0x0823e228  strb r3, [r6]
 *   0x0823e22a  movs r3, #0
 *   0x0823e22c  strh r3, [r6, #8]
 *   0x0823e22e  str r3, [r6, #0xc]
 *   0x0823e230  ldrh r3, [r6, #8]
 *   0x0823e232  str r3, [sp, #4]
 *   0x0823e234  ldrb r3, [r6]
 *   0x0823e236  str r3, [sp]
 *   0x0823e238  ldr r1, [pc, #0x168]
 *   0x0823e23a  ldr r0, [pc, #0x114]
 *   0x0823e23c  mov r3, r4
 *   0x0823e23e  movs r2, #3
 *   0x0823e240  bl #0x8309260
 *   0x0823e244  b #0x823e116
 *   0x0823e246  ldr r3, [pc, #0x160]
 *   0x0823e248  movs r2, #5
 *   0x0823e24a  strb r2, [r3]
 *   0x0823e24c  ldr r3, [pc, #0x15c]
 *   0x0823e24e  strb.w r7, [sp, #0x28]
 *   0x0823e252  ldr r3, [r3, #0x14]
 *   0x0823e254  strb.w r3, [sp, #0x25]
 *   0x0823e258  mov.w sb, #1
 *   0x0823e25c  add r0, sp, #0x24
 *   0x0823e25e  strb.w sb, [sp, #0x29]
 *   0x0823e262  bl #0x823dff0
 *   0x0823e266  mov r5, r0
 *   0x0823e268  cmp r0, #0
 *   0x0823e26a  bne #0x823e212
 *   0x0823e26c  ldrb r3, [r6, #1]
 *   0x0823e26e  str.w r0, [r8]
 *   0x0823e272  cbz r3, #0x823e286
 *   0x0823e274  cmp r3, sb
 *   0x0823e276  beq #0x823e284
 *   0x0823e278  ldr r1, [pc, #0x134]
 *   0x0823e27a  ldr r0, [pc, #0xd4]
 *   0x0823e27c  mov r2, sb
 *   0x0823e27e  bl #0x8309e10
 *   0x0823e282  b #0x823e212
 *   0x0823e284  mov r0, r3
 *   0x0823e286  mov r1, r7
 *   0x0823e288  bl #0x81ed2c8
 *   0x0823e28c  b #0x823e212
 *   0x0823e28e  mvn r4, #0x66
 *   0x0823e292  b #0x823e226
 *   0x0823e294  mvn r4, #0x64
 *   0x0823e298  b #0x823e226
 *   0x0823e29a  cmp r4, #8
 *   0x0823e29c  bne.w #0x823e116
 *   0x0823e2a0  ldr r3, [pc, #0xec]
 *   0x0823e2a2  ldrb r3, [r3, #0x10]
 *   0x0823e2a4  cmp r3, #0
 *   0x0823e2a6  beq.w #0x823e116
 *   0x0823e2aa  ldr r5, [pc, #0xe8]
 *   0x0823e2ac  ldr r4, [r5]
 *   0x0823e2ae  cmp r4, #0
 *   0x0823e2b0  beq #0x823e340
 *   0x0823e2b2  add r0, sp, #0x24
 *   0x0823e2b4  bl #0x8309fb0
 *   0x0823e2b8  ldr r3, [r5]
 *   0x0823e2ba  ldr r0, [sp, #0x24]
 *   0x0823e2bc  cmp r4, r3
 *   0x0823e2be  ittet eq
 *   0x0823e2c0  ldr r3, [pc, #0xf0]
 *   0x0823e2c2  ldr r4, [r3]
 *   0x0823e2c4  movs r4, #0
 *   0x0823e2c6  and r4, r4, #1
 *   0x0823e2ca  bl #0x830a390
 *   0x0823e2ce  ldr r3, [pc, #0xd8]
 *   0x0823e2d0  ldr r1, [pc, #0xe4]
 *   0x0823e2d2  ldrb r6, [r3]
 *   0x0823e2d4  ldr r0, [pc, #0x78]
 *   0x0823e2d6  uxtb r6, r6
 *   0x0823e2d8  str r6, [sp]
 *   0x0823e2da  mov r3, r4
 *   0x0823e2dc  movs r2, #2
 *   0x0823e2de  bl #0x8309260
 *   0x0823e2e2  movs r7, #0
 *   0x0823e2e4  cmp r4, #1
 *   0x0823e2e6  str r7, [sp, #0x24]
 *   0x0823e2e8  beq.w #0x823e116
 *   0x0823e2ec  subs r6, #1
 *   0x0823e2ee  cmp r6, #2
 *   0x0823e2f0  bls.w #0x823e116
 *   0x0823e2f4  ldr r4, [r5]
 *   0x0823e2f6  cbz r4, #0x823e346
 *   0x0823e2f8  bl #0x8309ec0
 *   0x0823e2fc  str r7, [sp]
 *   0x0823e2fe  mov r2, r0
 *   0x0823e300  add r3, sp, #0x24
 *   0x0823e302  movs r1, #6
 *   0x0823e304  mov r0, r4
 *   0x0823e306  bl #0x8309850
 *   0x0823e30a  cmp r0, #1
 *   0x0823e30c  beq #0x823e346
 *   0x0823e30e  ldr r1, [pc, #0xac]
 *   0x0823e310  ldr r0, [pc, #0x3c]
 *   0x0823e312  mov r2, r7
 *   0x0823e314  bl #0x8309e10
 *   0x0823e318  ldr r1, [pc, #0xa4]
 *   0x0823e31a  movw r2, #0x686
 *   0x0823e31e  add.w r0, r1, #0x41
 *   0x0823e322  bl #0x8267e20
 *   0x0823e326  ldr r3, [sp, #0x24]
 *   0x0823e328  cmp r3, #0
 *   0x0823e32a  beq.w #0x823e116
 *   0x0823e32e  ldr r3, [pc, #0x4c]
 *   0x0823e330  mov.w r2, #0x10000000
 *   0x0823e334  str r2, [r3]
 *   0x0823e336  dsb sy
 *   0x0823e33a  isb sy
 *   0x0823e33e  b #0x823e116
 *   0x0823e340  mvn r4, #1
 *   0x0823e344  b #0x823e2ce
 *   0x0823e346  ldr r0, [r5]
 *   0x0823e348  movs r1, #1
 *   0x0823e34a  bl #0x823dd64
 *   0x0823e34e  b #0x823e326
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e479c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ed2c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823dd64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823dff0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0823fac8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ec0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309fb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a300(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a390(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0823e0a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0823e0a8;
L0823e0a8:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = 0x08338F0Cu;
    r4 = r1;
    r7 = r2;
    r6 = r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r1;
    r1 = 0x0609F0A8u;
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e174;
L0823e0c4:
    r3 = 0x14239F8Cu;
    r5 = 0x14239F90u;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r4;
    r0 = ext_08309fb0(r0, r1, r2, r3);
    r1 = 0x14239FC8u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + (r0 << 3))) = (uint32_t)r7;
    r5 = r5 + sh_lsl(r0, 3u);
    { int64_t _d = (int64_t)(r0) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000004u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r4 = r0 + 0x00000001u;
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r6;
    r0 = *(volatile uint32_t *)((_frame + 952));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r4;
    r0 = ext_0830a390(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r0 = ext_08309fb0(r0, r1, r2, r3);
    r3 = 0x14239FBCu;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    if (r4 == 0) goto L0823e11c;
L0823e0fc:
    r0 = *(volatile uint32_t *)((_frame + 972));
    r0 = ext_0830a390(r0, r1, r2, r3);
    r0 = 0x0609F103u;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r3 = ~0x00000003u;
L0823e10c:
    r1 = 0x0609F182u;
    r0 = 0x08338F0Cu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L0823e116:
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L0823e11c:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)((_frame + 972));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r0 = ext_0830a390(r0, r1, r2, r3);
    r3 = 0x14239FECu;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08309ec0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r4;
    r2 = r0;
    r3 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000000Cu;
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08309850(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e15a;
L0823e140:
    r0 = 0x0609F11Bu;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r1 = 0x0609F13Fu;
    r2 = 0x04C9u;
    r0 = r1 + 0x00000041u;
    r0 = ext_08267e20(r0, r1, r2, r3);
    r3 = ~0x00000002u;
    goto L0823e10c;
L0823e15a:
    r3 = *(volatile uint32_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e10c;
L0823e160:
    r3 = 0xE000ED04u;
    r2 = 0x10000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    /* dsb (no observable effect in model) */
    /* isb (no observable effect in model) */
    r3 = r4;
    goto L0823e10c;
L0823e174:
    { int64_t _d = (int64_t)(r4) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000006u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e29a;
L0823e17a:
    r5 = 0x14239F8Cu;
    r6 = 0x14239FCCu;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r4;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r5;
    if (!fZ) goto L0823e230;
L0823e194:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r1 = 0x0609F1BEu;
    r0 = 0x08338F0Cu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e1c2;
L0823e1a6:
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    *(volatile uint8_t *)((_frame + 953)) = (uint8_t)r3;
    r0 = ext_0823dff0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0823e1c2;
L0823e1b6:
    r3 = r0;
    r1 = 0x0609F202u;
    r0 = 0x08338F0Cu;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0830a300(r0, r1, r2, r3);
L0823e1c2:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    { int64_t _d = (int64_t)(r3) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e226;
L0823e1c8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e28e;
L0823e1ce:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r7) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000005u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000009u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0823e294;
L0823e1d6:
    r0 = r7;
    r0 = ext_0823fac8(r0, r1, r2, r3);
    r1 = r0;
    r0 = 0x0609F248u;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r2 = 0x1423A026u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    if (r3 != 0) goto L0823e246;
L0823e1ea:
    r1 = 0x14239FE8u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    if (r0 == 0) goto L0823e246;
L0823e1f0:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 9));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r1 = 0x000003E8u;
    r2 = r1 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r1 ? (r2 / r1) : 0;
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309850(r0, r1, r2, r3);
    if (r0 != 0) goto L0823e246;
L0823e208:
    r0 = 0x0609F267u;
    r0 = ext_081e479c(r0, r1, r2, r3);
    r5 = ~0x00000002u;
L0823e212:
    r3 = r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0609F2CDu;
    r0 = 0x08338F0Cu;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = 0x1423A002u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
L0823e226:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint16_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint32_t)r3;
L0823e230:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r3;
    r1 = 0x0609F312u;
    r0 = 0x08338F0Cu;
    r3 = r4;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0823e116;
L0823e246:
    r3 = 0x0428FD28u;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 = 0x142077A4u;
    *(volatile uint8_t *)((_frame + 976)) = (uint8_t)r7;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 20));
    *(volatile uint8_t *)((_frame + 973)) = (uint8_t)r3;
    r9 = 0x00000001u;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    *(volatile uint8_t *)((_frame + 977)) = (uint8_t)r9;
    r0 = ext_0823dff0(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e212;
L0823e26c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r0;
    if (r3 == 0) goto L0823e286;
L0823e274:
    { int64_t _d = (int64_t)(r3) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r9)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e284;
L0823e278:
    r1 = 0x0609F295u;
    r0 = 0x08338F0Cu;
    r2 = r9;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L0823e212;
L0823e284:
    r0 = r3;
L0823e286:
    r1 = r7;
    r0 = ext_081ed2c8(r0, r1, r2, r3);
    goto L0823e212;
L0823e28e:
    r4 = ~0x00000066u;
    goto L0823e226;
L0823e294:
    r4 = ~0x00000064u;
    goto L0823e226;
L0823e29a:
    { int64_t _d = (int64_t)(r4) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000008u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0823e116;
L0823e2a0:
    r3 = 0x1423A026u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e116;
L0823e2aa:
    r5 = 0x14239FE8u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e340;
L0823e2b2:
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r0 = ext_08309fb0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = *(volatile uint32_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x14239FE0u;
    }
    if (fZ) {
        r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    }
    if (!fZ) {
        r4 = 0x00000000u;
    }
    if (fZ) {
        r4 = (r4 & 0x00000001u);
    }
    r0 = ext_0830a390(r0, r1, r2, r3);
L0823e2ce:
    r3 = 0x0428FD28u;
    r1 = 0x0609F368u;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = 0x08338F0Cu;
    r6 = r6 & 0xFFu;
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r6;
    r3 = r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r7;
    if (fZ) goto L0823e116;
L0823e2ec:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0823e116;
L0823e2f4:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    if (r4 == 0) goto L0823e346;
L0823e2f8:
    r0 = ext_08309ec0(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r7;
    r2 = r0;
    r3 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000024u;
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_08309850(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e346;
L0823e30e:
    r1 = 0x0609F3ADu;
    r0 = 0x08338F0Cu;
    r2 = r7;
    r0 = ext_08309e10(r0, r1, r2, r3);
    r1 = 0x0609F3FBu;
    r2 = 0x0686u;
    r0 = r1 + 0x00000041u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0823e326:
    r3 = *(volatile uint32_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0823e116;
L0823e32e:
    r3 = 0xE000ED04u;
    r2 = 0x10000000u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    /* dsb (no observable effect in model) */
    /* isb (no observable effect in model) */
    goto L0823e116;
L0823e340:
    r4 = ~0x00000001u;
    goto L0823e2ce;
L0823e346:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0823dd64(r0, r1, r2, r3);
    goto L0823e326;
    return r0;
}
