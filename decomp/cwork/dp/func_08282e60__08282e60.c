/*
 * func_08282e60 — S865 CM4 image, flash 0x08282E60, 176 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08282e60  push.w {r0, r1, r4, r5, r6, r7, r8, lr}
 *   0x08282e64  ldr r6, [sp, #0x20]
 *   0x08282e66  mov r7, r0
 *   0x08282e68  mov r5, r2
 *   0x08282e6a  mov r4, r3
 *   0x08282e6c  bl #0x8283306
 *   0x08282e70  cbz r6, #0x8282eaa
 *   0x08282e72  cmp r7, #0x20
 *   0x08282e74  bne #0x8282e7c
 *   0x08282e76  cbz r4, #0x8282e7c
 *   0x08282e78  cmp r5, #0
 *   0x08282e7a  bne #0x8282f06
 *   0x08282e7c  ldr r4, [pc, #0x90]
 *   0x08282e7e  ldr r3, [r4]
 *   0x08282e80  ldr r3, [r3]
 *   0x08282e82  cmp r3, #0
 *   0x08282e84  beq #0x8282f00
 *   0x08282e86  bl #0x828331c
 *   0x08282e8a  ldr r3, [r4]
 *   0x08282e8c  ldr r3, [r3]
 *   0x08282e8e  ldr r3, [r3, #0xc]
 *   0x08282e90  subs r0, r3, r0
 *   0x08282e92  bic.w r0, r0, r0, asr #31
 *   0x08282e96  bl #0x82832fc
 *   0x08282e9a  ldr r1, [pc, #0x78]
 *   0x08282e9c  ldr r0, [pc, #0x78]
 *   0x08282e9e  movs r2, #0
 *   0x08282ea0  add sp, #8
 *   0x08282ea2  pop.w {r4, r5, r6, r7, r8, lr}
 *   0x08282ea6  b.w #0x81fc2e4
 *   0x08282eaa  ldr r3, [pc, #0x64]
 *   0x08282eac  ldr.w r8, [pc, #0x70]
 *   0x08282eb0  ldr r6, [r3]
 *   0x08282eb2  cmp r6, #0
 *   0x08282eb4  beq #0x8282e72
 *   0x08282eb6  ldr r1, [r6]
 *   0x08282eb8  cbz r1, #0x8282ed8
 *   0x08282eba  ldr r3, [r1, #0x14]
 *   0x08282ebc  ands r0, r3, #1
 *   0x08282ec0  bne #0x8282ed8
 *   0x08282ec2  ldr r3, [r1]
 *   0x08282ec4  str r3, [r6]
 *   0x08282ec6  mov r2, r8
 *   0x08282ec8  strb r0, [r1]
 *   0x08282eca  strb r0, [r1, #1]
 *   0x08282ecc  strb r0, [r1, #2]
 *   0x08282ece  strb r0, [r1, #3]
 *   0x08282ed0  movs r3, #0x84
 *   0x08282ed2  bl #0x828298c
 *   0x08282ed6  mov r1, r6
 *   0x08282ed8  mov r6, r1
 *   0x08282eda  b #0x8282eb2
 *   0x08282edc  subs r6, r5, r4
 *   0x08282ede  subs r4, #0x10
 *   0x08282ee0  ldr r3, [r6, #0xc]
 *   0x08282ee2  ldr r2, [r6, #8]
 *   0x08282ee4  ldr r1, [r6, #4]
 *   0x08282ee6  ldr r0, [r6]
 *   0x08282ee8  bl #0x8282cb4
 *   0x08282eec  ldr r2, [r6, #8]
 *   0x08282eee  ldr r3, [r6]
 *   0x08282ef0  str r2, [sp]
 *   0x08282ef2  mov r1, r7
 *   0x08282ef4  movs r2, #2
 *   0x08282ef6  mov r0, r8
 *   0x08282ef8  bl #0x81fc2e4
 *   0x08282efc  cmp r4, #0
 *   0x08282efe  bne #0x8282edc
 *   0x08282f00  add sp, #8
 *   0x08282f02  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x08282f06  ldr r7, [pc, #0x14]
 *   0x08282f08  ldr.w r8, [pc, #0xc]
 *   0x08282f0c  add r5, r4
 *   0x08282f0e  b #0x8282efc
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283306(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828331c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08282e60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08282e60;
L08282e60:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = *(volatile uint32_t *)((_frame + 1024));
    r7 = r0;
    r5 = r2;
    r4 = r3;
    r0 = ext_08283306(r0, r1, r2, r3);
    if (r6 == 0) goto L08282eaa;
L08282e72:
    { int64_t _d = (int64_t)(r7) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000020u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282e7c;
L08282e76:
    if (r4 == 0) goto L08282e7c;
L08282e78:
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282f06;
L08282e7c:
    r4 = 0x14208774u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08282f00;
L08282e86:
    r0 = ext_0828331c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = (r0 & ~sh_asr(r0, 31u));
    r0 = ext_082832fc(r0, r1, r2, r3);
    r1 = 0x060291F7u;
    r0 = 0x0832D0D6u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_081fc2e4(r0, r1, r2, r3);
L08282eaa:
    r3 = 0x14208774u;
    r8 = 0x0832D134u;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
L08282eb2:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08282e72;
L08282eb6:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    if (r1 == 0) goto L08282ed8;
L08282eba:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 20));
    r0 = (r3 & 0x00000001u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282ed8;
L08282ec2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    r2 = r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 1)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 2)) = (uint8_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 3)) = (uint8_t)r0;
    r3 = 0x00000084u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828298c(r0, r1, r2, r3);
    r1 = r6;
L08282ed8:
    r6 = r1;
    goto L08282eb2;
L08282edc:
    { int64_t _d = (int64_t)(r5) - (r4);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r4)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r4) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000010u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = ext_08282cb4(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = r7;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L08282efc:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08282edc;
L08282f00:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08282f06:
    r7 = 0x0602918Eu;
    r8 = 0x0832D0D6u;
    r5 = r5 + r4;
    goto L08282efc;
    return r0;
}
