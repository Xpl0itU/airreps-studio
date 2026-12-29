/*
 * fn_08259e98 — S865 CM4 image, flash 0x08259E98, 80 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08259e98  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x08259e9a  ldr r5, [pc, #0x4c]
 *   0x08259e9c  ldrb r3, [r5]
 *   0x08259e9e  cmp r3, #2
 *   0x08259ea0  beq #0x8259ee0
 *   0x08259ea2  ldrb r3, [r5, #7]
 *   0x08259ea4  cmp r3, #2
 *   0x08259ea6  beq #0x8259ee4
 *   0x08259ea8  ldrb r4, [r5, #0xe]
 *   0x08259eaa  cmp r4, #2
 *   0x08259eac  bne #0x8259edc
 *   0x08259eae  movs r6, #0
 *   0x08259eb0  rsb r4, r4, r4, lsl #3
 *   0x08259eb4  ldr r1, [pc, #0x34]
 *   0x08259eb6  ldr r0, [pc, #0x38]
 *   0x08259eb8  str r6, [sp, #0xc]
 *   0x08259eba  mov r2, r6
 *   0x08259ebc  strd r6, r6, [sp, #4]
 *   0x08259ec0  bl #0x8309260
 *   0x08259ec4  strb r6, [r5, r4]
 *   0x08259ec6  adds r4, #1
 *   0x08259ec8  movs r2, #6
 *   0x08259eca  adds r1, r5, r4
 *   0x08259ecc  add r0, sp, #4
 *   0x08259ece  bl #0x8309de0
 *   0x08259ed2  movs r3, #0x40
 *   0x08259ed4  add r0, sp, #4
 *   0x08259ed6  str r3, [sp, #0xc]
 *   0x08259ed8  bl #0x81ff8f0
 *   0x08259edc  add sp, #0x10
 *   0x08259ede  pop {r4, r5, r6, pc}
 *   0x08259ee0  movs r4, #0
 *   0x08259ee2  b #0x8259eae
 *   0x08259ee4  movs r4, #1
 *   0x08259ee6  b #0x8259eae
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t fn_08259e98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08259e98;
L08259e98:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x1423B249u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08259ee0;
L08259ea2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 7));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08259ee4;
L08259ea8:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 14));
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08259edc;
L08259eae:
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = sh_lsl(r4, 3u) - r4;
    r1 = 0x060B619Au;
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r6;
    r2 = r6;
    *(volatile uint32_t *)((_frame + 996)) = r6;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r6;
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + r4)) = (uint8_t)r6;
    { uint64_t _s = (uint64_t)(r4) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = 0x00000040u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
L08259edc:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08259ee0:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08259eae;
L08259ee4:
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08259eae;
    return r0;
}
