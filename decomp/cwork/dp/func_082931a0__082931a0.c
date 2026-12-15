/*
 * func_082931a0 — S865 CM4 image, flash 0x082931A0, 150 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082931a0  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, lr}
 *   0x082931a4  mov r6, r0
 *   0x082931a6  mov r7, r1
 *   0x082931a8  bl #0x82832d0
 *   0x082931ac  ldr r1, [pc, #0x88]
 *   0x082931ae  ldr r0, [pc, #0x8c]
 *   0x082931b0  str r7, [sp]
 *   0x082931b2  mov r3, r6
 *   0x082931b4  movs r2, #2
 *   0x082931b6  bl #0x81fc2e4
 *   0x082931ba  add.w r1, sp, #0xf
 *   0x082931be  mov r0, r6
 *   0x082931c0  bl #0x82929fc
 *   0x082931c4  mov r4, r0
 *   0x082931c6  cbz r0, #0x82931ce
 *   0x082931c8  bl #0x82832ec
 *   0x082931cc  b #0x82931e6
 *   0x082931ce  movs r0, #0xe
 *   0x082931d0  bl #0x827bcec
 *   0x082931d4  mov r5, r0
 *   0x082931d6  add.w r8, r0, #3
 *   0x082931da  bl #0x827bd10
 *   0x082931de  cbnz r0, #0x82931ee
 *   0x082931e0  bl #0x82832ec
 *   0x082931e4  ldr r4, [pc, #0x58]
 *   0x082931e6  mov r0, r4
 *   0x082931e8  add sp, #0x10
 *   0x082931ea  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082931ee  movs r1, #0x50
 *   0x082931f0  mov r0, r6
 *   0x082931f2  bl #0x82929c4
 *   0x082931f6  mov r0, r8
 *   0x082931f8  bl #0x82929a4
 *   0x082931fc  movs r3, #0x50
 *   0x082931fe  strb r3, [r5, #9]
 *   0x08293200  movs r3, #1
 *   0x08293202  strb r3, [r5, #0xc]
 *   0x08293204  ldrsb.w r3, [sp, #0xf]
 *   0x08293208  strb r4, [r5, #3]
 *   0x0829320a  mov r0, r5
 *   0x0829320c  lsls r3, r3, #4
 *   0x0829320e  strb r4, [r5, #0xb]
 *   0x08293210  ldr r1, [pc, #0x30]
 *   0x08293212  strb r7, [r5, #0xd]
 *   0x08293214  movs r2, #2
 *   0x08293216  strb r3, [r0], #1
 *   0x0829321a  bl #0x8281b58
 *   0x0829321e  movs r2, #0xb
 *   0x08293220  mov r1, r8
 *   0x08293222  mov r0, r8
 *   0x08293224  bl #0x8309de0
 *   0x08293228  movs r2, #0xe
 *   0x0829322a  mov r1, r5
 *   0x0829322c  mov r0, r6
 *   0x0829322e  bl #0x82914c4
 *   0x08293232  mov r4, r0
 *   0x08293234  b #0x82931c8
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827bcec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827bd10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281b58(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082914c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082929a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082929c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082929fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082931a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082931a0;
L082931a0:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r7 = r1;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r1 = 0x060331DFu;
    r0 = 0x0830F7E3u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r7;
    r3 = r6;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Fu;
    r0 = r6;
    r0 = ext_082929fc(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082931ce;
L082931c8:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L082931e6;
L082931ce:
    r0 = 0x0000000Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827bcec(r0, r1, r2, r3);
    r5 = r0;
    r8 = r0 + 0x00000003u;
    r0 = ext_0827bd10(r0, r1, r2, r3);
    if (r0 != 0) goto L082931ee;
L082931e0:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r4 = 0x03FFFFF2u;
L082931e6:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082931ee:
    r1 = 0x00000050u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082929c4(r0, r1, r2, r3);
    r0 = r8;
    r0 = ext_082929a4(r0, r1, r2, r3);
    r3 = 0x00000050u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 12)) = (uint8_t)r3;
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)((_frame + 999)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 3)) = (uint8_t)r4;
    r0 = r5;
    r3 = sh_lsl(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11)) = (uint8_t)r4;
    r1 = 0x0832E1B9u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 13)) = (uint8_t)r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r0 += 1;
    r0 = ext_08281b58(r0, r1, r2, r3);
    r2 = 0x0000000Bu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r8;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082914c4(r0, r1, r2, r3);
    r4 = r0;
    goto L082931c8;
    return r0;
}
