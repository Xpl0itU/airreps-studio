/*
 * boot_0800b0f8 — boot region, flash 0x0800B0F8, 116 bytes.
 * GENERATED candidate (Task CN, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x0800b0f8  push {r4, r5, r6, lr}
 *   0x0800b0fa  ldr r3, [r0]
 *   0x0800b0fc  ldr r2, [r0, #0x14]
 *   0x0800b0fe  mvns r3, r3
 *   0x0800b100  cmp r2, r3
 *   0x0800b102  mov r4, r0
 *   0x0800b104  beq #0x800b108
 *   0x0800b106  b #0x800b106
 *   0x0800b108  bl #0x800a348
 *   0x0800b10c  mov r6, r0
 *   0x0800b10e  mov r0, r4
 *   0x0800b110  bl #0x800a400
 *   0x0800b114  ldr.w r3, [r4, #0xb0]
 *   0x0800b118  mov r0, r4
 *   0x0800b11a  ldrb r1, [r3, #0xb]
 *   0x0800b11c  bl #0x800b650
 *   0x0800b120  ldr.w r3, [r4, #0xb0]
 *   0x0800b124  mov r5, r0
 *   0x0800b126  ldrb r1, [r3, #0xf]
 *   0x0800b128  mov r0, r4
 *   0x0800b12a  bl #0x800b650
 *   0x0800b12e  ldr.w r3, [r4, #0xb0]
 *   0x0800b132  ldrb r1, [r3, #0xc]
 *   0x0800b134  ldr r3, [pc, #0x30]
 *   0x0800b136  lsls r5, r5, #8
 *   0x0800b138  orr.w r5, r5, r1, lsl #16
 *   0x0800b13c  orrs r5, r0
 *   0x0800b13e  movs r2, #1
 *   0x0800b140  ldrh.w r0, [r4, #0xc6]
 *   0x0800b144  strb.w r2, [r3, #0x685]
 *   0x0800b148  orr r1, r5, #0x3c
 *   0x0800b14c  bl #0x800b684
 *   0x0800b150  mov r0, r6
 *   0x0800b152  bl #0x800b7b8
 *   0x0800b156  movs r1, #0
 *   0x0800b158  mov r0, r4
 *   0x0800b15a  bl #0x800aff8
 *   0x0800b15e  adds r0, #0x79
 *   0x0800b160  beq #0x800b156
 *   0x0800b162  movs r0, #0
 *   0x0800b164  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800a348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a400(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800aff8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b650(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b684(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b7b8(uint32_t, uint32_t, uint32_t, uint32_t);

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
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
__attribute__((section(".text.func_0800b0f8"), used))
uint32_t boot_0800b0f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    goto L0800b0f8;
L0800b0f8:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r3 = ~r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (fZ) goto L0800b108;
L0800b106:
    goto L0800b106;
L0800b108:
    r0 = ext_0800a348(r0, r1, r2, r3);
    r6 = r0;
    r0 = r4;
    r0 = ext_0800a400(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r0 = r4;
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r0 = ext_0800b650(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r5 = r0;
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 15));
    r0 = r4;
    r0 = ext_0800b650(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r3 = 0x04015000u;
    r5 = sh_lsl(r5, 0x00000008u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = (r5 | sh_lsl(r1, 16u));
    r5 = (r5 | r0);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 198));
    *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1669)) = (uint8_t)r2;
    r1 = (r5 | 0x0000003Cu);
    r0 = ext_0800b684(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
L0800b156:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0800aff8(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r0) + (0x00000079u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000079u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    if (fZ) goto L0800b156;
L0800b162:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
