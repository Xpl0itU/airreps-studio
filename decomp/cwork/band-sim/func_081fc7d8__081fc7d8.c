/*
 * func_081fc7d8 — S865 CM4 image, flash 0x081FC7D8, 36 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x081fc7d8  push {r0, r1, r4, lr}
 *   0x081fc7da  movs r4, #0
 *   0x081fc7dc  mov r0, r4
 *   0x081fc7de  add r1, sp, #4
 *   0x081fc7e0  str r4, [sp, #4]
 *   0x081fc7e2  bl #0x830a0c0
 *   0x081fc7e6  cmp r0, r4
 *   0x081fc7e8  itttt ge
 *   0x081fc7ea  ldr r4, [sp, #4]
 *   0x081fc7ec  mov.w r0, #0x3e8
 *   0x081fc7f0  muls r0, r4, r0
 *   0x081fc7f2  lsrs r0, r0, #0xf
 *   0x081fc7f4  it lt
 *   0x081fc7f6  mov r0, r4
 *   0x081fc7f8  add sp, #8
 *   0x081fc7fa  pop {r4, pc}
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0830a0c0(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
uint32_t func_081fc7d8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    (void)_frame; (void)lr_;
    goto L081fc7d8;
L081fc7d8:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    *(uint32_t *)((_frame + 1012)) = (uint32_t)r4;
    r0 = ext_0830a0c0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r4)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((_itfN == _itfV)) {
        r4 = *(uint32_t *)((_frame + 1012));
    }
    if ((_itfN == _itfV)) {
        r0 = 0x000003E8u;
    }
    if ((_itfN == _itfV)) {
        r0 = r4 * r0;
        _res = r0;
        fN = (int)(_res >> 31); fZ = (_res == 0);
    }
    if ((_itfN == _itfV)) {
        r0 = sh_lsr(r0, 0x0000000Fu);
        _res = r0;
        fN = (int)(_res >> 31); fZ = (_res == 0);
        if (_shc >= 0) fC = _shc;
    }
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if ((_itfN != _itfV)) {
        r0 = r4;
    }
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
