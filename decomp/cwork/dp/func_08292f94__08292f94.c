/*
 * func_08292f94 — S865 CM4 image, flash 0x08292F94, 172 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08292f94  push.w {r4, r5, r6, r7, r8, lr}
 *   0x08292f98  sub sp, #0x18
 *   0x08292f9a  mov r6, r0
 *   0x08292f9c  mov r7, r1
 *   0x08292f9e  str r2, [sp, #0xc]
 *   0x08292fa0  bl #0x82832d0
 *   0x08292fa4  ldr r3, [sp, #0xc]
 *   0x08292fa6  ldr r1, [pc, #0x98]
 *   0x08292fa8  ldr r0, [pc, #0x98]
 *   0x08292faa  strd r7, r3, [sp]
 *   0x08292fae  movs r2, #3
 *   0x08292fb0  mov r3, r6
 *   0x08292fb2  bl #0x81fc2e4
 *   0x08292fb6  add.w r1, sp, #0x17
 *   0x08292fba  mov r0, r6
 *   0x08292fbc  bl #0x82929fc
 *   0x08292fc0  mov r5, r0
 *   0x08292fc2  cbz r0, #0x8292fca
 *   0x08292fc4  bl #0x82832ec
 *   0x08292fc8  b #0x8292fe2
 *   0x08292fca  movs r0, #0x12
 *   0x08292fcc  bl #0x827bcec
 *   0x08292fd0  mov r4, r0
 *   0x08292fd2  add.w r8, r0, #3
 *   0x08292fd6  bl #0x827bd10
 *   0x08292fda  cbnz r0, #0x8292fea
 *   0x08292fdc  bl #0x82832ec
 *   0x08292fe0  ldr r5, [pc, #0x64]
 *   0x08292fe2  mov r0, r5
 *   0x08292fe4  add sp, #0x18
 *   0x08292fe6  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x08292fea  movs r1, #0x31
 *   0x08292fec  mov r0, r6
 *   0x08292fee  bl #0x82929c4
 *   0x08292ff2  mov r0, r8
 *   0x08292ff4  bl #0x82929a4
 *   0x08292ff8  movs r3, #3
 *   0x08292ffa  strb r3, [r4, #3]
 *   0x08292ffc  movs r3, #0x31
 *   0x08292ffe  strb r3, [r4, #9]
 *   0x08293000  movs r3, #5
 *   0x08293002  strb r5, [r4, #0xb]
 *   0x08293004  strb r3, [r4, #0xc]
 *   0x08293006  movs r2, #4
 *   0x08293008  add r1, sp, #0xc
 *   0x0829300a  strb r7, [r4, #0xd]
 *   0x0829300c  add.w r0, r4, #0xe
 *   0x08293010  bl #0x8281b58
 *   0x08293014  ldrsb.w r3, [sp, #0x17]
 *   0x08293018  ldr r1, [pc, #0x30]
 *   0x0829301a  mov r0, r4
 *   0x0829301c  lsls r3, r3, #4
 *   0x0829301e  strb r3, [r0], #1
 *   0x08293022  movs r2, #2
 *   0x08293024  bl #0x8281b58
 *   0x08293028  movs r2, #0xf
 *   0x0829302a  mov r1, r8
 *   0x0829302c  mov r0, r8
 *   0x0829302e  bl #0x8309de0
 *   0x08293032  movs r2, #0x12
 *   0x08293034  mov r1, r4
 *   0x08293036  mov r0, r6
 *   0x08293038  bl #0x82914c4
 *   0x0829303c  mov r5, r0
 *   0x0829303e  b #0x8292fc4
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
uint32_t func_08292f94(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08292f94;
L08292f94:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r7 = r1;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r2;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 988));
    r1 = 0x060332D1u;
    r0 = 0x0830F7E3u;
    *(volatile uint32_t *)((_frame + 976)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r6;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000017u;
    r0 = r6;
    r0 = ext_082929fc(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08292fca;
L08292fc4:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08292fe2;
L08292fca:
    r0 = 0x00000012u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827bcec(r0, r1, r2, r3);
    r4 = r0;
    r8 = r0 + 0x00000003u;
    r0 = ext_0827bd10(r0, r1, r2, r3);
    if (r0 != 0) goto L08292fea;
L08292fdc:
    r0 = ext_082832ec(r0, r1, r2, r3);
    r5 = 0x03FFFFF2u;
L08292fe2:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08292fea:
    r1 = 0x00000031u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082929c4(r0, r1, r2, r3);
    r0 = r8;
    r0 = ext_082929a4(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    r3 = 0x00000031u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r3;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x0000000Cu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r7;
    r0 = r4 + 0x0000000Eu;
    r0 = ext_08281b58(r0, r1, r2, r3);
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)((_frame + 999)));
    r1 = 0x0832E1B9u;
    r0 = r4;
    r3 = sh_lsl(r3, 0x00000004u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0)) = (uint8_t)r3;
    r0 += 1;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281b58(r0, r1, r2, r3);
    r2 = 0x0000000Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = r8;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    r0 = r6;
    r0 = ext_082914c4(r0, r1, r2, r3);
    r5 = r0;
    goto L08292fc4;
    return r0;
}
