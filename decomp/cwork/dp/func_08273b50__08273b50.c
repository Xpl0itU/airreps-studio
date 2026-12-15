/*
 * func_08273b50 — S865 CM4 image, flash 0x08273B50, 96 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08273b50  push {r3, r4, r5, lr}
 *   0x08273b52  ldr r1, [pc, #0x5c]
 *   0x08273b54  mov r3, r0
 *   0x08273b56  mov r4, r0
 *   0x08273b58  movs r2, #1
 *   0x08273b5a  ldr r0, [pc, #0x58]
 *   0x08273b5c  bl #0x81fc2e4
 *   0x08273b60  ldr r1, [pc, #0x54]
 *   0x08273b62  ldr r0, [pc, #0x58]
 *   0x08273b64  orr r2, r4, #0x100
 *   0x08273b68  bl #0x8281ef2
 *   0x08273b6c  mov r5, r0
 *   0x08273b6e  cbnz r0, #0x8273b7e
 *   0x08273b70  ldr r2, [pc, #0x4c]
 *   0x08273b72  movw r3, #0x282
 *   0x08273b76  add.w r1, r2, #0x4d
 *   0x08273b7a  bl #0x81fc7fc
 *   0x08273b7e  movs r1, #0
 *   0x08273b80  mov r0, r5
 *   0x08273b82  bl #0x8281eba
 *   0x08273b86  mov.w r3, #0x284
 *   0x08273b8a  mov r1, r0
 *   0x08273b8c  ldr r2, [pc, #0x34]
 *   0x08273b8e  movs r0, #0x11
 *   0x08273b90  bl #0x828298c
 *   0x08273b94  ldr r3, [pc, #0x30]
 *   0x08273b96  add.w r3, r3, r4, lsr #3
 *   0x08273b9a  movs r0, #1
 *   0x08273b9c  and r4, r4, #7
 *   0x08273ba0  lsls r0, r4
 *   0x08273ba2  ldrb.w r4, [r3, #0x13c]
 *   0x08273ba6  bic.w r4, r4, r0
 *   0x08273baa  strb.w r4, [r3, #0x13c]
 *   0x08273bae  pop {r3, r4, r5, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08273b50(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08273b50;
L08273b50:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x060489D7u;
    r3 = r0;
    r4 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F803u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r1 = 0x08273871u;
    r0 = 0x14241650u;
    r2 = (r4 | 0x00000100u);
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08273b7e;
L08273b70:
    r2 = 0x060D6F2Bu;
    r3 = 0x0282u;
    r1 = r2 + 0x0000004Du;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08273b7e:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08281eba(r0, r1, r2, r3);
    r3 = 0x00000284u;
    r1 = r0;
    r2 = 0x0832C4D9u;
    r0 = 0x00000011u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828298c(r0, r1, r2, r3);
    r3 = 0x14241518u;
    r3 = r3 + sh_lsr(r4, 3u);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (r4 & 0x00000007u);
    r0 = sh_lsl(r0, r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 316));
    r4 = (r4 & ~r0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 316)) = (uint8_t)r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
