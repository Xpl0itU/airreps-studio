/*
 * func_08272bdc — S865 CM4 image, flash 0x08272BDC, 204 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08272bdc  push {r0, r1, r4, r5, r6, lr}
 *   0x08272bde  mov r3, r0
 *   0x08272be0  strd r1, r2, [sp]
 *   0x08272be4  mov r4, r1
 *   0x08272be6  mov r6, r0
 *   0x08272be8  mov r5, r2
 *   0x08272bea  ldr r1, [pc, #0xbc]
 *   0x08272bec  ldr r0, [pc, #0xbc]
 *   0x08272bee  movs r2, #3
 *   0x08272bf0  bl #0x81fc2e4
 *   0x08272bf4  cbnz r4, #0x8272c0a
 *   0x08272bf6  cbnz r5, #0x8272c28
 *   0x08272bf8  ldr r1, [pc, #0xb4]
 *   0x08272bfa  mov r2, r5
 *   0x08272bfc  ldr r0, [pc, #0xac]
 *   0x08272bfe  ldr r4, [pc, #0xb4]
 *   0x08272c00  bl #0x81fc310
 *   0x08272c04  mov r0, r4
 *   0x08272c06  add sp, #8
 *   0x08272c08  pop {r4, r5, r6, pc}
 *   0x08272c0a  ldrb r3, [r4, #2]
 *   0x08272c0c  lsls r2, r3, #0x1f
 *   0x08272c0e  bpl #0x8272c1a
 *   0x08272c10  ldr.w r2, [r4, #3]
 *   0x08272c14  cbnz r2, #0x8272c1a
 *   0x08272c16  ldr r1, [pc, #0xa0]
 *   0x08272c18  b #0x8272bfc
 *   0x08272c1a  lsls r3, r3, #0x1d
 *   0x08272c1c  bpl #0x8272c28
 *   0x08272c1e  ldr.w r2, [r4, #7]
 *   0x08272c22  cbnz r2, #0x8272c28
 *   0x08272c24  ldr r1, [pc, #0x94]
 *   0x08272c26  b #0x8272bfc
 *   0x08272c28  bl #0x82832d0
 *   0x08272c2c  ldr r3, [pc, #0x90]
 *   0x08272c2e  ldr.w r3, [r3, #0x128]
 *   0x08272c32  cbz r3, #0x8272c46
 *   0x08272c34  ldr r1, [pc, #0x8c]
 *   0x08272c36  ldr r0, [pc, #0x74]
 *   0x08272c38  ldr r4, [pc, #0x8c]
 *   0x08272c3a  movs r2, #0
 *   0x08272c3c  bl #0x81fc310
 *   0x08272c40  bl #0x82832ec
 *   0x08272c44  b #0x8272c04
 *   0x08272c46  cbz r5, #0x8272c4e
 *   0x08272c48  ldrb r3, [r5]
 *   0x08272c4a  orr.w r6, r6, r3, lsl #8
 *   0x08272c4e  cbnz r4, #0x8272c6a
 *   0x08272c50  cbnz r5, #0x8272c92
 *   0x08272c52  movs r3, #0
 *   0x08272c54  mov r2, r6
 *   0x08272c56  mvn r1, #0xef000000
 *   0x08272c5a  mov r0, r3
 *   0x08272c5c  bl #0x8272a9c
 *   0x08272c60  mov r4, r0
 *   0x08272c62  cbnz r0, #0x8272c7e
 *   0x08272c64  bl #0x82832ec
 *   0x08272c68  b #0x8272c04
 *   0x08272c6a  mov r2, r4
 *   0x08272c6c  ldr r1, [pc, #0x5c]
 *   0x08272c6e  movs r3, #0
 *   0x08272c70  movw r0, #0x2041
 *   0x08272c74  bl #0x82745ac
 *   0x08272c78  mov r4, r0
 *   0x08272c7a  cmp r0, #0
 *   0x08272c7c  beq #0x8272c50
 *   0x08272c7e  ldr r1, [pc, #0x50]
 *   0x08272c80  ldr r0, [pc, #0x28]
 *   0x08272c82  mov r3, r4
 *   0x08272c84  movs r2, #1
 *   0x08272c86  bl #0x81fc310
 *   0x08272c8a  ldr r0, [pc, #0x40]
 *   0x08272c8c  bl #0x8274398
 *   0x08272c90  b #0x8272c64
 *   0x08272c92  ldr r1, [pc, #0x38]
 *   0x08272c94  movs r3, #0
 *   0x08272c96  mov r2, r5
 *   0x08272c98  movw r0, #0x2042
 *   0x08272c9c  bl #0x82745ac
 *   0x08272ca0  mov r4, r0
 *   0x08272ca2  cmp r0, #0
 *   0x08272ca4  beq #0x8272c52
 *   0x08272ca6  b #0x8272c7e
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272a9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274398(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082745ac(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_08272bdc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08272bdc;
L08272bdc:
    *(uint32_t *)(_frame + 1000) = r0;
    *(uint32_t *)(_frame + 1004) = r1;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = r0;
    *(volatile uint32_t *)((_frame + 1000)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r2;
    r4 = r1;
    r6 = r0;
    r5 = r2;
    r1 = 0x060493E1u;
    r0 = 0x0830F803u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r4 != 0) goto L08272c0a;
L08272bf6:
    if (r5 != 0) goto L08272c28;
L08272bf8:
    r1 = 0x06049372u;
    r2 = r5;
L08272bfc:
    r0 = 0x0830F803u;
    r4 = 0x03FFFFF1u;
    r0 = ext_081fc310(r0, r1, r2, r3);
L08272c04:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08272c0a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08272c1a;
L08272c10:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    if (r2 != 0) goto L08272c1a;
L08272c16:
    r1 = 0x0604930Fu;
    goto L08272bfc;
L08272c1a:
    r3 = sh_lsl(r3, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08272c28;
L08272c1e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 7));
    if (r2 != 0) goto L08272c28;
L08272c24:
    r1 = 0x060492A9u;
    goto L08272bfc;
L08272c28:
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = 0x14241518u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 296));
    if (r3 == 0) goto L08272c46;
L08272c34:
    r1 = 0x0604924Au;
    r0 = 0x0830F803u;
    r4 = 0x03FFFFF4u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08272c04;
L08272c46:
    if (r5 == 0) goto L08272c4e;
L08272c48:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r6 = (r6 | sh_lsl(r3, 8u));
L08272c4e:
    if (r4 != 0) goto L08272c6a;
L08272c50:
    if (r5 != 0) goto L08272c92;
L08272c52:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
    r1 = ~0xEF000000u;
    r0 = r3;
    r0 = ext_08272a9c(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L08272c7e;
L08272c64:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08272c04;
L08272c6a:
    r2 = r4;
    r1 = 0x14241640u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x2041u;
    r0 = ext_082745ac(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272c50;
L08272c7e:
    r1 = 0x060491F2u;
    r0 = 0x0830F803u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = 0x14241640u;
    r0 = ext_08274398(r0, r1, r2, r3);
    goto L08272c64;
L08272c92:
    r1 = 0x14241640u;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5;
    r0 = 0x2042u;
    r0 = ext_082745ac(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272c52;
L08272ca6:
    goto L08272c7e;
    return r0;
}
