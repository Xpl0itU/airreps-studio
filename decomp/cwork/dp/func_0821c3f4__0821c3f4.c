/*
 * func_0821c3f4 — S865 CM4 image, flash 0x0821C3F4, 204 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0821c3f4  push {r4, r5, r6, lr}
 *   0x0821c3f6  mov r4, r1
 *   0x0821c3f8  sub sp, #0x38
 *   0x0821c3fa  mov r6, r0
 *   0x0821c3fc  cbz r0, #0x821c400
 *   0x0821c3fe  cbnz r1, #0x821c40e
 *   0x0821c400  ldr r1, [pc, #0xbc]
 *   0x0821c402  movs r2, #0
 *   0x0821c404  ldr r0, [pc, #0xbc]
 *   0x0821c406  bl #0x8309260
 *   0x0821c40a  add sp, #0x38
 *   0x0821c40c  pop {r4, r5, r6, pc}
 *   0x0821c40e  mov r1, r0
 *   0x0821c410  mov.w r0, #0x50000000
 *   0x0821c414  bl #0x8296754
 *   0x0821c418  mov r5, r0
 *   0x0821c41a  cbnz r0, #0x821c422
 *   0x0821c41c  ldr r1, [pc, #0xa8]
 *   0x0821c41e  mov r2, r0
 *   0x0821c420  b #0x821c404
 *   0x0821c422  movs r1, #0
 *   0x0821c424  mov r0, r6
 *   0x0821c426  bl #0x8259c64
 *   0x0821c42a  strb.w r0, [r4, #0x2e]
 *   0x0821c42e  mov r0, r5
 *   0x0821c430  bl #0x821e2d8
 *   0x0821c434  ldr r1, [pc, #0x94]
 *   0x0821c436  str r0, [sp]
 *   0x0821c438  mov r3, r5
 *   0x0821c43a  movs r2, #2
 *   0x0821c43c  mov r6, r0
 *   0x0821c43e  ldr r0, [pc, #0x84]
 *   0x0821c440  bl #0x8309260
 *   0x0821c444  bl #0x81fdb00
 *   0x0821c448  cmp r0, #0x40
 *   0x0821c44a  bne #0x821c456
 *   0x0821c44c  cmp r6, #0x50
 *   0x0821c44e  bne #0x821c456
 *   0x0821c450  ldr r1, [pc, #0x7c]
 *   0x0821c452  movs r2, #0
 *   0x0821c454  b #0x821c404
 *   0x0821c456  movs r3, #0x81
 *   0x0821c458  strb.w r3, [sp, #0x30]
 *   0x0821c45c  lsls r2, r6, #0x1a
 *   0x0821c45e  mov.w r3, #0x30
 *   0x0821c462  str r4, [sp, #0x34]
 *   0x0821c464  strh.w r3, [sp, #0x32]
 *   0x0821c468  beq #0x821c476
 *   0x0821c46a  movs r2, #1
 *   0x0821c46c  add.w r1, sp, r3
 *   0x0821c470  mov r0, r5
 *   0x0821c472  bl #0x829597c
 *   0x0821c476  ldrh r3, [r4, #0x2c]
 *   0x0821c478  str r3, [sp, #0x2c]
 *   0x0821c47a  ldrb.w r3, [r4, #0x2b]
 *   0x0821c47e  str r3, [sp, #0x28]
 *   0x0821c480  ldrb.w r3, [r4, #0x2a]
 *   0x0821c484  str r3, [sp, #0x24]
 *   0x0821c486  ldr r3, [r4, #0x14]
 *   0x0821c488  str r3, [sp, #0x20]
 *   0x0821c48a  ldr r3, [r4, #0x10]
 *   0x0821c48c  str r3, [sp, #0x1c]
 *   0x0821c48e  ldr r3, [r4, #0xc]
 *   0x0821c490  str r3, [sp, #0x18]
 *   0x0821c492  ldrh r3, [r4, #0xa]
 *   0x0821c494  ldr r1, [pc, #0x3c]
 *   0x0821c496  ldr r0, [pc, #0x2c]
 *   0x0821c498  ubfx r3, r3, #4, #0xc
 *   0x0821c49c  str r3, [sp, #0x14]
 *   0x0821c49e  ldrb r3, [r4, #0xa]
 *   0x0821c4a0  and r3, r3, #0xf
 *   0x0821c4a4  str r3, [sp, #0x10]
 *   0x0821c4a6  ldrh r3, [r4, #8]
 *   0x0821c4a8  str r3, [sp, #0xc]
 *   0x0821c4aa  ldrh r3, [r4, #6]
 *   0x0821c4ac  str r3, [sp, #8]
 *   0x0821c4ae  ldrb r3, [r4, #5]
 *   0x0821c4b0  str r3, [sp, #4]
 *   0x0821c4b2  ldrb r3, [r4, #4]
 *   0x0821c4b4  str r3, [sp]
 *   0x0821c4b6  movs r2, #0xd
 *   0x0821c4b8  ldr r3, [r4]
 *   0x0821c4ba  bl #0x8309260
 *   0x0821c4be  b #0x821c40a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821e2d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08259c64(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829597c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296754(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0821c3f4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821c3f4;
L0821c3f4:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r1;
    r6 = r0;
    if (r0 == 0) goto L0821c400;
L0821c3fe:
    if (r1 != 0) goto L0821c40e;
L0821c400:
    r1 = 0x0607F2CAu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821c404:
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
L0821c40a:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821c40e:
    r1 = r0;
    r0 = 0x50000000u;
    r0 = ext_08296754(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L0821c422;
L0821c41c:
    r1 = 0x0607F311u;
    r2 = r0;
    goto L0821c404;
L0821c422:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_08259c64(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 46)) = (uint8_t)r0;
    r0 = r5;
    r0 = ext_0821e2d8(r0, r1, r2, r3);
    r1 = 0x0607F359u;
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r0;
    r3 = r5;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081fdb00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000040u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821c456;
L0821c44c:
    { int64_t _d = (int64_t)(r6) - (0x00000050u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000050u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821c456;
L0821c450:
    r1 = 0x0607F3C5u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821c404;
L0821c456:
    r3 = 0x00000081u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1000)) = (uint8_t)r3;
    r2 = sh_lsl(r6, 0x0000001Au);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = 0x00000030u;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r4;
    *(volatile uint16_t *)((_frame + 1002)) = (uint16_t)r3;
    if (fZ) goto L0821c476;
L0821c46a:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 952) + r3;
    r0 = r5;
    r0 = ext_0829597c(r0, r1, r2, r3);
L0821c476:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 43));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 42));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r1 = 0x0607F447u;
    r0 = 0x08339484u;
    r3 = (r3 >> 4) & 0x00000FFFu;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r3 = (r3 & 0x0000000Fu);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint32_t *)((_frame + 952)) = (uint32_t)r3;
    r2 = 0x0000000Du;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0821c40a;
    return r0;
}
