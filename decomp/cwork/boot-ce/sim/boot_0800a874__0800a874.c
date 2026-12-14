/*
 * boot_0800a874 — boot region, flash 0x0800A874, 72 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x0800a874  push {r4, r5, lr}
 *   0x0800a876  ldr r3, [pc, #0x3c]
 *   0x0800a878  mov r2, r0
 *   0x0800a87a  ldr r0, [r3, #4]
 *   0x0800a87c  ldr r3, [pc, #0x38]
 *   0x0800a87e  ldr.w r1, [r3, #0xb0]
 *   0x0800a882  ldrh.w r5, [r3, #0xc6]
 *   0x0800a886  sub sp, #0x14
 *   0x0800a888  lsls r0, r0, #0x1f
 *   0x0800a88a  ite mi
 *   0x0800a88c  ldrb r1, [r1, #0xa]
 *   0x0800a88e  ldrb r1, [r1, #9]
 *   0x0800a890  strb.w r1, [sp, #0xf]
 *   0x0800a894  bl #0x800a348
 *   0x0800a898  movs r3, #3
 *   0x0800a89a  mov r4, r0
 *   0x0800a89c  str r3, [sp]
 *   0x0800a89e  add.w r1, sp, #0xf
 *   0x0800a8a2  movs r3, #1
 *   0x0800a8a4  mov r0, r5
 *   0x0800a8a6  bl #0x800a40c
 *   0x0800a8aa  mov r0, r4
 *   0x0800a8ac  bl #0x800b7b8
 *   0x0800a8b0  add sp, #0x14
 *   0x0800a8b2  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800a348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a40c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b7b8(uint32_t, uint32_t, uint32_t, uint32_t);

static int _shc;
static inline uint32_t sh_lsl(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (32 - n)) & 1u); return v << n; }
    if (n == 32) { _shc = (int)(v & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_lsr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    if (n < 32) { _shc = (int)((v >> (n - 1)) & 1u); return v >> n; }
    if (n == 32) { _shc = (int)((v >> 31) & 1u); return 0; }
    _shc = 0; return 0; }
static inline uint32_t sh_asr(uint32_t v, uint32_t n)
{   n &= 0xFFu;
    if (n == 0) { _shc = -1; return (uint32_t)(int32_t)v; }
    if (n < 32) { _shc = (int)(((int32_t)v >> (n - 1)) & 1); return (uint32_t)((int32_t)v >> n); }
    _shc = (int)((v >> 31) & 1u); return (uint32_t)((int32_t)v >> 31); }
static inline uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
__attribute__((section(".text.func_0800a874"), used))
uint32_t boot_0800a874(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    (void)_frame; (void)lr_;
    goto L0800a874;
L0800a874:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0xA0070000u;
    r2 = r0;
    r0 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = 0x04015000u;
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r3 + 176));
    r5 = *(uint16_t *)(((uint8_t *)(uintptr_t)r3 + 198));
    r0 = sh_lsl(r0, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (_itfN) {
        r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 10));
    }
    if (!_itfN) {
        r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r1 + 9));
    }
    *(uint8_t *)((_frame + 1007)) = (uint8_t)r1;
    r0 = ext_0800a348(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    *(uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Fu;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_0800a40c(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
