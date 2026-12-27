/*
 * fn_082b9adc — S865 CM4 image, flash 0x082B9ADC, 132 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082b9adc  push {r4, r5, r6, lr}
 *   0x082b9ade  mov r5, r1
 *   0x082b9ae0  mov r4, r0
 *   0x082b9ae2  mov r3, r0
 *   0x082b9ae4  movs r2, #5
 *   0x082b9ae6  ldrb r0, [r5, #4]
 *   0x082b9ae8  movs r1, #1
 *   0x082b9aea  bl #0x82cf634
 *   0x082b9aee  ldrb.w r2, [r5, #0x8b]
 *   0x082b9af2  ldrh r1, [r4]
 *   0x082b9af4  lsls r0, r2, #0x1f
 *   0x082b9af6  ite pl
 *   0x082b9af8  ubfx r2, r2, #1, #1
 *   0x082b9afc  movs r2, #0
 *   0x082b9afe  add r2, r5
 *   0x082b9b00  movs r6, #0x25
 *   0x082b9b02  ldrsb.w r0, [r2, #0x78]
 *   0x082b9b06  strb r6, [r4, r1]
 *   0x082b9b08  adds r3, r4, r1
 *   0x082b9b0a  ldrb.w r1, [r5, #0x8b]
 *   0x082b9b0e  strb r1, [r3, #1]
 *   0x082b9b10  ldrsb.w r1, [r2, #0x7c]
 *   0x082b9b14  subs r6, r1, r0
 *   0x082b9b16  rsbs r1, r6, #0
 *   0x082b9b18  adcs r1, r6
 *   0x082b9b1a  ldrb r6, [r3, #2]
 *   0x082b9b1c  bfi r6, r1, #0, #1
 *   0x082b9b20  strb r6, [r3, #2]
 *   0x082b9b22  ldrsb.w r1, [r2, #0x7a]
 *   0x082b9b26  sub.w ip, r1, r0
 *   0x082b9b2a  rsbs.w r2, ip, #0
 *   0x082b9b2e  uxtb r1, r6
 *   0x082b9b30  adc.w r2, r2, ip
 *   0x082b9b34  and r1, r1, #1
 *   0x082b9b38  orr.w r1, r1, r2, lsl #1
 *   0x082b9b3c  strb r1, [r3, #2]
 *   0x082b9b3e  ldrsb.w r2, [r5, #0x89]
 *   0x082b9b42  strb r2, [r3, #3]
 *   0x082b9b44  ldr r2, [pc, #0x18]
 *   0x082b9b46  movs r1, #0xa
 *   0x082b9b48  ldrsh.w r2, [r2, #0x82]
 *   0x082b9b4c  sdiv r2, r2, r1
 *   0x082b9b50  add r2, r0
 *   0x082b9b52  strb r2, [r3, #4]
 *   0x082b9b54  mov r0, r4
 *   0x082b9b56  movs r1, #2
 *   0x082b9b58  pop.w {r4, r5, r6, lr}
 *   0x082b9b5c  b.w #0x82d11a0
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cf634(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082b9adc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b9adc;
L082b9adc:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf634(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 139));
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = sh_lsl(r2, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r2 = (r2 >> 1) & 0x00000001u;
    }
    if (fN) {
        r2 = 0x00000000u;
    }
    r2 = r2 + r5;
    r6 = 0x00000025u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r2 + 120)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r1)) = (uint8_t)r6;
    { uint64_t _s = (uint64_t)(r4) + (r1);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 139));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r1;
    r1 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r2 + 124)));
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r6)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r1) + (r6) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r6 = (r6 & ~0x00000001u) | ((r1 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r6;
    r1 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r2 + 122)));
    r12 = r1 - r0;
    { int64_t _d = (int64_t)(0x00000000u) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r12)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = r6 & 0xFFu;
    { uint64_t _s = (uint64_t)(r2) + (r12) + fC;
      _res = (uint32_t)_s; }
    r2 = _res;
    r1 = (r1 & 0x00000001u);
    r1 = (r1 | sh_lsl(r2, 1u));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r1;
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r5 + 137)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r2;
    r2 = 0x142422A4u;
    r1 = 0x0000000Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + 130)));
    r2 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r2 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r2 / (int32_t)r1);
    r2 = r2 + r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint8_t)r2;
    r0 = r4;
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
