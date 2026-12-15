/*
 * func_08271a3c — S865 CM4 image, flash 0x08271A3C, 168 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08271a3c  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x08271a3e  mov r5, r0
 *   0x08271a40  mov r4, r1
 *   0x08271a42  cbnz r1, #0x8271a54
 *   0x08271a44  ldr r2, [pc, #0x9c]
 *   0x08271a46  movw r3, #0x399
 *   0x08271a4a  add.w r1, r2, #0x49
 *   0x08271a4e  mov r0, r4
 *   0x08271a50  bl #0x81fc7fc
 *   0x08271a54  ldr r6, [pc, #0x90]
 *   0x08271a56  ldrb.w r2, [r6, #0x12e]
 *   0x08271a5a  cmp r2, #1
 *   0x08271a5c  bne #0x8271a76
 *   0x08271a5e  ldrb r3, [r4, #2]
 *   0x08271a60  lsls r3, r3, #0x1c
 *   0x08271a62  bmi #0x8271a76
 *   0x08271a64  ldrb r0, [r4, #1]
 *   0x08271a66  cbnz r0, #0x8271a76
 *   0x08271a68  ldr r2, [pc, #0x80]
 *   0x08271a6a  movw r3, #0x39a
 *   0x08271a6e  add.w r1, r2, #0x49
 *   0x08271a72  bl #0x81fc7fc
 *   0x08271a76  bl #0x82832d0
 *   0x08271a7a  movs r2, #1
 *   0x08271a7c  ldr r1, [pc, #0x70]
 *   0x08271a7e  ldr r0, [pc, #0x74]
 *   0x08271a80  mov r3, r5
 *   0x08271a82  bl #0x81fc2e4
 *   0x08271a86  ldr r2, [r6, #0x34]
 *   0x08271a88  cbz r2, #0x8271aa0
 *   0x08271a8a  ldr r1, [pc, #0x6c]
 *   0x08271a8c  ldr r0, [pc, #0x64]
 *   0x08271a8e  movs r2, #0
 *   0x08271a90  bl #0x81fc310
 *   0x08271a94  bl #0x82832ec
 *   0x08271a98  ldr r4, [pc, #0x60]
 *   0x08271a9a  mov r0, r4
 *   0x08271a9c  add sp, #0x10
 *   0x08271a9e  pop {r4, r5, r6, pc}
 *   0x08271aa0  mov r1, r2
 *   0x08271aa2  mov r0, r5
 *   0x08271aa4  str r2, [sp, #4]
 *   0x08271aa6  bl #0x8281984
 *   0x08271aaa  ldr r2, [sp, #4]
 *   0x08271aac  mov r5, r0
 *   0x08271aae  cmp r0, #0
 *   0x08271ab0  beq #0x8271a94
 *   0x08271ab2  ldrb r3, [r0, #0x18]
 *   0x08271ab4  cmp r3, #1
 *   0x08271ab6  bne #0x8271adc
 *   0x08271ab8  ldr r1, [pc, #0x44]
 *   0x08271aba  ldr r0, [pc, #0x38]
 *   0x08271abc  bl #0x81fc2e4
 *   0x08271ac0  movs r3, #0xb
 *   0x08271ac2  strb.w r3, [sp, #0xc]
 *   0x08271ac6  add r1, sp, #0xc
 *   0x08271ac8  ldrb r3, [r4, #2]
 *   0x08271aca  strb.w r3, [sp, #0xd]
 *   0x08271ace  mov r0, r5
 *   0x08271ad0  bl #0x8281430
 *   0x08271ad4  mov r4, r0
 *   0x08271ad6  bl #0x82832ec
 *   0x08271ada  b #0x8271a9a
 *   0x08271adc  mov r1, r2
 *   0x08271ade  bl #0x82814d8
 *   0x08271ae2  b #0x8271ad4
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281430(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082814d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281984(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_08271a3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08271a3c;
L08271a3c:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r4 = r1;
    if (r1 != 0) goto L08271a54;
L08271a44:
    r2 = 0x060D5E8Du;
    r3 = 0x0399u;
    r1 = r2 + 0x00000049u;
    r0 = r4;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08271a54:
    r6 = 0x14241518u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 302));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08271a76;
L08271a5e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r3 = sh_lsl(r3, 0x0000001Cu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08271a76;
L08271a64:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    if (r0 != 0) goto L08271a76;
L08271a68:
    r2 = 0x060D5EE5u;
    r3 = 0x039Au;
    r1 = r2 + 0x00000049u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08271a76:
    r0 = ext_082832d0(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0604A787u;
    r0 = 0x0830F803u;
    r3 = r5;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 52));
    if (r2 == 0) goto L08271aa0;
L08271a8a:
    r1 = 0x0604A736u;
    r0 = 0x0830F803u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L08271a94:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFF1u;
L08271a9a:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08271aa0:
    r1 = r2;
    r0 = r5;
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r2;
    r0 = ext_08281984(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 996));
    r5 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08271a94;
L08271ab2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08271adc;
L08271ab8:
    r1 = 0x0604A6E6u;
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1004)) = (uint8_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Cu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint8_t *)((_frame + 1005)) = (uint8_t)r3;
    r0 = r5;
    r0 = ext_08281430(r0, r1, r2, r3);
L08271ad4:
    r4 = r0;
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08271a9a;
L08271adc:
    r1 = r2;
    r0 = ext_082814d8(r0, r1, r2, r3);
    goto L08271ad4;
    return r0;
}
