/*
 * func_08202230 — S865 CM4 image, flash 0x08202230, 104 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08202230  push {r0, r1, r2, r4, r5, lr}
 *   0x08202232  ldr r5, [pc, #0x64]
 *   0x08202234  ldr r1, [pc, #0x64]
 *   0x08202236  ldrb r3, [r5]
 *   0x08202238  ldr r0, [pc, #0x64]
 *   0x0820223a  movs r2, #1
 *   0x0820223c  bl #0x8309260
 *   0x08202240  ldrb r3, [r5]
 *   0x08202242  lsls r3, r3, #0x1f
 *   0x08202244  bpl #0x8202294
 *   0x08202246  ldr r0, [pc, #0x5c]
 *   0x08202248  bl #0x82011a4
 *   0x0820224c  ldr r0, [pc, #0x58]
 *   0x0820224e  bl #0x82011a4
 *   0x08202252  ldrb r4, [r5]
 *   0x08202254  ands r4, r4, #4
 *   0x08202258  beq #0x8202264
 *   0x0820225a  bl #0x82772a8
 *   0x0820225e  movs r0, #0
 *   0x08202260  add sp, #0xc
 *   0x08202262  pop {r4, r5, pc}
 *   0x08202264  ldr r3, [pc, #0x44]
 *   0x08202266  str r3, [sp, #4]
 *   0x08202268  mov r1, r4
 *   0x0820226a  mov r0, r4
 *   0x0820226c  bl #0x81ff084
 *   0x08202270  movs r1, #1
 *   0x08202272  add r0, sp, #4
 *   0x08202274  bl #0x82779e0
 *   0x08202278  movs r3, #0x10
 *   0x0820227a  strb r3, [r5]
 *   0x0820227c  bl #0x8221df8
 *   0x08202280  ldr r1, [pc, #0x2c]
 *   0x08202282  mov r0, r4
 *   0x08202284  bl #0x81fd4e8
 *   0x08202288  ldr r1, [pc, #0x28]
 *   0x0820228a  mov r2, r4
 *   0x0820228c  movs r0, #2
 *   0x0820228e  bl #0x821ffc4
 *   0x08202292  b #0x820225e
 *   0x08202294  ldr r0, [pc, #0x20]
 *   0x08202296  b #0x8202260
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd4e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff084(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082011a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821ffc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221df8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082772a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082779e0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_08202230(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08202230;
L08202230:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r2;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14231FC8u;
    r1 = 0x06061AA9u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r0 = 0x08338C50u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08202294;
L08202246:
    r0 = 0x8801000Au;
    r0 = ext_082011a4(r0, r1, r2, r3);
    r0 = 0x8801000Bu;
    r0 = ext_082011a4(r0, r1, r2, r3);
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r4 = (r4 & 0x00000004u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08202264;
L0820225a:
    r0 = ext_082772a8(r0, r1, r2, r3);
L0820225e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08202260:
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08202264:
    r3 = 0x009E8B33u;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r1 = r4;
    r0 = r4;
    r0 = ext_081ff084(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r0 = ext_082779e0(r0, r1, r2, r3);
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r0 = ext_08221df8(r0, r1, r2, r3);
    r1 = 0x082022BDu;
    r0 = r4;
    r0 = ext_081fd4e8(r0, r1, r2, r3);
    r1 = 0x082020B5u;
    r2 = r4;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821ffc4(r0, r1, r2, r3);
    goto L0820225e;
L08202294:
    r0 = 0xF820000Au;
    goto L08202260;
    return r0;
}
