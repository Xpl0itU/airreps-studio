/*
 * fn_0830e3d6 — S865 CM4 image, flash 0x0830E3D6, 176 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0830e3d6  ldr r5, [pc, #0x20]
 *   0x0830e3d8  ldr r5, [r2, r1]
 *   0x0830e3da  rsbs r7, r3, #0
 *   0x0830e3dc  lsls r4, r2, #1
 *   0x0830e3de  strb r3, [r4, #1]
 *   0x0830e3e0  ldrsh r5, [r6, r5]
 *   0x0830e3e2  ldr r6, [r4, #0x14]
 *   0x0830e3e4  strb r4, [r5, #0x11]
 *   0x0830e3e6  strb r5, [r4, #9]
 *   0x0830e3e8  ldr r0, [r0, #0x50]
 *   0x0830e3ea  str r7, [r5, #0x44]
 *   0x0830e3ec  ldr r5, [r6, #0x44]
 *   0x0830e3ee  ldrsh r5, [r4, r5]
 *   0x0830e3f0  ldr r6, [r4, #0x14]
 *   0x0830e3f2  strb r4, [r5, #0x11]
 *   0x0830e3f4  strb r5, [r4, #9]
 *   0x0830e3f6  ldr r4, [pc, #0]
 *   0x0830e3f8  str r7, [r5, #0x74]
 *   0x0830e3fa  ldr r7, [r4, #0x14]
 *   0x0830e3fc  str r6, [r5, #0x74]
 *   0x0830e3fe  movs r0, #0x3a
 *   0x0830e400  ldrsb r6, [r1, r1]
 *   0x0830e402  cmp r3, sb
 *   0x0830e404  movs r0, #0x59
 *   0x0830e406  ldr r0, [r6, #0x74]
 *   0x0830e408  strb r2, [r6, #0x11]
 *   0x0830e40a  movs r5, #0x5b
 *   0x0830e40c  ldrb r4, [r4, r5]
 *   0x0830e40e  movs r0, #0x3a
 *   0x0830e410  strb r5, [r4, #0xc]
 *   0x0830e412  strb r0, [r0, r4]
 *   0x0830e414  strh r1, [r0, r1]
 *   0x0830e416  ldrsh r4, [r2, r5]
 *   0x0830e418  movs r0, r6
 *   0x0830e41a  adcs r5, r2
 *   0x0830e41c  strb r2, [r2, r1]
 *   0x0830e41e  adds r1, #0x5f
 *   0x0830e420  strb r0, [r0, r4]
 *   0x0830e422  strh r1, [r0, r1]
 *   0x0830e424  ldrsh r4, [r2, r5]
 *   0x0830e426  movs r2, r6
 *   0x0830e428  strb r5, [r1, r5]
 *   0x0830e42a  ldrsh r0, [r3, r5]
 *   0x0830e42c  strh r5, [r2, r5]
 *   0x0830e42e  ldrsh r2, [r0, r5]
 *   0x0830e430  ldr r7, [pc, #0x10c]
 *   0x0830e432  ldrsh r5, [r1, r5]
 *   0x0830e434  cmp r7, #0x31
 *   0x0830e436  strh r5, [r2, r5]
 *   0x0830e438  ldrsh r2, [r0, r5]
 *   0x0830e43a  add r3, r8
 *   0x0830e43c  ldrsh r3, [r0, r5]
 *   0x0830e43e  movs r1, r6
 *   0x0830e440  strb r5, [r1, r5]
 *   0x0830e442  ldrsh r0, [r3, r5]
 *   0x0830e444  strh r5, [r2, r5]
 *   0x0830e446  ldrsh r2, [r0, r5]
 *   0x0830e448  ldr r7, [pc, #0x10c]
 *   0x0830e44a  ldrsh r5, [r1, r5]
 *   0x0830e44c  cmp r7, #0x32
 *   0x0830e44e  strh r5, [r2, r5]
 *   0x0830e450  ldrsh r2, [r0, r5]
 *   0x0830e452  add r3, r8
 *   0x0830e454  ldrsh r3, [r0, r5]
 *   0x0830e456  movs r2, r6
 *   0x0830e458  ldr r1, [pc, #0x104]
 *   0x0830e45a  ldrsh r2, [r2, r5]
 *   0x0830e45c  str r3, [r2, r1]
 *   0x0830e45e  lsls r0, r2, #1
 *   0x0830e460  strb r5, [r1, r5]
 *   0x0830e462  ldrsh r0, [r3, r5]
 *   0x0830e464  ldr r4, [pc, #0x118]
 *   0x0830e466  strh r1, [r0, r5]
 *   0x0830e468  lsls r0, r1, #1
 *   0x0830e46a  strb r5, [r1, r5]
 *   0x0830e46c  ldrsh r0, [r3, r5]
 *   0x0830e46e  strh r5, [r2, r5]
 *   0x0830e470  ldrsh r2, [r0, r5]
 *   0x0830e472  ldr r7, [pc, #0x10c]
 *   0x0830e474  ldrsh r5, [r1, r5]
 *   0x0830e476  cmp r7, #0x32
 *   0x0830e478  strh r5, [r2, r5]
 *   0x0830e47a  ldrsh r2, [r0, r5]
 *   0x0830e47c  ldr r1, [pc, #0x120]
 *   0x0830e47e  lsls r4, r0, #1
 *   0x0830e480  strb r0, [r6, #9]
 *   0x0830e482  ldr r1, [r5, #0x64]
 *   0x0830e484  str r4, [r6, #0x64]
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>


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
uint32_t fn_0830e3d6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0830e3d6;
L0830e3d6:
    r5 = 0x6967676Fu;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + r1));
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r4 = sh_lsl(r2, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    r5 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r6 + r5)));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 80));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 68)) = (uint32_t)r7;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 68));
    r5 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r4 + r5)));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 17)) = (uint8_t)r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r5;
    r4 = 0x6967676Fu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 116)) = (uint32_t)r7;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 116)) = (uint32_t)r6;
    r0 = 0x0000003Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r1 + r1)));
    { int64_t _d = (int64_t)(r3) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r9)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000059u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 116));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 17)) = (uint8_t)r2;
    r5 = 0x0000005Bu;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r5));
    r0 = 0x0000003Au;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r4)) = (uint8_t)r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint16_t)r1;
    r4 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + r5)));
    r0 = r6;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r5) + (r2) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r1)) = (uint8_t)r2;
    { uint64_t _s = (uint64_t)(r1) + (0x0000005Fu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000005Fu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r4)) = (uint8_t)r0;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint16_t)r1;
    r4 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + r5)));
    r2 = r6;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r5)) = (uint8_t)r5;
    r0 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + r5)));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + r5)) = (uint16_t)r5;
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r0 + r5)));
    r7 = 0x69747065u;
    r5 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r1 + r5)));
    { int64_t _d = (int64_t)(r7) - (0x00000031u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000031u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + r5)) = (uint16_t)r5;
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r0 + r5)));
    r3 = r3 + r8;
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r0 + r5)));
    r1 = r6;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r5)) = (uint8_t)r5;
    r0 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + r5)));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + r5)) = (uint16_t)r5;
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r0 + r5)));
    r7 = 0x73207838u;
    r5 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r1 + r5)));
    { int64_t _d = (int64_t)(r7) - (0x00000032u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000032u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + r5)) = (uint16_t)r5;
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r0 + r5)));
    r3 = r3 + r8;
    r3 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r0 + r5)));
    r2 = r6;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x30257830u;
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + r5)));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + r1)) = (uint32_t)r3;
    r0 = sh_lsl(r2, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r5)) = (uint8_t)r5;
    r0 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + r5)));
    r4 = 0x20696E63u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r5)) = (uint16_t)r1;
    r0 = sh_lsl(r1, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r5)) = (uint8_t)r5;
    r0 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r3 + r5)));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + r5)) = (uint16_t)r5;
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r0 + r5)));
    r7 = 0x20696E63u;
    r5 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r1 + r5)));
    { int64_t _d = (int64_t)(r7) - (0x00000032u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000032u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + r5)) = (uint16_t)r5;
    r2 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r0 + r5)));
    r1 = 0x656E696Cu;
    r4 = sh_lsl(r0, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9)) = (uint8_t)r0;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 100));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 100)) = (uint32_t)r4;
    return r0;
}
