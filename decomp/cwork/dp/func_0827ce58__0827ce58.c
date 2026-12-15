/*
 * func_0827ce58 — S865 CM4 image, flash 0x0827CE58, 220 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827ce58  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, lr}
 *   0x0827ce5c  mov r4, r0
 *   0x0827ce5e  mov r8, r2
 *   0x0827ce60  mov r6, r1
 *   0x0827ce62  cbnz r1, #0x827ce74
 *   0x0827ce64  ldr r2, [pc, #0xcc]
 *   0x0827ce66  movw r3, #0x17b
 *   0x0827ce6a  add.w r1, r2, #0x4e
 *   0x0827ce6e  mov r0, r6
 *   0x0827ce70  bl #0x81fc7fc
 *   0x0827ce74  ldr r0, [pc, #0xc0]
 *   0x0827ce76  bl #0x81e4e00
 *   0x0827ce7a  mov r0, r6
 *   0x0827ce7c  bl #0x82752bc
 *   0x0827ce80  mov r5, r0
 *   0x0827ce82  cbz r0, #0x827ce8c
 *   0x0827ce84  cmp r4, #0x40
 *   0x0827ce86  bne #0x827ceac
 *   0x0827ce88  ldr r4, [r5, #4]
 *   0x0827ce8a  cbnz r4, #0x827ce94
 *   0x0827ce8c  movs r0, #0
 *   0x0827ce8e  add sp, #0x10
 *   0x0827ce90  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x0827ce94  ldr r0, [r4, #0x10]
 *   0x0827ce96  bl #0x827a318
 *   0x0827ce9a  cbz r0, #0x827cea8
 *   0x0827ce9c  ldrb r3, [r0]
 *   0x0827ce9e  cbnz r3, #0x827cea8
 *   0x0827cea0  mov r0, r4
 *   0x0827cea2  bl #0x8279ea2
 *   0x0827cea6  b #0x827ce88
 *   0x0827cea8  ldr r4, [r4]
 *   0x0827ceaa  b #0x827ce8a
 *   0x0827ceac  cmp r4, #0x20
 *   0x0827ceae  bne #0x827ce8c
 *   0x0827ceb0  ldrh.w r1, [r8, #2]
 *   0x0827ceb4  strh.w r1, [sp, #0xc]
 *   0x0827ceb8  mov r4, r8
 *   0x0827ceba  movs r3, #0
 *   0x0827cebc  ldr r0, [pc, #0x7c]
 *   0x0827cebe  str r6, [sp, #4]
 *   0x0827cec0  uxth r1, r1
 *   0x0827cec2  ldrh r7, [r4], #2
 *   0x0827cec6  str r3, [sp, #8]
 *   0x0827cec8  bl #0x81e4e00
 *   0x0827cecc  ldr r6, [pc, #0x70]
 *   0x0827cece  cmp r7, #0
 *   0x0827ced0  beq #0x827ce8c
 *   0x0827ced2  ldrh r0, [r4]
 *   0x0827ced4  bl #0x827a380
 *   0x0827ced8  cmp r0, #0
 *   0x0827ceda  beq #0x827ce8c
 *   0x0827cedc  add r1, sp, #4
 *   0x0827cede  movs r0, #0
 *   0x0827cee0  bl #0x827c848
 *   0x0827cee4  cmp r0, #0
 *   0x0827cee6  bne #0x827ce8c
 *   0x0827cee8  ldrh r1, [r4]
 *   0x0827ceea  ldr r2, [sp, #8]
 *   0x0827ceec  mov r0, r6
 *   0x0827ceee  bl #0x81e4e00
 *   0x0827cef2  ldrh r1, [r4]
 *   0x0827cef4  ldr r2, [sp, #8]
 *   0x0827cef6  mov r0, r5
 *   0x0827cef8  bl #0x827a5f0
 *   0x0827cefc  movs r2, #1
 *   0x0827cefe  ldr r1, [sp, #8]
 *   0x0827cf00  adds r0, r5, #4
 *   0x0827cf02  bl #0x8281ea4
 *   0x0827cf06  ldr r3, [sp, #8]
 *   0x0827cf08  ldrh r2, [r4, #2]
 *   0x0827cf0a  strh r2, [r3, #0x14]
 *   0x0827cf0c  ldrh r2, [r4, #4]
 *   0x0827cf0e  strh r2, [r3, #0x16]
 *   0x0827cf10  ldrh r2, [r4, #6]
 *   0x0827cf12  strh r2, [r3, #0x18]
 *   0x0827cf14  ldrh r2, [r4, #8]
 *   0x0827cf16  strh r2, [r3, #0x1a]
 *   0x0827cf18  ldrb r2, [r4, #0xa]
 *   0x0827cf1a  strb r2, [r3, #0x1e]
 *   0x0827cf1c  ldrb r2, [r4, #0xb]
 *   0x0827cf1e  strb r2, [r3, #0x1f]
 *   0x0827cf20  ldrb r3, [r4, #0xc]!
 *   0x0827cf24  ldrb r2, [r4, #1]
 *   0x0827cf26  subs r7, #1
 *   0x0827cf28  orr.w r3, r3, r2, lsl #8
 *   0x0827cf2c  uxth r7, r7
 *   0x0827cf2e  strh.w r3, [sp, #0xc]
 *   0x0827cf32  b #0x827cece
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4e00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082752bc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279ea2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a318(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a380(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a5f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827c848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0827ce58(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827ce58;
L0827ce58:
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
    r4 = r0;
    r8 = r2;
    r6 = r1;
    if (r1 != 0) goto L0827ce74;
L0827ce64:
    r2 = 0x060DBD67u;
    r3 = 0x017Bu;
    r1 = r2 + 0x0000004Eu;
    r0 = r6;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0827ce74:
    r0 = 0x0832CC01u;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_082752bc(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L0827ce8c;
L0827ce84:
    { int64_t _d = (int64_t)(r4) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000040u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827ceac;
L0827ce88:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
L0827ce8a:
    if (r4 != 0) goto L0827ce94;
L0827ce8c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L0827ce94:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r0 = ext_0827a318(r0, r1, r2, r3);
    if (r0 == 0) goto L0827cea8;
L0827ce9c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    if (r3 != 0) goto L0827cea8;
L0827cea0:
    r0 = r4;
    r0 = ext_08279ea2(r0, r1, r2, r3);
    goto L0827ce88;
L0827cea8:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    goto L0827ce8a;
L0827ceac:
    { int64_t _d = (int64_t)(r4) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000020u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827ce8c;
L0827ceb0:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 2));
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r1;
    r4 = r8;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0832CC28u;
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r6;
    r1 = r1 & 0xFFFFu;
    r7 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 2;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r6 = 0x0832CC68u;
L0827cece:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827ce8c;
L0827ced2:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_0827a380(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0827ce8c;
L0827cedc:
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827c848(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0827ce8c;
L0827cee8:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint32_t *)((_frame + 992));
    r0 = r6;
    r0 = ext_081e4e00(r0, r1, r2, r3);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint32_t *)((_frame + 992));
    r0 = r5;
    r0 = ext_0827a5f0(r0, r1, r2, r3);
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)((_frame + 992));
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 992));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 20)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 22)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 24)) = (uint16_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 26)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 30)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 31)) = (uint8_t)r2;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = *(volatile uint8_t *)(((uint8_t *)_ea));
    r4 = (uint32_t)_ea;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    r3 = (r3 | sh_lsl(r2, 8u));
    r7 = r7 & 0xFFFFu;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r3;
    goto L0827cece;
    return r0;
}
