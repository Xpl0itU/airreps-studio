/*
 * func_081fae08 — S865 CM4 image, flash 0x081FAE08, 102 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fae08  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x081fae0a  ldr r4, [pc, #0x64]
 *   0x081fae0c  bl #0x82832d0
 *   0x081fae10  add r0, sp, #0xc
 *   0x081fae12  bl #0x81fc7c0
 *   0x081fae16  ldr r5, [r4, #0xc]
 *   0x081fae18  ldr r0, [sp, #0xc]
 *   0x081fae1a  movs r6, #0
 *   0x081fae1c  str r6, [r4, #0xc]
 *   0x081fae1e  bl #0x81fc7c4
 *   0x081fae22  lsls r1, r5, #0x1f
 *   0x081fae24  bpl #0x81fae40
 *   0x081fae26  mov r2, r6
 *   0x081fae28  ldr r1, [pc, #0x48]
 *   0x081fae2a  ldr r0, [pc, #0x4c]
 *   0x081fae2c  bl #0x8309260
 *   0x081fae30  bl #0x81fa390
 *   0x081fae34  ldr r2, [pc, #0x44]
 *   0x081fae36  cmp r0, r2
 *   0x081fae38  beq #0x81fae40
 *   0x081fae3a  cbz r0, #0x81fae40
 *   0x081fae3c  bl #0x81fa404
 *   0x081fae40  lsls r2, r5, #0x1e
 *   0x081fae42  bpl #0x81fae5a
 *   0x081fae44  ldr r3, [r4, #0x20]
 *   0x081fae46  ldr r0, [pc, #0x30]
 *   0x081fae48  str r3, [sp]
 *   0x081fae4a  ldr r1, [pc, #0x34]
 *   0x081fae4c  ldr r3, [r4, #0x1c]
 *   0x081fae4e  movs r2, #2
 *   0x081fae50  bl #0x8309260
 *   0x081fae54  ldr r0, [pc, #0x2c]
 *   0x081fae56  bl #0x81fa404
 *   0x081fae5a  lsls r3, r5, #0x1d
 *   0x081fae5c  bpl #0x81fae64
 *   0x081fae5e  movs r0, #0
 *   0x081fae60  bl #0x81fa448
 *   0x081fae64  bl #0x82832ec
 *   0x081fae68  movs r0, #0
 *   0x081fae6a  add sp, #0x10
 *   0x081fae6c  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa390(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa404(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa448(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_081fae08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fae08;
L081fae08:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x142318B0u;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r0 = ext_081fc7c0(r0, r1, r2, r3);
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint32_t *)((_frame + 1004));
    r6 = 0x00000000u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint32_t)r6;
    r0 = ext_081fc7c4(r0, r1, r2, r3);
    r1 = sh_lsl(r5, 0x0000001Fu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081fae40;
L081fae26:
    r2 = r6;
    r1 = 0x060279E1u;
    r0 = 0x08338D4Cu;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_081fa390(r0, r1, r2, r3);
    r2 = 0x03FFFFFAu;
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fae40;
L081fae3a:
    if (r0 == 0) goto L081fae40;
L081fae3c:
    r0 = ext_081fa404(r0, r1, r2, r3);
L081fae40:
    r2 = sh_lsl(r5, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081fae5a;
L081fae44:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    r0 = 0x08338D4Cu;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = 0x06027A13u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = 0x03FFFFF3u;
    r0 = ext_081fa404(r0, r1, r2, r3);
L081fae5a:
    r3 = sh_lsl(r5, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081fae64;
L081fae5e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fa448(r0, r1, r2, r3);
L081fae64:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
