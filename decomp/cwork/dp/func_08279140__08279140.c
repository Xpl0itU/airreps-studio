/*
 * func_08279140 — S865 CM4 image, flash 0x08279140, 86 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08279140  push {r4, r5, r6, lr}
 *   0x08279142  ldrb r5, [r0]
 *   0x08279144  ldr r2, [pc, #0x50]
 *   0x08279146  mov r4, r0
 *   0x08279148  movs r3, #0x64
 *   0x0827914a  lsls r1, r5, #2
 *   0x0827914c  movs r0, #0
 *   0x0827914e  bl #0x82822e4
 *   0x08279152  ldr r2, [pc, #0x48]
 *   0x08279154  str r0, [r2, #4]
 *   0x08279156  cbnz r0, #0x8279168
 *   0x08279158  ldr r2, [pc, #0x44]
 *   0x0827915a  movs r3, #0x68
 *   0x0827915c  add.w r1, r2, #0x4d
 *   0x08279160  bl #0x81fc7fc
 *   0x08279164  ldr r0, [pc, #0x3c]
 *   0x08279166  pop {r4, r5, r6, pc}
 *   0x08279168  add.w r3, r0, r5, lsl #1
 *   0x0827916c  str r3, [r2, #8]
 *   0x0827916e  adds r0, r4, #1
 *   0x08279170  movs r3, #0
 *   0x08279172  cmp r5, r3
 *   0x08279174  add.w r0, r0, #4
 *   0x08279178  bhi #0x827917e
 *   0x0827917a  movs r0, #0
 *   0x0827917c  b #0x8279166
 *   0x0827917e  ldr r1, [r2, #4]
 *   0x08279180  ldrh r4, [r0, #-0x4]
 *   0x08279184  strh.w r4, [r1, r3, lsl #1]
 *   0x08279188  ldr r1, [r2, #8]
 *   0x0827918a  ldrh r4, [r0, #-0x2]
 *   0x0827918e  strh.w r4, [r1, r3, lsl #1]
 *   0x08279192  adds r3, #1
 *   0x08279194  b #0x8279172
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08279140(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08279140;
L08279140:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x0832C76Du;
    r4 = r0;
    r3 = 0x00000064u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = sh_lsl(r5, 0x00000002u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082822e4(r0, r1, r2, r3);
    r2 = 0x142086D0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r0;
    if (r0 != 0) goto L08279168;
L08279158:
    r2 = 0x060D8F12u;
    r3 = 0x00000068u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Du;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
L08279166:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08279168:
    r3 = r0 + sh_lsl(r5, 1u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint32_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08279172:
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000004u;
    if ((fC && !fZ)) goto L0827917e;
L0827917a:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08279166;
L0827917e:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + -4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 1))) = (uint16_t)r4;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + -2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + (r3 << 1))) = (uint16_t)r4;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L08279172;
    return r0;
}
