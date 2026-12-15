/*
 * func_08295c10 — S865 CM4 image, flash 0x08295C10, 312 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08295c10  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08295c14  ldr r5, [pc, #0x130]
 *   0x08295c16  ldrb.w sb, [r0, #0x18]
 *   0x08295c1a  mov r2, r0
 *   0x08295c1c  sub sp, #0x1c
 *   0x08295c1e  mov r8, r0
 *   0x08295c20  mov r6, r1
 *   0x08295c22  ldr r0, [r5]
 *   0x08295c24  ldr r1, [pc, #0x124]
 *   0x08295c26  bl #0x8281ef2
 *   0x08295c2a  ldrb r7, [r5, #8]
 *   0x08295c2c  mov r4, r0
 *   0x08295c2e  cmp r7, #0
 *   0x08295c30  beq #0x8295cc2
 *   0x08295c32  cmp r7, #0x38
 *   0x08295c34  beq #0x8295cc2
 *   0x08295c36  cmp r7, #0x34
 *   0x08295c38  beq #0x8295cc2
 *   0x08295c3a  ldrb.w sl, [r5, #9]
 *   0x08295c3e  cbnz r0, #0x8295c4e
 *   0x08295c40  ldr r2, [pc, #0x10c]
 *   0x08295c42  movw r3, #0x327
 *   0x08295c46  add.w r1, r2, #0x5e
 *   0x08295c4a  bl #0x81fc7fc
 *   0x08295c4e  and sb, sb, #0xfc
 *   0x08295c52  str.w sb, [sp, #8]
 *   0x08295c56  ldrb r3, [r4, #0xc]
 *   0x08295c58  str r3, [sp, #4]
 *   0x08295c5a  ldrh.w r3, [r8, #0x14]
 *   0x08295c5e  str r3, [sp]
 *   0x08295c60  ldr r1, [pc, #0xf0]
 *   0x08295c62  ldr r0, [pc, #0xf4]
 *   0x08295c64  mov r3, r8
 *   0x08295c66  movs r2, #4
 *   0x08295c68  add.w fp, r8, #0x23
 *   0x08295c6c  bl #0x81fc310
 *   0x08295c70  cmp r6, #0
 *   0x08295c72  bne #0x8295d24
 *   0x08295c74  lsls r3, r7, #0x1a
 *   0x08295c76  bpl #0x8295cc8
 *   0x08295c78  cmp.w sl, #0
 *   0x08295c7c  beq #0x8295cc2
 *   0x08295c7e  ldr r3, [r5, #4]
 *   0x08295c80  ldrh r2, [r3, #6]
 *   0x08295c82  adds r2, #6
 *   0x08295c84  add r3, r2
 *   0x08295c86  mov r2, r3
 *   0x08295c88  mov r1, fp
 *   0x08295c8a  mov r0, r7
 *   0x08295c8c  str r3, [sp, #0x14]
 *   0x08295c8e  bl #0x8296418
 *   0x08295c92  mov r2, r6
 *   0x08295c94  mov r1, r7
 *   0x08295c96  ldr r3, [sp, #0x14]
 *   0x08295c98  mov r0, r4
 *   0x08295c9a  bl #0x8296578
 *   0x08295c9e  movs r0, #0x40
 *   0x08295ca0  bl #0x82954dc
 *   0x08295ca4  strb r6, [r4, #0xd]
 *   0x08295ca6  mov r2, r6
 *   0x08295ca8  mov r1, sb
 *   0x08295caa  mov r0, r4
 *   0x08295cac  bl #0x8295124
 *   0x08295cb0  cmp.w sl, #2
 *   0x08295cb4  beq #0x8295d16
 *   0x08295cb6  ldr r0, [r5, #4]
 *   0x08295cb8  cbz r0, #0x8295cc2
 *   0x08295cba  bl #0x826be5c
 *   0x08295cbe  movs r3, #0
 *   0x08295cc0  str r3, [r5, #4]
 *   0x08295cc2  add sp, #0x1c
 *   0x08295cc4  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08295cc8  cmp r7, #0x40
 *   0x08295cca  bne #0x8295cb0
 *   0x08295ccc  cmp.w sl, #2
 *   0x08295cd0  bne #0x8295cde
 *   0x08295cd2  mov r3, r6
 *   0x08295cd4  mov r2, r6
 *   0x08295cd6  mov r1, r7
 *   0x08295cd8  mov r0, r4
 *   0x08295cda  bl #0x8296578
 *   0x08295cde  movs r2, #0
 *   0x08295ce0  mov r1, sb
 *   0x08295ce2  mov r0, r4
 *   0x08295ce4  bl #0x8295124
 *   0x08295ce8  cmp.w sl, #2
 *   0x08295cec  bne #0x8295cb6
 *   0x08295cee  movs r2, #0
 *   0x08295cf0  mov r1, fp
 *   0x08295cf2  movs r0, #0x40
 *   0x08295cf4  bl #0x8296418
 *   0x08295cf8  movs r6, #1
 *   0x08295cfa  movs r0, #0x30
 *   0x08295cfc  bl #0x82954dc
 *   0x08295d00  strb r6, [r4, #0xd]
 *   0x08295d02  bl #0x81fc7d8
 *   0x08295d06  ldr r3, [pc, #0x54]
 *   0x08295d08  ldr r1, [pc, #0x54]
 *   0x08295d0a  ldr r3, [r3]
 *   0x08295d0c  mov r2, r6
 *   0x08295d0e  subs r3, r0, r3
 *   0x08295d10  ldr r0, [pc, #0x44]
 *   0x08295d12  bl #0x81fc33c
 *   0x08295d16  movs r3, #0
 *   0x08295d18  strb r3, [r5, #9]
 *   0x08295d1a  bl #0x8296228
 *   0x08295d1e  bl #0x8296218
 *   0x08295d22  b #0x8295cb6
 *   0x08295d24  cmp r7, #0x40
 *   0x08295d26  bne #0x8295cb0
 *   0x08295d28  cmp.w sl, #2
 *   0x08295d2c  mov r2, r6
 *   0x08295d2e  bne #0x8295d3a
 *   0x08295d30  mov r1, fp
 *   0x08295d32  mov r0, r4
 *   0x08295d34  bl #0x8296600
 *   0x08295d38  b #0x8295d16
 *   0x08295d3a  mov r1, sb
 *   0x08295d3c  mov r0, r4
 *   0x08295d3e  add sp, #0x1c
 *   0x08295d40  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08295d44  b.w #0x8295124
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826be5c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295124(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082954dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296218(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296228(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296418(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296578(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08296600(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08295c10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08295c10;
L08295c10:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x1424193Cu;
    r9 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 24));
    r2 = r0;
    r8 = r0;
    r6 = r1;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x082950E9u;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r4 = r0;
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295cc2;
L08295c32:
    { int64_t _d = (int64_t)(r7) - (0x00000038u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000038u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295cc2;
L08295c36:
    { int64_t _d = (int64_t)(r7) - (0x00000034u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000034u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295cc2;
L08295c3a:
    r10 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9));
    if (r0 != 0) goto L08295c4e;
L08295c40:
    r2 = 0x060E3121u;
    r3 = 0x0327u;
    r1 = r2 + 0x0000005Eu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08295c4e:
    r9 = (r9 & 0x000000FCu);
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r9;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 20));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r1 = 0x06031200u;
    r0 = 0x0832E2E4u;
    r3 = r8;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = r8 + 0x00000023u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295d24;
L08295c74:
    r3 = sh_lsl(r7, 0x0000001Au);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08295cc8;
L08295c78:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295cc2;
L08295c7e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    { uint64_t _s = (uint64_t)(r2) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r3 = r3 + r2;
    r2 = r3;
    r1 = r11;
    r0 = r7;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_08296418(r0, r1, r2, r3);
    r2 = r6;
    r1 = r7;
    r3 = *(volatile uint32_t *)((_frame + 980));
    r0 = r4;
    r0 = ext_08296578(r0, r1, r2, r3);
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082954dc(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r6;
    r2 = r6;
    r1 = r9;
    r0 = r4;
    r0 = ext_08295124(r0, r1, r2, r3);
L08295cb0:
    { int64_t _d = (int64_t)(r10) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000002u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08295d16;
L08295cb6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    if (r0 == 0) goto L08295cc2;
L08295cba:
    r0 = ext_0826be5c(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = (uint32_t)r3;
L08295cc2:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08295cc8:
    { int64_t _d = (int64_t)(r7) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000040u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295cb0;
L08295ccc:
    { int64_t _d = (int64_t)(r10) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000002u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295cde;
L08295cd2:
    r3 = r6;
    r2 = r6;
    r1 = r7;
    r0 = r4;
    r0 = ext_08296578(r0, r1, r2, r3);
L08295cde:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    r0 = r4;
    r0 = ext_08295124(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r10) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000002u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295cb6;
L08295cee:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r11;
    r0 = 0x00000040u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08296418(r0, r1, r2, r3);
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000030u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082954dc(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r6;
    r0 = ext_081fc7d8(r0, r1, r2, r3);
    r3 = 0x14241950u;
    r1 = 0x06030FA0u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = r6;
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = 0x0832E2E4u;
    r0 = ext_081fc33c(r0, r1, r2, r3);
L08295d16:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 9)) = (uint8_t)r3;
    r0 = ext_08296228(r0, r1, r2, r3);
    r0 = ext_08296218(r0, r1, r2, r3);
    goto L08295cb6;
L08295d24:
    { int64_t _d = (int64_t)(r7) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000040u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08295cb0;
L08295d28:
    { int64_t _d = (int64_t)(r10) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000002u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r6;
    if (!fZ) goto L08295d3a;
L08295d30:
    r1 = r11;
    r0 = r4;
    r0 = ext_08296600(r0, r1, r2, r3);
    goto L08295d16;
L08295d3a:
    r1 = r9;
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08295124(r0, r1, r2, r3);
    return r0;
}
