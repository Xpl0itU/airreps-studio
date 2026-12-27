/*
 * fn_0834f8c2 — S865 CM4 image, flash 0x0834F8C2, 410 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x0834f8c2  lsls r1, r3, #0x1d
 *   0x0834f8c4  bpl #0x834f8d4
 *   0x0834f8c6  ldr r3, [pc, #0x1c4]
 *   0x0834f8c8  strb r2, [r3, #0xf]
 *   0x0834f8ca  ldrb.w r3, [r0, #0xf7]
 *   0x0834f8ce  cbnz r3, #0x834f8d4
 *   0x0834f8d0  strb.w r2, [r0, #0xf7]
 *   0x0834f8d4  tst.w fp, #8
 *   0x0834f8d8  beq #0x834f8e0
 *   0x0834f8da  movs r0, #2
 *   0x0834f8dc  bl #0x8364a60
 *   0x0834f8e0  bl #0x835ec28
 *   0x0834f8e4  movs r0, #0
 *   0x0834f8e6  b #0x834fa56
 *   0x0834fa56  add sp, #0x14
 *   0x0834fa58  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0835ec28(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364a60(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_0834f8c2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0834f8c2;
L0834f8c2:
    r1 = sh_lsl(r3, 0x0000001Du);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0834f8d4;
L0834f8c6:
    r3 = 0x14245CB0u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 15)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 247));
    if (r3 != 0) goto L0834f8d4;
L0834f8d0:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 247)) = (uint8_t)r2;
L0834f8d4:
    _res = (r11 & 0x00000008u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0834f8e0;
L0834f8da:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08364a60(r0, r1, r2, r3);
L0834f8e0:
    r0 = ext_0835ec28(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0834fa56;
L0834fa56:
    r4 = *(uint32_t *)(_frame + 1044);
    r5 = *(uint32_t *)(_frame + 1048);
    r6 = *(uint32_t *)(_frame + 1052);
    r7 = *(uint32_t *)(_frame + 1056);
    r8 = *(uint32_t *)(_frame + 1060);
    r9 = *(uint32_t *)(_frame + 1064);
    r10 = *(uint32_t *)(_frame + 1068);
    r11 = *(uint32_t *)(_frame + 1072);
    return r0;
    return r0;
}
