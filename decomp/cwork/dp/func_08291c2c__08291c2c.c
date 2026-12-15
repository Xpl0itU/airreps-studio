/*
 * func_08291c2c — S865 CM4 image, flash 0x08291C2C, 88 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08291c2c  push {r4, lr}
 *   0x08291c2e  mov r4, r0
 *   0x08291c30  bl #0x82832d0
 *   0x08291c34  cbnz r4, #0x8291c3e
 *   0x08291c36  bl #0x82832ec
 *   0x08291c3a  ldr r0, [pc, #0x48]
 *   0x08291c3c  pop {r4, pc}
 *   0x08291c3e  ldrb.w r3, [r4, #0x40]
 *   0x08291c42  and r2, r3, #7
 *   0x08291c46  cmp r2, #2
 *   0x08291c48  beq #0x8291c52
 *   0x08291c4a  bl #0x82832ec
 *   0x08291c4e  ldr r0, [pc, #0x38]
 *   0x08291c50  b #0x8291c3c
 *   0x08291c52  ldr r2, [pc, #0x38]
 *   0x08291c54  ldr r2, [r2]
 *   0x08291c56  ldrb r2, [r2, #8]
 *   0x08291c58  lsls r2, r2, #0x1f
 *   0x08291c5a  bpl #0x8291c80
 *   0x08291c5c  ldrb.w r2, [r4, #0xa4]
 *   0x08291c60  and r2, r2, #7
 *   0x08291c64  cmp r2, #2
 *   0x08291c66  bne #0x8291c80
 *   0x08291c68  orr r3, r3, #0x40
 *   0x08291c6c  strb.w r3, [r4, #0x40]
 *   0x08291c70  add.w r0, r4, #0x48
 *   0x08291c74  bl #0x8279f7c
 *   0x08291c78  bl #0x82832ec
 *   0x08291c7c  movs r0, #0
 *   0x08291c7e  b #0x8291c3c
 *   0x08291c80  mov r0, r4
 *   0x08291c82  b #0x8291c74
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08279f7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08291c2c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08291c2c;
L08291c2c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    if (r4 != 0) goto L08291c3e;
L08291c36:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x38000001u;
L08291c3c:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L08291c3e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64));
    r2 = (r3 & 0x00000007u);
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08291c52;
L08291c4a:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
    goto L08291c3c;
L08291c52:
    r2 = 0x142087A0u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r2 = sh_lsl(r2, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08291c80;
L08291c5c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 164));
    r2 = (r2 & 0x00000007u);
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08291c80;
L08291c68:
    r3 = (r3 | 0x00000040u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint8_t)r3;
    r0 = r4 + 0x00000048u;
L08291c74:
    r0 = ext_08279f7c(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08291c3c;
L08291c80:
    r0 = r4;
    goto L08291c74;
    return r0;
}
