/*
 * fn_081cad98 — S865 CM4 image, flash 0x081CAD98, 160 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081cad98  cbnz r3, #0x81cadba
 *   0x081cad9a  cbnz r2, #0x81cadba
 *   0x081cad9c  cmp r1, #0
 *   0x081cad9e  ittt lt
 *   0x081cada0  movs r0, #0
 *   0x081cada2  mov.w r1, #-0x80000000
 *   0x081cada6  b #0x81cadb6
 *   0x081cadb6  b.w #0x81cb16c
 *   0x081cadba  sub.w ip, sp, #8
 *   0x081cadbe  strd ip, lr, [sp, #-0x10]!
 *   0x081cadc2  cmp r1, #0
 *   0x081cadc4  blt #0x81cadda
 *   0x081cadc6  cmp r3, #0
 *   0x081cadc8  blt #0x81cae00
 *   0x081cadca  bl #0x81caea8
 *   0x081cadce  ldr.w lr, [sp, #4]
 *   0x081cadd2  ldrd r2, r3, [sp, #8]
 *   0x081cadd6  add sp, #0x10
 *   0x081cadd8  bx lr
 *   0x081cadda  rsbs r0, r0, #0
 *   0x081caddc  sbc.w r1, r1, r1, lsl #1
 *   0x081cade0  cmp r3, #0
 *   0x081cade2  blt #0x81cae1c
 *   0x081cade4  bl #0x81caea8
 *   0x081cade8  ldr.w lr, [sp, #4]
 *   0x081cadec  ldrd r2, r3, [sp, #8]
 *   0x081cadf0  add sp, #0x10
 *   0x081cadf2  rsbs r0, r0, #0
 *   0x081cadf4  sbc.w r1, r1, r1, lsl #1
 *   0x081cadf8  rsbs r2, r2, #0
 *   0x081cadfa  sbc.w r3, r3, r3, lsl #1
 *   0x081cadfe  bx lr
 *   0x081cae00  rsbs r2, r2, #0
 *   0x081cae02  sbc.w r3, r3, r3, lsl #1
 *   0x081cae06  bl #0x81caea8
 *   0x081cae0a  ldr.w lr, [sp, #4]
 *   0x081cae0e  ldrd r2, r3, [sp, #8]
 *   0x081cae12  add sp, #0x10
 *   0x081cae14  rsbs r0, r0, #0
 *   0x081cae16  sbc.w r1, r1, r1, lsl #1
 *   0x081cae1a  bx lr
 *   0x081cae1c  rsbs r2, r2, #0
 *   0x081cae1e  sbc.w r3, r3, r3, lsl #1
 *   0x081cae22  bl #0x81caea8
 *   0x081cae26  ldr.w lr, [sp, #4]
 *   0x081cae2a  ldrd r2, r3, [sp, #8]
 *   0x081cae2e  add sp, #0x10
 *   0x081cae30  rsbs r2, r2, #0
 *   0x081cae32  sbc.w r3, r3, r3, lsl #1
 *   0x081cae36  bx lr
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081caea8(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_081cad98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cad98;
L081cad98:
    if (r3 != 0) goto L081cadba;
L081cad9a:
    if (r2 != 0) goto L081cadba;
L081cad9c:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((fN != fV)) {
        r0 = 0x00000000u;
    }
    if ((fN != fV)) {
        r1 = 0x80000000u;
    }
    if ((fN != fV)) goto L081cadb6;
L081cadb6:
    return r0;
L081cadba:
    r12 = (uint32_t)(uintptr_t)(_frame + 1024) - 0x00000008u;
    *(volatile uint32_t *)((_frame + 1008)) = r12;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1008)) + 4) = lr_;
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081cadda;
L081cadc6:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081cae00;
L081cadca:
    r0 = ext_081caea8(r0, r1, r2, r3);
    lr_ = *(volatile uint32_t *)((_frame + 1012));
    r2 = *(volatile uint32_t *)((_frame + 1016));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 1016)) + 4);
    return r0;
L081cadda:
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r1) - (sh_lsl(r1, 1u)) - (1 - fC);
      _res = (uint32_t)_d; }
    r1 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L081cae1c;
L081cade4:
    r0 = ext_081caea8(r0, r1, r2, r3);
    lr_ = *(volatile uint32_t *)((_frame + 1012));
    r2 = *(volatile uint32_t *)((_frame + 1016));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 1016)) + 4);
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r1) - (sh_lsl(r1, 1u)) - (1 - fC);
      _res = (uint32_t)_d; }
    r1 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r3) - (sh_lsl(r3, 1u)) - (1 - fC);
      _res = (uint32_t)_d; }
    r3 = _res;
    return r0;
L081cae00:
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r3) - (sh_lsl(r3, 1u)) - (1 - fC);
      _res = (uint32_t)_d; }
    r3 = _res;
    r0 = ext_081caea8(r0, r1, r2, r3);
    lr_ = *(volatile uint32_t *)((_frame + 1012));
    r2 = *(volatile uint32_t *)((_frame + 1016));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 1016)) + 4);
    { int64_t _d = (int64_t)(0x00000000u) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r0)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r1) - (sh_lsl(r1, 1u)) - (1 - fC);
      _res = (uint32_t)_d; }
    r1 = _res;
    return r0;
L081cae1c:
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r3) - (sh_lsl(r3, 1u)) - (1 - fC);
      _res = (uint32_t)_d; }
    r3 = _res;
    r0 = ext_081caea8(r0, r1, r2, r3);
    lr_ = *(volatile uint32_t *)((_frame + 1012));
    r2 = *(volatile uint32_t *)((_frame + 1016));
    r3 = *(volatile uint32_t *)((uint8_t *)((_frame + 1016)) + 4);
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r3) - (sh_lsl(r3, 1u)) - (1 - fC);
      _res = (uint32_t)_d; }
    r3 = _res;
    return r0;
    return r0;
}
