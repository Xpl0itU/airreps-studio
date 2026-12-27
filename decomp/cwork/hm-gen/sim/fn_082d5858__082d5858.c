/*
 * fn_082d5858 — S865 CM4 image, flash 0x082D5858, 102 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082d5858  push {r3, r4, r5, r6, r7, lr}
 *   0x082d585a  ldr r6, [pc, #0x64]
 *   0x082d585c  bl #0x82d5814
 *   0x082d5860  add.w r3, r6, #0x1040
 *   0x082d5864  ldr r1, [pc, #0x5c]
 *   0x082d5866  ldr.w r2, [r3, #0xb]
 *   0x082d586a  umull r0, r1, r0, r1
 *   0x082d586e  asrs r3, r2, #0x1f
 *   0x082d5870  bl #0x81cae38
 *   0x082d5874  movw r3, #0x1084
 *   0x082d5878  ldr r2, [r6, r3]
 *   0x082d587a  movw r3, #0x271
 *   0x082d587e  umull r2, r3, r2, r3
 *   0x082d5882  lsrs r4, r3, #0x1f
 *   0x082d5884  adds r2, r2, r4
 *   0x082d5886  adc r3, r3, #0
 *   0x082d588a  lsrs r4, r2, #1
 *   0x082d588c  orr.w r4, r4, r3, lsl #31
 *   0x082d5890  asrs r5, r3, #1
 *   0x082d5892  add.w r3, r6, #0x1040
 *   0x082d5896  adds r3, #7
 *   0x082d5898  adds r4, r4, r0
 *   0x082d589a  ldr r3, [r3]
 *   0x082d589c  adc.w r5, r1, r5
 *   0x082d58a0  asrs r7, r3, #0x1f
 *   0x082d58a2  muls r1, r3, r1
 *   0x082d58a4  mla r2, r0, r7, r1
 *   0x082d58a8  umull r0, r1, r3, r0
 *   0x082d58ac  add r1, r2
 *   0x082d58ae  movs r3, #0
 *   0x082d58b0  ldr r2, [pc, #0x10]
 *   0x082d58b2  bl #0x81cad98
 *   0x082d58b6  adds r0, r4, r0
 *   0x082d58b8  adc.w r1, r5, r1
 *   0x082d58bc  pop {r3, r4, r5, r6, r7, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cad98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cae38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5814(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082d5858(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d5858;
L082d5858:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x04025B98u;
    r0 = ext_082d5814(r0, r1, r2, r3);
    r3 = r6 + 0x00001040u;
    r1 = 0x000F4240u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    { uint64_t _p = (uint64_t)r0 * (uint64_t)r1; r0 = (uint32_t)_p; r1 = (uint32_t)(_p >> 32); }
    r3 = sh_asr(r2, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = ext_081cae38(r0, r1, r2, r3);
    r3 = 0x1084u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + r3));
    r3 = 0x0271u;
    { uint64_t _p = (uint64_t)r2 * (uint64_t)r3; r2 = (uint32_t)_p; r3 = (uint32_t)(_p >> 32); }
    r4 = sh_lsr(r3, 0x0000001Fu);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r2) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { uint64_t _s = (uint64_t)(r3) + (0x00000000u) + fC;
      _res = (uint32_t)_s; }
    r3 = _res;
    r4 = sh_lsr(r2, 0x00000001u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = (r4 | sh_lsl(r3, 31u));
    r5 = sh_asr(r3, 0x00000001u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r6 + 0x00001040u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000007u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000007u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r4) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { uint64_t _s = (uint64_t)(r1) + (r5) + fC;
      _res = (uint32_t)_s; }
    r5 = _res;
    r7 = sh_asr(r3, 0x0000001Fu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r3 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r0 * r7 + r1;
    { uint64_t _p = (uint64_t)r3 * (uint64_t)r0; r0 = (uint32_t)_p; r1 = (uint32_t)(_p >> 32); }
    r1 = r1 + r2;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x000F4240u;
    r0 = ext_081cad98(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r4) + (r0);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { uint64_t _s = (uint64_t)(r5) + (r1) + fC;
      _res = (uint32_t)_s; }
    r1 = _res;
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
