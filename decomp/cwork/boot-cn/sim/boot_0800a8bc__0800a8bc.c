/*
 * boot_0800a8bc — boot region, flash 0x0800A8BC, 908 bytes.
 * GENERATED candidate (Task CN, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x0800a8bc  push {r4, r5, lr}
 *   0x0800a8be  ldr.w r3, [r0, #0xc0]
 *   0x0800a8c2  ldr r2, [pc, #0x80]
 *   0x0800a8c4  bic r3, r3, #0xff000000
 *   0x0800a8c8  bic r3, r3, #0xff
 *   0x0800a8cc  cmp r3, r2
 *   0x0800a8ce  sub sp, #0x14
 *   0x0800a8d0  mov r4, r0
 *   0x0800a8d2  bne #0x800a8dc
 *   0x0800a8d4  ldrb.w r3, [r0, #0xc3]
 *   0x0800a8d8  cmp r3, #0x16
 *   0x0800a8da  beq #0x800a93c
 *   0x0800a8dc  bl #0x800a348
 *   0x0800a8e0  ldr.w r3, [r4, #0xb0]
 *   0x0800a8e4  mov r5, r0
 *   0x0800a8e6  ldrb r1, [r3, #1]
 *   0x0800a8e8  ldrh.w r0, [r4, #0xc6]
 *   0x0800a8ec  bl #0x800b684
 *   0x0800a8f0  mov r0, r4
 *   0x0800a8f2  bl #0x800a47c
 *   0x0800a8f6  ldr.w r1, [r4, #0xb0]
 *   0x0800a8fa  ldrh.w r0, [r4, #0xc6]
 *   0x0800a8fe  movs r3, #1
 *   0x0800a900  str r3, [sp]
 *   0x0800a902  add.w r2, sp, #0xf
 *   0x0800a906  adds r1, #0xb
 *   0x0800a908  bl #0x800a40c
 *   0x0800a90c  ldr.w r3, [r4, #0xb0]
 *   0x0800a910  ldr.w r2, [r4, #0xac]
 *   0x0800a914  ldrb r1, [r3, #0xc]
 *   0x0800a916  ldrb r3, [r2, #4]
 *   0x0800a918  ldrb r2, [r2, #5]
 *   0x0800a91a  ldrh.w r0, [r4, #0xc6]
 *   0x0800a91e  orrs r2, r3
 *   0x0800a920  ldrb.w r3, [sp, #0xf]
 *   0x0800a924  bic.w r3, r3, r2
 *   0x0800a928  orr.w r1, r3, r1, lsl #8
 *   0x0800a92c  bl #0x800b684
 *   0x0800a930  mov r0, r4
 *   0x0800a932  bl #0x800a47c
 *   0x0800a936  mov r0, r5
 *   0x0800a938  bl #0x800b7b8
 *   0x0800a93c  movs r0, #0
 *   0x0800a93e  add sp, #0x14
 *   0x0800a940  pop {r4, r5, pc}
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800a348(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a40c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800a47c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b684(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b7b8(uint32_t, uint32_t, uint32_t, uint32_t);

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
static inline __attribute__((always_inline)) uint32_t sh_ror(uint32_t v, uint32_t n)
{   uint32_t m;
    n &= 0xFFu;
    if (n == 0) { _shc = -1; return v; }
    m = n & 31u;
    if (m == 0) { _shc = (int)((v >> 31) & 1u); return v; }
    v = (v >> m) | (v << (32 - m)); _shc = (int)((v >> 31) & 1u); return v; }
__attribute__((section(".text.func_0800a8bc"), used))
uint32_t boot_0800a8bc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    goto L0800a8bc;
L0800a8bc:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0 + 192));
    r2 = 0x0020C200u;
    r3 = (r3 & ~0xFF000000u);
    r3 = (r3 & ~0x000000FFu);
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    if (!fZ) goto L0800a8dc;
L0800a8d4:
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r0 + 195));
    { int64_t _d = (int64_t)(r3) - (0x00000016u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000016u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800a93c;
L0800a8dc:
    r0 = ext_0800a348(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r5 = r0;
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    r0 = *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 198));
    r0 = ext_0800b684(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0800a47c(r0, r1, r2, r3);
    r1 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r0 = *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 198));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = (uint32_t)(uintptr_t)(_frame + 992) + 0x0000000Fu;
    { uint64_t _s = (uint64_t)(r1) + (0x0000000Bu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x0000000Bu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_0800a40c(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 176));
    r2 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r2 = *(uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5));
    r0 = *(uint16_t *)(((uint8_t *)(uintptr_t)r4 + 198));
    r2 = (r2 | r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(uint8_t *)((_frame + 1007));
    r3 = (r3 & ~r2);
    r1 = (r3 | sh_lsl(r1, 8u));
    r0 = ext_0800b684(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0800a47c(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_0800b7b8(r0, r1, r2, r3);
L0800a93c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
