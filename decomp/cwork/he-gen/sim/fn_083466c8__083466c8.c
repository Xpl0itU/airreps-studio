/*
 * fn_083466c8 — S865 CM4 image, flash 0x083466C8, 118 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x083466c8  cmp r0, #2
 *   0x083466ca  push {r0, r1, r2, r4, r5, r6, r7, lr}
 *   0x083466cc  mov r7, lr
 *   0x083466ce  mov r4, r0
 *   0x083466d0  mov r5, r1
 *   0x083466d2  bls #0x83466de
 *   0x083466d4  ldr r1, [pc, #0x68]
 *   0x083466d6  ldr r0, [pc, #0x6c]
 *   0x083466d8  movs r2, #0xb4
 *   0x083466da  bl #0x8366848
 *   0x083466de  bl #0x8345c6a
 *   0x083466e2  ldr r3, [pc, #0x64]
 *   0x083466e4  mov r6, r0
 *   0x083466e6  add.w r0, r4, r4, lsl #1
 *   0x083466ea  add.w r0, r3, r0, lsl #2
 *   0x083466ee  mov r1, r5
 *   0x083466f0  bl #0x8347138
 *   0x083466f4  str r7, [r5, #-0x8]
 *   0x083466f8  mov r0, r6
 *   0x083466fa  bl #0x8345c7a
 *   0x083466fe  cmp r4, #1
 *   0x08346700  bne #0x834670a
 *   0x08346702  bl #0x835e26c
 *   0x08346706  add sp, #0xc
 *   0x08346708  pop {r4, r5, r6, r7, pc}
 *   0x0834670a  bl #0x8345bd8
 *   0x0834670e  movs r3, #0x14
 *   0x08346710  ldr r5, [pc, #0x38]
 *   0x08346712  muls r4, r3, r4
 *   0x08346714  cbz r0, #0x8346730
 *   0x08346716  add r3, sp, #4
 *   0x08346718  ldr r0, [r5, r4]
 *   0x0834671a  movs r2, #1
 *   0x0834671c  mov.w r1, #0x40000000
 *   0x08346720  bl #0x8345c40
 *   0x08346724  ldr r3, [sp, #4]
 *   0x08346726  cmp r3, #0
 *   0x08346728  beq #0x8346706
 *   0x0834672a  bl #0x8345bc0
 *   0x0834672e  b #0x8346706
 *   0x08346730  ldr r0, [r5, r4]
 *   0x08346732  movs r2, #1
 *   0x08346734  mov.w r1, #0x40000000
 *   0x08346738  bl #0x8345c56
 *   0x0834673c  b #0x8346706
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08345bc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345bd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345c40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345c56(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345c6a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08345c7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08347138(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835e26c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_083466c8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = *(volatile uint32_t *)(uintptr_t)0x50000000u;
    uint32_t r5 = *(volatile uint32_t *)(uintptr_t)0x50000004u;
    uint32_t r6 = *(volatile uint32_t *)(uintptr_t)0x50000008u;
    uint32_t r7 = *(volatile uint32_t *)(uintptr_t)0x5000000cu;
    uint32_t r8 = *(volatile uint32_t *)(uintptr_t)0x50000010u;
    uint32_t r9 = *(volatile uint32_t *)(uintptr_t)0x50000014u;
    uint32_t r10 = *(volatile uint32_t *)(uintptr_t)0x50000018u;
    uint32_t r11 = *(volatile uint32_t *)(uintptr_t)0x5000001cu;
    uint32_t r12 = *(volatile uint32_t *)(uintptr_t)0x50000020u;
    uint32_t lr_ = *(volatile uint32_t *)(uintptr_t)0x50000024u, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L083466c8;
L083466c8:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r7 = lr_;
    r4 = r0;
    r5 = r1;
    if ((!fC || fZ)) goto L083466de;
L083466d4:
    r1 = 0x0832E894u;
    r0 = 0x0832E881u;
    r2 = 0x000000B4u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366848(r0, r1, r2, r3);
L083466de:
    r0 = ext_08345c6a(r0, r1, r2, r3);
    r3 = 0x14241AB4u;
    r6 = r0;
    r0 = r4 + sh_lsl(r4, 1u);
    r0 = r3 + sh_lsl(r0, 2u);
    r1 = r5;
    r0 = ext_08347138(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + -8)) = (uint32_t)r7;
    r0 = r6;
    r0 = ext_08345c7a(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0834670a;
L08346702:
    r0 = ext_0835e26c(r0, r1, r2, r3);
L08346706:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0834670a:
    r0 = ext_08345bd8(r0, r1, r2, r3);
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = 0x14241A70u;
    r4 = r3 * r4;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r0 == 0) goto L08346730;
L08346716:
    r3 = (uint32_t)(uintptr_t)(_frame + 992) + 0x00000004u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r4));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x40000000u;
    r0 = ext_08345c40(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 996));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08346706;
L0834672a:
    r0 = ext_08345bc0(r0, r1, r2, r3);
    goto L08346706;
L08346730:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + r4));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x40000000u;
    r0 = ext_08345c56(r0, r1, r2, r3);
    goto L08346706;
    return r0;
}
