/*
 * func_08210bcc — S865 CM4 image, flash 0x08210BCC, 658 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08210bcc  push {r4, r5, r6, lr}
 *   0x08210bce  sub sp, #0x20
 *   0x08210bd0  strd r1, r2, [sp]
 *   0x08210bd4  mov r4, r1
 *   0x08210bd6  mov r5, r0
 *   0x08210bd8  mov r6, r2
 *   0x08210bda  mov r3, r0
 *   0x08210bdc  ldr r1, [pc, #0x280]
 *   0x08210bde  ldr r0, [pc, #0x284]
 *   0x08210be0  movs r2, #3
 *   0x08210be2  bl #0x8309260
 *   0x08210be6  cbnz r4, #0x8210bf6
 *   0x08210be8  ldr r1, [pc, #0x27c]
 *   0x08210bea  movw r2, #0x10d
 *   0x08210bee  add.w r0, r1, #0x40
 *   0x08210bf2  bl #0x8267e20
 *   0x08210bf6  cmp r5, #0xb
 *   0x08210bf8  bhi #0x8210c1c
 *   0x08210bfa  cbz r5, #0x8210c22
 *   0x08210bfc  subs r5, #1
 *   0x08210bfe  cmp r5, #0xa
 *   0x08210c00  bhi #0x8210c22
 *   0x08210c02  tbh [pc, r5, lsl #1]
 *   0x08210c1c  cmp r5, #0xff
 *   0x08210c1e  beq.w #0x8210e4a
 *   0x08210c22  add sp, #0x20
 *   0x08210c24  pop {r4, r5, r6, pc}
 *   0x08210c26  mov r0, r4
 *   0x08210c28  bl #0x8210830
 *   0x08210c2c  cmp r0, #0
 *   0x08210c2e  beq #0x8210c22
 *   0x08210c30  ldrh r3, [r0, #0x12]
 *   0x08210c32  strh r3, [r6]
 *   0x08210c34  b #0x8210c22
 *   0x08210c36  mov r0, r4
 *   0x08210c38  bl #0x8210830
 *   0x08210c3c  cmp r0, #0
 *   0x08210c3e  beq #0x8210c22
 *   0x08210c40  ldrh r3, [r0, #0x14]
 *   0x08210c42  bic r3, r3, #0xfe
 *   0x08210c46  lsls r3, r3, #0x17
 *   0x08210c48  lsrs r3, r3, #0x17
 *   0x08210c4a  cmp r3, #1
 *   0x08210c4c  bne.w #0x8210dfe
 *   0x08210c50  strb r3, [r6]
 *   0x08210c52  b #0x8210c22
 *   0x08210c54  mov r0, r4
 *   0x08210c56  bl #0x8210830
 *   0x08210c5a  mov r4, r0
 *   0x08210c5c  cmp r0, #0
 *   0x08210c5e  beq #0x8210c22
 *   0x08210c60  movs r5, #0
 *   0x08210c62  add.w r1, r0, #8
 *   0x08210c66  movs r3, #1
 *   0x08210c68  movs r2, #6
 *   0x08210c6a  add.w r0, sp, #0x15
 *   0x08210c6e  strd r5, r5, [sp, #0x10]
 *   0x08210c72  strd r5, r5, [sp, #8]
 *   0x08210c76  strd r5, r5, [sp, #0x18]
 *   0x08210c7a  strb.w r3, [sp, #0x14]
 *   0x08210c7e  bl #0x820e4aa
 *   0x08210c82  add r2, sp, #8
 *   0x08210c84  add r1, sp, #0x14
 *   0x08210c86  mov r0, r5
 *   0x08210c88  bl #0x821af70
 *   0x08210c8c  cmp r0, #0
 *   0x08210c8e  bne #0x8210c22
 *   0x08210c90  bl #0x82221a8
 *   0x08210c94  mov r5, r0
 *   0x08210c96  bl #0x8212ec4
 *   0x08210c9a  cmp r4, r0
 *   0x08210c9c  bne #0x8210ca6
 *   0x08210c9e  cbz r5, #0x8210ca6
 *   0x08210ca0  ldrb r3, [r5, #8]
 *   0x08210ca2  cmp r3, #1
 *   0x08210ca4  beq #0x8210c22
 *   0x08210ca6  ldr r3, [sp, #8]
 *   0x08210ca8  lsls r1, r3, #0x1c
 *   0x08210caa  bpl #0x8210cb8
 *   0x08210cac  ldrh r3, [r4, #0x12]
 *   0x08210cae  cmp r3, #0x40
 *   0x08210cb0  bne #0x8210cb8
 *   0x08210cb2  mov r0, r4
 *   0x08210cb4  bl #0x8212790
 *   0x08210cb8  ldr r3, [sp, #8]
 *   0x08210cba  lsls r2, r3, #0x1a
 *   0x08210cbc  bpl #0x8210c22
 *   0x08210cbe  ldrh r3, [r4, #0x14]
 *   0x08210cc0  lsls r3, r3, #0x1f
 *   0x08210cc2  bpl #0x8210c22
 *   0x08210cc4  ldrh r3, [r4, #0x12]
 *   0x08210cc6  cmp r3, #0x10
 *   0x08210cc8  beq #0x8210c22
 *   0x08210cca  movs r1, #1
 *   0x08210ccc  ldr r0, [r4, #4]
 *   0x08210cce  bl #0x8288d50
 *   0x08210cd2  b #0x8210c22
 *   0x08210cd4  mov r0, r4
 *   0x08210cd6  movs r2, #0
 *   0x08210cd8  movs r1, #0x84
 *   0x08210cda  bl #0x820ed9c
 *   0x08210cde  mov r0, r4
 *   0x08210ce0  bl #0x8210830
 *   0x08210ce4  mov r4, r0
 *   0x08210ce6  cmp r0, #0
 *   0x08210ce8  beq #0x8210c22
 *   0x08210cea  movs r3, #0
 *   0x08210cec  add.w r1, r0, #8
 *   0x08210cf0  movs r5, #1
 *   0x08210cf2  movs r2, #6
 *   0x08210cf4  add.w r0, sp, #0x15
 *   0x08210cf8  strd r3, r3, [sp, #0x10]
 *   0x08210cfc  strd r3, r3, [sp, #8]
 *   0x08210d00  str r3, [sp, #0x18]
 *   0x08210d02  strb.w r5, [sp, #0x14]
 *   0x08210d06  str r6, [sp, #0x1c]
 *   0x08210d08  bl #0x820e4aa
 *   0x08210d0c  add r2, sp, #8
 *   0x08210d0e  add r1, sp, #0x14
 *   0x08210d10  mov r0, r5
 *   0x08210d12  bl #0x821af70
 *   0x08210d16  cmp r0, #0
 *   0x08210d18  bne #0x8210c22
 *   0x08210d1a  ldr r3, [sp, #8]
 *   0x08210d1c  lsls r6, r3, #0x1c
 *   0x08210d1e  bpl #0x8210d2c
 *   0x08210d20  ldrh r3, [r4, #0x12]
 *   0x08210d22  cmp r3, #0x40
 *   0x08210d24  bne #0x8210d2c
 *   0x08210d26  mov r0, r4
 *   0x08210d28  bl #0x8212790
 *   0x08210d2c  ldr r3, [sp, #8]
 *   0x08210d2e  lsls r5, r3, #0x1a
 *   0x08210d30  bpl.w #0x8210c22
 *   0x08210d34  ldrh r3, [r4, #0x12]
 *   0x08210d36  cmp r3, #0x10
 *   0x08210d38  beq.w #0x8210c22
 *   0x08210d3c  ldrh r3, [r4, #0x14]
 *   0x08210d3e  lsls r0, r3, #0x1f
 *   0x08210d40  bpl.w #0x8210c22
 *   0x08210d44  b #0x8210cca
 *   0x08210d46  mov r0, r4
 *   0x08210d48  bl #0x8210830
 *   0x08210d4c  mov r4, r0
 *   0x08210d4e  cmp r0, #0
 *   0x08210d50  beq.w #0x8210c22
 *   0x08210d54  movs r3, #0
 *   0x08210d56  strd r3, r3, [sp, #0x10]
 *   0x08210d5a  add.w r1, r0, #8
 *   0x08210d5e  strd r3, r3, [sp, #8]
 *   0x08210d62  strd r3, r3, [sp, #0x18]
 *   0x08210d66  movs r2, #6
 *   0x08210d68  movs r3, #1
 *   0x08210d6a  add.w r0, sp, #0x15
 *   0x08210d6e  strb.w r3, [sp, #0x14]
 *   0x08210d72  bl #0x820e4aa
 *   0x08210d76  add r2, sp, #8
 *   0x08210d78  add r1, sp, #0x14
 *   0x08210d7a  movs r0, #2
 *   0x08210d7c  bl #0x821af70
 *   0x08210d80  cmp r0, #0
 *   0x08210d82  bne.w #0x8210c22
 *   0x08210d86  ldr r3, [sp, #8]
 *   0x08210d88  lsls r1, r3, #0x1b
 *   0x08210d8a  bpl #0x8210d9a
 *   0x08210d8c  ldrh r3, [r4, #0x12]
 *   0x08210d8e  cmp.w r3, #0x400
 *   0x08210d92  bne #0x8210d9a
 *   0x08210d94  mov r0, r4
 *   0x08210d96  bl #0x82126d8
 *   0x08210d9a  ldr r3, [sp, #8]
 *   0x08210d9c  lsls r2, r3, #0x1a
 *   0x08210d9e  bpl.w #0x8210c22
 *   0x08210da2  ldrh r1, [r4, #0x14]
 *   0x08210da4  ands r1, r1, #1
 *   0x08210da8  bne.w #0x8210c22
 *   0x08210dac  b #0x8210ccc
 *   0x08210dae  mov r0, r4
 *   0x08210db0  bl #0x8210830
 *   0x08210db4  ldrh r3, [r0, #0x14]
 *   0x08210db6  orr r3, r3, #2
 *   0x08210dba  strh r3, [r0, #0x14]
 *   0x08210dbc  movs r1, #1
 *   0x08210dbe  ldr r0, [r0, #4]
 *   0x08210dc0  bl #0x82130b0
 *   0x08210dc4  b #0x8210c22
 *   0x08210dc6  mov r0, r4
 *   0x08210dc8  bl #0x8210830
 *   0x08210dcc  ldrh r3, [r0, #0x14]
 *   0x08210dce  bic r3, r3, #2
 *   0x08210dd2  strh r3, [r0, #0x14]
 *   0x08210dd4  movs r1, #0
 *   0x08210dd6  b #0x8210dbe
 *   0x08210dd8  mov r0, r4
 *   0x08210dda  bl #0x8210830
 *   0x08210dde  mov r4, r0
 *   0x08210de0  bl #0x8212ec4
 *   0x08210de4  cmp r4, r0
 *   0x08210de6  bne #0x8210dfe
 *   0x08210de8  movs r3, #1
 *   0x08210dea  b #0x8210c50
 *   0x08210dec  mov r0, r4
 *   0x08210dee  bl #0x8210830
 *   0x08210df2  cmp r0, #0
 *   0x08210df4  beq.w #0x8210c22
 *   0x08210df8  ldrh r3, [r0, #0x14]
 *   0x08210dfa  lsls r3, r3, #0x1e
 *   0x08210dfc  bmi #0x8210de8
 *   0x08210dfe  movs r3, #0
 *   0x08210e00  b #0x8210c50
 *   0x08210e02  mov r0, r4
 *   0x08210e04  bl #0x8210830
 *   0x08210e08  cmp r0, #0
 *   0x08210e0a  beq.w #0x8210c22
 *   0x08210e0e  add.w r4, r0, #8
 *   0x08210e12  movs r5, #0
 *   0x08210e14  add r1, sp, #8
 *   0x08210e16  mov r0, r4
 *   0x08210e18  str r5, [sp, #8]
 *   0x08210e1a  strb.w r5, [sp, #0xc]
 *   0x08210e1e  bl #0x82134a4
 *   0x08210e22  mov.w r3, #0x100
 *   0x08210e26  mov r1, r4
 *   0x08210e28  movs r2, #6
 *   0x08210e2a  add r0, sp, #0x14
 *   0x08210e2c  str r3, [sp, #0x1c]
 *   0x08210e2e  strd r5, r5, [sp, #0x14]
 *   0x08210e32  bl #0x820e4aa
 *   0x08210e36  add r0, sp, #0x14
 *   0x08210e38  bl #0x81ff8f0
 *   0x08210e3c  ldr r1, [pc, #0x2c]
 *   0x08210e3e  mov r3, r0
 *   0x08210e40  movs r2, #1
 *   0x08210e42  ldr r0, [pc, #0x20]
 *   0x08210e44  bl #0x8309260
 *   0x08210e48  b #0x8210c22
 *   0x08210e4a  mov r0, r4
 *   0x08210e4c  bl #0x8210a60
 *   0x08210e50  mov r0, r4
 *   0x08210e52  bl #0x820eb7c
 *   0x08210e56  movs r0, #1
 *   0x08210e58  bl #0x8210bb8
 *   0x08210e5c  b #0x8210c22
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ff8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820eb7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820ed9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210a60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08210bb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082126d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212790(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08212ec4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082130b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082134a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821af70(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082221a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288d50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08210bcc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08210bcc;
L08210bcc:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(volatile uint32_t *)((_frame + 976)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 976)) + 4) = r2;
    r4 = r1;
    r5 = r0;
    r6 = r2;
    r3 = r0;
    r1 = 0x060753F5u;
    r0 = 0x08339484u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    if (r4 != 0) goto L08210bf6;
L08210be8:
    r1 = 0x0607544Bu;
    r2 = 0x010Du;
    r0 = r1 + 0x00000040u;
    r0 = ext_08267e20(r0, r1, r2, r3);
L08210bf6:
    { int64_t _d = (int64_t)(r5) - (0x0000000Bu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Bu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08210c1c;
L08210bfa:
    if (r5 == 0) goto L08210c22;
L08210bfc:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r5) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x0000000Au)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08210c22;
L08210c02:
    switch (r5) {
    case 0: goto L08210c26;
    case 1: goto L08210c36;
    case 2: goto L08210c54;
    case 3: goto L08210cd4;
    case 4: goto L08210d46;
    case 5: goto L08210dae;
    case 6: goto L08210dc6;
    case 7: goto L08210dd8;
    case 8: goto L08210dec;
    case 9: goto L08210c22;
    case 10: goto L08210e02;
    default: return r0; }
L08210c1c:
    { int64_t _d = (int64_t)(r5) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x000000FFu)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08210e4a;
L08210c22:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08210c26:
    r0 = r4;
    r0 = ext_08210830(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08210c22;
L08210c30:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 18));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6)) = (uint16_t)r3;
    goto L08210c22;
L08210c36:
    r0 = r4;
    r0 = ext_08210830(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08210c22;
L08210c40:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r3 = (r3 & ~0x000000FEu);
    r3 = sh_lsl(r3, 0x00000017u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = sh_lsr(r3, 0x00000017u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08210dfe;
L08210c50:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
    goto L08210c22;
L08210c54:
    r0 = r4;
    r0 = ext_08210830(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08210c22;
L08210c60:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0 + 0x00000008u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000015u;
    *(volatile uint32_t *)((_frame + 992)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 984)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 1000)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r5;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r3;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
    r0 = r5;
    r0 = ext_0821af70(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08210c22;
L08210c90:
    r0 = ext_082221a8(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_08212ec4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r0)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08210ca6;
L08210c9e:
    if (r5 == 0) goto L08210ca6;
L08210ca0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08210c22;
L08210ca6:
    r3 = *(volatile uint32_t *)((_frame + 984));
    r1 = sh_lsl(r3, 0x0000001Cu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08210cb8;
L08210cac:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08210cb8;
L08210cb2:
    r0 = r4;
    r0 = ext_08212790(r0, r1, r2, r3);
L08210cb8:
    r3 = *(volatile uint32_t *)((_frame + 984));
    r2 = sh_lsl(r3, 0x0000001Au);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08210c22;
L08210cbe:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08210c22;
L08210cc4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08210c22;
L08210cca:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08210ccc:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    r0 = ext_08288d50(r0, r1, r2, r3);
    goto L08210c22;
L08210cd4:
    r0 = r4;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000084u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0820ed9c(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08210830(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08210c22;
L08210cea:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0 + 0x00000008u;
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000015u;
    *(volatile uint32_t *)((_frame + 992)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 984)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r5;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r6;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
    r0 = r5;
    r0 = ext_0821af70(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08210c22;
L08210d1a:
    r3 = *(volatile uint32_t *)((_frame + 984));
    r6 = sh_lsl(r3, 0x0000001Cu);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08210d2c;
L08210d20:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000040u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08210d2c;
L08210d26:
    r0 = r4;
    r0 = ext_08212790(r0, r1, r2, r3);
L08210d2c:
    r3 = *(volatile uint32_t *)((_frame + 984));
    r5 = sh_lsl(r3, 0x0000001Au);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08210c22;
L08210d34:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08210c22;
L08210d3c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r0 = sh_lsl(r3, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08210c22;
L08210d44:
    goto L08210cca;
L08210d46:
    r0 = r4;
    r0 = ext_08210830(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08210c22;
L08210d54:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r3;
    r1 = r0 + 0x00000008u;
    *(volatile uint32_t *)((_frame + 984)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 1000)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000015u;
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r3;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r2 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0821af70(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08210c22;
L08210d86:
    r3 = *(volatile uint32_t *)((_frame + 984));
    r1 = sh_lsl(r3, 0x0000001Bu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08210d9a;
L08210d8c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000400u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000400u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08210d9a;
L08210d94:
    r0 = r4;
    r0 = ext_082126d8(r0, r1, r2, r3);
L08210d9a:
    r3 = *(volatile uint32_t *)((_frame + 984));
    r2 = sh_lsl(r3, 0x0000001Au);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L08210c22;
L08210da2:
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r1 = (r1 & 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08210c22;
L08210dac:
    goto L08210ccc;
L08210dae:
    r0 = r4;
    r0 = ext_08210830(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r3 = (r3 | 0x00000002u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint16_t)r3;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08210dbe:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r0 = ext_082130b0(r0, r1, r2, r3);
    goto L08210c22;
L08210dc6:
    r0 = r4;
    r0 = ext_08210830(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r3 = (r3 & ~0x00000002u);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20)) = (uint16_t)r3;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08210dbe;
L08210dd8:
    r0 = r4;
    r0 = ext_08210830(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_08212ec4(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r4) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r0)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08210dfe;
L08210de8:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08210c50;
L08210dec:
    r0 = r4;
    r0 = ext_08210830(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08210c22;
L08210df8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 20));
    r3 = sh_lsl(r3, 0x0000001Eu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08210de8;
L08210dfe:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08210c50;
L08210e02:
    r0 = r4;
    r0 = ext_08210830(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08210c22;
L08210e0e:
    r4 = r0 + 0x00000008u;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000008u;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r5;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r5;
    r0 = ext_082134a4(r0, r1, r2, r3);
    r3 = 0x00000100u;
    r1 = r4;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 996)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r5;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000014u;
    r0 = ext_081ff8f0(r0, r1, r2, r3);
    r1 = 0x06075492u;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08210c22;
L08210e4a:
    r0 = r4;
    r0 = ext_08210a60(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0820eb7c(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08210bb8(r0, r1, r2, r3);
    goto L08210c22;
    return r0;
}
