/*
 * fn_0830f55c — S865 CM4 image, flash 0x0830F55C, 236 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0830f55c  ldrb r0, [r0]
 *   0x0830f55e  ldrb r0, [r7, #1]
 *   0x0830f560  ldrb r0, [r7, #1]
 *   0x0830f562  ldrb r0, [r7, #1]
 *   0x0830f564  ldrb r0, [r7, #1]
 *   0x0830f566  ldrb r0, [r7, #1]
 *   0x0830f568  lsls r0, r7, #1
 *   0x0830f56a  ldr r0, [r3, r1]
 *   0x0830f56c  ldr r0, [r3, r1]
 *   0x0830f56e  ldr r0, [r3, r1]
 *   0x0830f570  ldr r0, [r3, r1]
 *   0x0830f572  ldr r0, [r3, r1]
 *   0x0830f574  ldr r0, [r3, r1]
 *   0x0830f576  strb r0, [r0, #0x18]
 *   0x0830f578  str r1, [r4, #0x44]
 *   0x0830f57a  ldr r7, [r5, #0x64]
 *   0x0830f57c  ldrb r0, [r7, #1]
 *   0x0830f57e  ldrb r0, [r7, #1]
 *   0x0830f580  ldrb r0, [r7, #1]
 *   0x0830f582  lsls r0, r7, #1
 *   0x0830f584  adcs r6, r2
 *   0x0830f586  ldr r7, [pc, #0x110]
 *   0x0830f588  ldr r6, [r1, r1]
 *   0x0830f58a  ldr r0, [r3, r1]
 *   0x0830f58c  ldr r0, [r3, r1]
 *   0x0830f58e  ldr r0, [r3, r1]
 *   0x0830f590  strb r0, [r0, #0x18]
 *   0x0830f592  str r1, [r4, #0x44]
 *   0x0830f594  str r7, [r5, #0x64]
 *   0x0830f596  ldrb r6, [r4, #1]
 *   0x0830f598  ldrb r0, [r7, #1]
 *   0x0830f59a  ldrb r0, [r7, #1]
 *   0x0830f59c  lsls r0, r7, #1
 *   0x0830f59e  adcs r6, r2
 *   0x0830f5a0  ldr r7, [pc, #0x110]
 *   0x0830f5a2  mov r6, r8
 *   0x0830f5a4  ldr r0, [r3, r1]
 *   0x0830f5a6  ldr r0, [r3, r1]
 *   0x0830f5a8  ldr r0, [r3, r1]
 *   0x0830f5aa  ldr r0, [r0, #0x50]
 *   0x0830f5ac  ldr r5, [r4, #0x64]
 *   0x0830f5ae  ldr r5, [r6, #0x74]
 *   0x0830f5b0  ldrb r6, [r5, #1]
 *   0x0830f5b2  ldrb r0, [r7, #1]
 *   0x0830f5b4  ldrb r0, [r7, #1]
 *   0x0830f5b6  lsls r0, r7, #1
 *   0x0830f5b8  cmp r5, sb
 *   0x0830f5ba  strb r6, [r1, r5]
 *   0x0830f5bc  ldr r6, [pc, #0x13c]
 *   0x0830f5be  ldr r0, [r3, r1]
 *   0x0830f5c0  ldr r0, [r3, r1]
 *   0x0830f5c2  ldr r0, [r3, r1]
 *   0x0830f5c4  ldr r0, [r0, #0x50]
 *   0x0830f5c6  ldr r5, [r4, #0x64]
 *   0x0830f5c8  ldr r5, [r6, #0x74]
 *   0x0830f5ca  str r6, [r4, #0x64]
 *   0x0830f5cc  ldrb r0, [r7, #1]
 *   0x0830f5ce  ldrb r0, [r7, #1]
 *   0x0830f5d0  lsls r0, r7, #1
 *   0x0830f5d2  cmp r5, sb
 *   0x0830f5d4  strb r6, [r1, r5]
 *   0x0830f5d6  mov r7, sb
 *   0x0830f5d8  ldr r6, [r0, r1]
 *   0x0830f5da  ldr r0, [r3, r1]
 *   0x0830f5dc  ldr r0, [r3, r1]
 *   0x0830f5de  strb r0, [r0]
 *   0x0830f5e0  strb r7, [r5, #1]
 *   0x0830f5e2  ldr r7, [r5, #0x64]
 *   0x0830f5e4  ldrb r0, [r7, #1]
 *   0x0830f5e6  ldrb r0, [r7, #1]
 *   0x0830f5e8  ldrb r0, [r7, #1]
 *   0x0830f5ea  lsls r0, r7, #1
 *   0x0830f5ec  ldr r7, [pc, #0x140]
 *   0x0830f5ee  ldr r7, [pc, #0x140]
 *   0x0830f5f0  ldr r6, [r1, r1]
 *   0x0830f5f2  ldr r0, [r3, r1]
 *   0x0830f5f4  ldr r0, [r3, r1]
 *   0x0830f5f6  ldr r0, [r3, r1]
 *   0x0830f5f8  strb r0, [r0]
 *   0x0830f5fa  strb r7, [r5, #1]
 *   0x0830f5fc  str r7, [r5, #0x64]
 *   0x0830f5fe  ldrb r6, [r4, #1]
 *   0x0830f600  ldrb r0, [r7, #1]
 *   0x0830f602  ldrb r0, [r7, #1]
 *   0x0830f604  lsls r0, r7, #1
 *   0x0830f606  ldr r7, [pc, #0x140]
 *   0x0830f608  ldr r7, [pc, #0x140]
 *   0x0830f60a  mov r6, r8
 *   0x0830f60c  ldr r0, [r3, r1]
 *   0x0830f60e  ldr r0, [r3, r1]
 *   0x0830f610  ldr r0, [r3, r1]
 *   0x0830f612  add r0, r0
 *   0x0830f614  ldrsb r5, [r0, r1]
 *   0x0830f616  muls r1, r1, r1
 *   0x0830f618  lsls r5, r0, #1
 *   0x0830f61a  ldr r0, [pc, #0x148]
 *   0x0830f61c  strh r7, [r1, r5]
 *   0x0830f61e  strb r0, [r4, #8]
 *   0x0830f620  strb r5, [r4, #0x11]
 *   0x0830f622  ldrb r2, [r6, #5]
 *   0x0830f624  strh r0, [r0, r0]
 *   0x0830f626  ldr r7, [pc, #0x120]
 *   0x0830f628  movs r0, #0x53
 *   0x0830f62a  strb r0, [r2, #9]
 *   0x0830f62c  strb r5, [r4, #1]
 *   0x0830f62e  strb r1, [r4, #9]
 *   0x0830f630  lsls r5, r4, #1
 *   0x0830f632  ldr r0, [pc, #0x148]
 *   0x0830f634  strh r7, [r1, r5]
 *   0x0830f636  strh r7, [r3, r1]
 *   0x0830f638  strb r5, [r0, r1]
 *   0x0830f63a  ldr r2, [r2, r5]
 *   0x0830f63c  tst r0, r0
 *   0x0830f63e  ldrsh r4, [r2, r5]
 *   0x0830f640  ldr r0, [pc, #0x148]
 *   0x0830f642  lsls r7, r1, #1
 *   0x0830f644  adds r6, r0, r0
 *   0x0830f646  lsls r0, r0, #3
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
uint32_t fn_0830f55c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0830f55c;
L0830f55c:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = sh_lsl(r7, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 24)) = (uint8_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint32_t)r1;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 100));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = sh_lsl(r7, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r6) + (r2) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r7 = 0xB03090F6u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 24)) = (uint8_t)r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 68)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 100)) = (uint32_t)r7;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = sh_lsl(r7, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r6) + (r2) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r7 = 0x07192B95u;
    r6 = r8;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 80));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 116));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = sh_lsl(r7, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r5) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r9)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r5)) = (uint8_t)r6;
    r6 = 0xFFFFFFFFu;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 80));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100));
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 116));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 100)) = (uint32_t)r6;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = sh_lsl(r7, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r5) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r9)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + r5)) = (uint8_t)r6;
    r7 = r9;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1)) = (uint8_t)r7;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 100));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = sh_lsl(r7, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = 0xFFFFFFFFu;
    r7 = 0xFFFFFFFFu;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1)) = (uint8_t)r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 100)) = (uint32_t)r7;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    r0 = sh_lsl(r7, 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r7 = 0x77037D81u;
    r7 = 0x63A440F2u;
    r6 = r8;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + r1));
    r0 = r0 + r0;
    r5 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r0 + r1)));
    r1 = r1 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = sh_lsl(r0, 0x00000001u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = 0x6B315ECEu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r5)) = (uint16_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r5;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + r0)) = (uint16_t)r0;
    r7 = 0x77037D81u;
    r0 = 0x00000053u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 9)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r1;
    r5 = sh_lsl(r4, 0x00000001u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = 0x27D2604Bu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + r5)) = (uint16_t)r7;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + r1)) = (uint16_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint8_t)r5;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + r5));
    _res = (r0 & r0);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (uint32_t)(int32_t)(*(volatile int16_t *)(((uint8_t *)(uintptr_t)r2 + r5)));
    r0 = 0x769886BCu;
    r7 = sh_lsl(r1, 0x00000001u);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r0) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = sh_lsl(r0, 0x00000003u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    return r0;
}
