/*
 * func_08350bb4 — S865 CM4 image, flash 0x08350BB4, 746 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08350bb4  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08350bb8  ldrb.w fp, [r1, #0xc]
 *   0x08350bbc  ldrh r6, [r1]
 *   0x08350bbe  ldrh.w sb, [r1, #0xe]
 *   0x08350bc2  sub sp, #0x14
 *   0x08350bc4  mov r7, r0
 *   0x08350bc6  mov r5, r1
 *   0x08350bc8  and fp, fp, #3
 *   0x08350bcc  add r6, r1
 *   0x08350bce  mov sl, r2
 *   0x08350bd0  cmp r2, #0
 *   0x08350bd2  beq #0x8350c56
 *   0x08350bd4  ldr r3, [pc, #0x2c8]
 *   0x08350bd6  ldr.w r4, [r3, #0x238]
 *   0x08350bda  add.w r8, r3, #0x238
 *   0x08350bde  cmp.w fp, #1
 *   0x08350be2  bne.w #0x8350d40
 *   0x08350be6  cmp r4, #0
 *   0x08350be8  beq.w #0x8350d34
 *   0x08350bec  cmp.w sb, #0
 *   0x08350bf0  beq.w #0x8350d26
 *   0x08350bf4  ldrh r0, [r4, #0xe]
 *   0x08350bf6  ldrh r3, [r4]
 *   0x08350bf8  add.w r2, r0, sb
 *   0x08350bfc  cmp r2, #1
 *   0x08350bfe  add r3, r4
 *   0x08350c00  ble #0x8350ca4
 *   0x08350c02  cmp r0, #1
 *   0x08350c04  bhi #0x8350c9a
 *   0x08350c06  rsb.w r2, r0, #2
 *   0x08350c0a  mov r1, r6
 *   0x08350c0c  add r0, r3
 *   0x08350c0e  str r3, [sp, #8]
 *   0x08350c10  bl #0x8342ba0
 *   0x08350c14  ldr r3, [sp, #8]
 *   0x08350c16  ldrh r0, [r4]
 *   0x08350c18  ldrh r3, [r3]
 *   0x08350c1a  adds r3, #4
 *   0x08350c1c  uxth r2, r3
 *   0x08350c1e  mov r1, fp
 *   0x08350c20  uxtah r0, r0, r3
 *   0x08350c24  str r2, [sp, #0xc]
 *   0x08350c26  bl #0x8346e74
 *   0x08350c2a  str r0, [sp, #8]
 *   0x08350c2c  cbnz r0, #0x8350c60
 *   0x08350c2e  mov r0, r5
 *   0x08350c30  bl #0x834714c
 *   0x08350c34  mov r0, r4
 *   0x08350c36  bl #0x834714c
 *   0x08350c3a  ldr r3, [sp, #8]
 *   0x08350c3c  str.w r3, [r8]
 *   0x08350c40  ldr r2, [sp, #0xc]
 *   0x08350c42  ldrh r3, [r4]
 *   0x08350c44  ldr r1, [pc, #0x25c]
 *   0x08350c46  add r3, r2
 *   0x08350c48  mov r2, fp
 *   0x08350c4a  mov r0, r2
 *   0x08350c4c  add sp, #0x14
 *   0x08350c4e  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08350c52  b.w #0x8366168
 *   0x08350c56  ldr.w r4, [r0, #0x158]
 *   0x08350c5a  add.w r8, r0, #0x158
 *   0x08350c5e  b #0x8350bde
 *   0x08350c60  ldrh r3, [r4, #0xe]
 *   0x08350c62  ldrh r2, [r4]
 *   0x08350c64  mov r1, r4
 *   0x08350c66  add r2, r3
 *   0x08350c68  bl #0x8342ba0
 *   0x08350c6c  mov r0, r4
 *   0x08350c6e  bl #0x834714c
 *   0x08350c72  ldr r3, [sp, #8]
 *   0x08350c74  str.w r3, [r8]
 *   0x08350c78  ldr r2, [sp, #8]
 *   0x08350c7a  ldrh r3, [r3]
 *   0x08350c7c  mov r4, r2
 *   0x08350c7e  add r3, r2
 *   0x08350c80  ldrh r0, [r4, #0xe]
 *   0x08350c82  ldr r1, [sp, #0xc]
 *   0x08350c84  add.w r2, r0, sb
 *   0x08350c88  cmp r1, r2
 *   0x08350c8a  bge #0x8350ca8
 *   0x08350c8c  mov r0, r4
 *   0x08350c8e  bl #0x834714c
 *   0x08350c92  movs r3, #0
 *   0x08350c94  str.w r3, [r8]
 *   0x08350c98  b #0x8350d26
 *   0x08350c9a  ldrh r2, [r3]
 *   0x08350c9c  adds r2, #4
 *   0x08350c9e  uxth r2, r2
 *   0x08350ca0  str r2, [sp, #0xc]
 *   0x08350ca2  b #0x8350c80
 *   0x08350ca4  movs r2, #2
 *   0x08350ca6  b #0x8350ca0
 *   0x08350ca8  add r0, r3
 *   0x08350caa  cmp.w sl, #0
 *   0x08350cae  beq #0x8350cfc
 *   0x08350cb0  ldr r1, [pc, #0x1ec]
 *   0x08350cb2  ldrb.w r1, [r1, #0x154]
 *   0x08350cb6  lsls r1, r1, #0x1b
 *   0x08350cb8  bmi #0x8350cfc
 *   0x08350cba  ldr r1, [pc, #0x1ec]
 *   0x08350cbc  strh r2, [r4, #0xe]
 *   0x08350cbe  mov.w ip, #1
 *   0x08350cc2  strb.w ip, [r1]
 *   0x08350cc6  ldr r1, [pc, #0x1e4]
 *   0x08350cc8  str r0, [r1]
 *   0x08350cca  ldr r1, [pc, #0x1e4]
 *   0x08350ccc  strh.w sb, [r1]
 *   0x08350cd0  ldr r1, [pc, #0x1e0]
 *   0x08350cd2  str r6, [r1]
 *   0x08350cd4  ldrh r2, [r4, #0xe]
 *   0x08350cd6  ldr r1, [sp, #0xc]
 *   0x08350cd8  cmp r2, r1
 *   0x08350cda  bne #0x8350d26
 *   0x08350cdc  cmp.w sl, #0
 *   0x08350ce0  bne #0x8350d12
 *   0x08350ce2  movs r2, #1
 *   0x08350ce4  strh r2, [r4, #0x12]
 *   0x08350ce6  ldrb.w r2, [r7, #0x40]
 *   0x08350cea  adds r2, #1
 *   0x08350cec  strb.w r2, [r7, #0x40]
 *   0x08350cf0  mov r2, r3
 *   0x08350cf2  mov r1, r4
 *   0x08350cf4  mov r0, r7
 *   0x08350cf6  bl #0x8350a98
 *   0x08350cfa  b #0x8350c92
 *   0x08350cfc  mov r2, sb
 *   0x08350cfe  mov r1, r6
 *   0x08350d00  str r3, [sp, #8]
 *   0x08350d02  bl #0x8342ba0
 *   0x08350d06  ldrh r2, [r4, #0xe]
 *   0x08350d08  ldr r3, [sp, #8]
 *   0x08350d0a  add sb, r2
 *   0x08350d0c  strh.w sb, [r4, #0xe]
 *   0x08350d10  b #0x8350cd4
 *   0x08350d12  movs r2, #0
 *   0x08350d14  strh r2, [r4, #0x12]
 *   0x08350d16  ldr r2, [pc, #0x188]
 *   0x08350d18  ldrb.w r2, [r2, #0x154]
 *   0x08350d1c  lsls r1, r2, #0x1b
 *   0x08350d1e  bmi #0x8350cf0
 *   0x08350d20  ldr r3, [pc, #0x194]
 *   0x08350d22  movs r2, #1
 *   0x08350d24  strb r2, [r3]
 *   0x08350d26  ldr r0, [pc, #0x194]
 *   0x08350d28  mov r1, r5
 *   0x08350d2a  add sp, #0x14
 *   0x08350d2c  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08350d30  b.w #0x8347138
 *   0x08350d34  ldr r1, [pc, #0x188]
 *   0x08350d36  mov r2, r4
 *   0x08350d38  mov r0, fp
 *   0x08350d3a  bl #0x8366168
 *   0x08350d3e  b #0x8350d26
 *   0x08350d40  cmp.w sl, #0
 *   0x08350d44  beq #0x8350d86
 *   0x08350d46  ldr r3, [pc, #0x158]
 *   0x08350d48  ldrb r1, [r6, #5]
 *   0x08350d4a  ldrb.w r2, [r3, #0x32d]
 *   0x08350d4e  eors r2, r1
 *   0x08350d50  lsls r2, r2, #0x1e
 *   0x08350d52  bne #0x8350d68
 *   0x08350d54  ldrb r2, [r6, #4]
 *   0x08350d56  cmp r2, #3
 *   0x08350d58  beq #0x8350d62
 *   0x08350d5a  ldrb.w r2, [r3, #0x356]
 *   0x08350d5e  cmp r2, #0
 *   0x08350d60  beq #0x8350d26
 *   0x08350d62  movs r2, #0
 *   0x08350d64  strb.w r2, [r3, #0x356]
 *   0x08350d68  ldrb.w r2, [r3, #0x310]
 *   0x08350d6c  cbz r2, #0x8350d74
 *   0x08350d6e  movs r2, #0
 *   0x08350d70  strb.w r2, [r3, #0x310]
 *   0x08350d74  ldrb r2, [r6, #4]
 *   0x08350d76  cmp r2, #0x40
 *   0x08350d78  itt eq
 *   0x08350d7a  movs r2, #1
 *   0x08350d7c  strb.w r2, [r3, #0x310]
 *   0x08350d80  ldrb r2, [r6, #5]
 *   0x08350d82  strb.w r2, [r3, #0x32d]
 *   0x08350d86  cbz r4, #0x8350d94
 *   0x08350d88  mov r0, r4
 *   0x08350d8a  bl #0x834714c
 *   0x08350d8e  movs r3, #0
 *   0x08350d90  str.w r3, [r8]
 *   0x08350d94  cmp.w sb, #1
 *   0x08350d98  bhi #0x8350db0
 *   0x08350d9a  cmp.w sl, #0
 *   0x08350d9e  beq #0x8350dac
 *   0x08350da0  ldr r1, [pc, #0x120]
 *   0x08350da2  ldr r0, [pc, #0x124]
 *   0x08350da4  movw r2, #0x1171
 *   0x08350da8  bl #0x8366848
 *   0x08350dac  movs r4, #2
 *   0x08350dae  b #0x8350db6
 *   0x08350db0  ldrh r4, [r6]
 *   0x08350db2  adds r4, #4
 *   0x08350db4  uxth r4, r4
 *   0x08350db6  cmp r4, sb
 *   0x08350db8  bne #0x8350dde
 *   0x08350dba  movs r3, #0
 *   0x08350dbc  strh r3, [r5, #0x12]
 *   0x08350dbe  cmp.w sl, #0
 *   0x08350dc2  bne #0x8350dce
 *   0x08350dc4  ldrb.w r3, [r7, #0x40]
 *   0x08350dc8  adds r3, #1
 *   0x08350dca  strb.w r3, [r7, #0x40]
 *   0x08350dce  mov r2, r6
 *   0x08350dd0  mov r1, r5
 *   0x08350dd2  mov r0, r7
 *   0x08350dd4  add sp, #0x14
 *   0x08350dd6  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08350dda  b.w #0x8350a98
 *   0x08350dde  bls #0x8350d26
 *   0x08350de0  ldrh r3, [r6]
 *   0x08350de2  cmp.w r3, #0xaf0
 *   0x08350de6  bhs #0x8350d26
 *   0x08350de8  ldrh r3, [r5]
 *   0x08350dea  add r3, r4
 *   0x08350dec  cmp.w sl, #0
 *   0x08350df0  bne #0x8350e00
 *   0x08350df2  ldrh r2, [r5, #-0x4]
 *   0x08350df6  cmp r2, #6
 *   0x08350df8  bne #0x8350e00
 *   0x08350dfa  cmp.w r4, #0x3e8
 *   0x08350dfe  bls #0x8350e88
 *   0x08350e00  movs r1, #1
 *   0x08350e02  mov r0, r3
 *   0x08350e04  bl #0x8346e74
 *   0x08350e08  mov fp, r0
 *   0x08350e0a  cbnz r0, #0x8350e1c
 *   0x08350e0c  mov r0, r5
 *   0x08350e0e  bl #0x834714c
 *   0x08350e12  ldrh r3, [r5]
 *   0x08350e14  ldr r1, [pc, #0xb4]
 *   0x08350e16  add r3, r4
 *   0x08350e18  movs r2, #1
 *   0x08350e1a  b #0x8350c4a
 *   0x08350e1c  ldrh r2, [r5]
 *   0x08350e1e  adds r6, r0, r2
 *   0x08350e20  movs r3, #0
 *   0x08350e22  strb r3, [r0, r2]
 *   0x08350e24  strb r3, [r6, #1]
 *   0x08350e26  cmp.w sl, #0
 *   0x08350e2a  beq #0x8350e74
 *   0x08350e2c  ldr r3, [pc, #0x70]
 *   0x08350e2e  ldrb.w r4, [r3, #0x154]
 *   0x08350e32  ands r4, r4, #0x10
 *   0x08350e36  bne #0x8350e74
 *   0x08350e38  ldr r3, [pc, #0x6c]
 *   0x08350e3a  str.w r0, [r8]
 *   0x08350e3e  movs r2, #1
 *   0x08350e40  strb r2, [r3]
 *   0x08350e42  ldr r3, [pc, #0x68]
 *   0x08350e44  ldr r2, [pc, #0x68]
 *   0x08350e46  str r0, [r3]
 *   0x08350e48  ldrh r3, [r5]
 *   0x08350e4a  add r3, sb
 *   0x08350e4c  strh r3, [r2]
 *   0x08350e4e  ldr r3, [pc, #0x64]
 *   0x08350e50  str r5, [r3]
 *   0x08350e52  cmp.w sb, #3
 *   0x08350e56  bls #0x8350e68
 *   0x08350e58  ldrb r1, [r7]
 *   0x08350e5a  ldrh r0, [r6, #2]
 *   0x08350e5c  bl #0x8366908
 *   0x08350e60  cbz r0, #0x8350e68
 *   0x08350e62  movs r3, #1
 *   0x08350e64  strb.w r3, [r7, #0x185]
 *   0x08350e68  cmp r4, #0
 *   0x08350e6a  beq.w #0x8350d26
 *   0x08350e6e  add sp, #0x14
 *   0x08350e70  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08350e74  ldrh r2, [r5]
 *   0x08350e76  mov r1, r5
 *   0x08350e78  add r2, sb
 *   0x08350e7a  mov r0, fp
 *   0x08350e7c  bl #0x8342ba0
 *   0x08350e80  movs r4, #0
 *   0x08350e82  str.w fp, [r8]
 *   0x08350e86  b #0x8350e52
 *   0x08350e88  strd r2, r5, [sp]
 *   0x08350e8c  ldr r1, [pc, #0x40]
 *   0x08350e8e  movs r2, #3
 *   0x08350e90  movs r0, #1
 *   0x08350e92  bl #0x8366168
 *   0x08350e96  movs r4, #1
 *   0x08350e98  str.w r5, [r8]
 *   0x08350e9c  b #0x8350e52
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08342ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08346e74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0834714c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08350a98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366848(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366908(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08350bb4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08350bb4;
L08350bb4:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r11 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 12));
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1));
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 14));
    r7 = r0;
    r5 = r1;
    r11 = (r11 & 0x00000003u);
    r6 = r6 + r1;
    r10 = r2;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350c56;
L08350bd4:
    r3 = 0x04025B98u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 568));
    r8 = r3 + 0x00000238u;
L08350bde:
    { int64_t _d = (int64_t)(r11) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000001u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350d40;
L08350be6:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350d34;
L08350bec:
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350d26;
L08350bf4:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = r0 + r9;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 + r4;
    if ((fZ || (fN != fV))) goto L08350ca4;
L08350c02:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08350c9a;
L08350c06:
    r2 = 0x00000002u - r0;
    r1 = r6;
    r0 = r0 + r3;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 976));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = r3 & 0xFFFFu;
    r1 = r11;
    r0 = r0 + (r3 & 0xFFFFu);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r0 = ext_08346e74(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r0;
    if (r0 != 0) goto L08350c60;
L08350c2e:
    r0 = r5;
    r0 = ext_0834714c(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0834714c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)((_frame + 980));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x060CCBAFu;
    r3 = r3 + r2;
    r2 = r11;
L08350c4a:
    r0 = r2;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08366168(r0, r1, r2, r3);
L08350c56:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 344));
    r8 = r0 + 0x00000158u;
    goto L08350bde;
L08350c60:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = r4;
    r2 = r2 + r3;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_0834714c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r3;
    r2 = *(volatile uint32_t *)((_frame + 976));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r4 = r2;
    r3 = r3 + r2;
L08350c80:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r1 = *(volatile uint32_t *)((_frame + 980));
    r2 = r0 + r9;
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L08350ca8;
L08350c8c:
    r0 = r4;
    r0 = ext_0834714c(r0, r1, r2, r3);
L08350c92:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r3;
    goto L08350d26;
L08350c9a:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    { uint64_t _s = (uint64_t)(r2) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
L08350ca0:
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    goto L08350c80;
L08350ca4:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08350ca0;
L08350ca8:
    r0 = r0 + r3;
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350cfc;
L08350cb0:
    r1 = 0x04025B98u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 340));
    r1 = sh_lsl(r1, 0x0000001Bu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08350cfc;
L08350cba:
    r1 = 0x14245372u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint16_t)r2;
    r12 = 0x00000001u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r12;
    r1 = 0x142453ACu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r0;
    r1 = 0x142453AAu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1)) = (uint16_t)r9;
    r1 = 0x142453B0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r6;
L08350cd4:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r1 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350d26;
L08350cdc:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350d12;
L08350ce2:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 64));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 64)) = (uint8_t)r2;
L08350cf0:
    r2 = r3;
    r1 = r4;
    r0 = r7;
    r0 = ext_08350a98(r0, r1, r2, r3);
    goto L08350c92;
L08350cfc:
    r2 = r9;
    r1 = r6;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r3 = *(volatile uint32_t *)((_frame + 976));
    r9 = r9 + r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint16_t)r9;
    goto L08350cd4;
L08350d12:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint16_t)r2;
    r2 = 0x04025B98u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 340));
    r1 = sh_lsl(r2, 0x0000001Bu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L08350cf0;
L08350d20:
    r3 = 0x14245371u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
L08350d26:
    r0 = 0x14245E9Cu;
    r1 = r5;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L08350d34:
    r1 = 0x060CCC16u;
    r2 = r4;
    r0 = r11;
    r0 = ext_08366168(r0, r1, r2, r3);
    goto L08350d26;
L08350d40:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350d86;
L08350d46:
    r3 = 0x04025B98u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 813));
    r2 = (r2 ^ r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = sh_lsl(r2, 0x0000001Eu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fZ) goto L08350d68;
L08350d54:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350d62;
L08350d5a:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 854));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350d26;
L08350d62:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 854)) = (uint8_t)r2;
L08350d68:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 784));
    if (r2 == 0) goto L08350d74;
L08350d6e:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 784)) = (uint8_t)r2;
L08350d74:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    { int64_t _d = (int64_t)(r2) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000040u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000001u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 784)) = (uint8_t)r2;
    }
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 813)) = (uint8_t)r2;
L08350d86:
    if (r4 == 0) goto L08350d94;
L08350d88:
    r0 = r4;
    r0 = ext_0834714c(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r3;
L08350d94:
    { int64_t _d = (int64_t)(r9) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000001u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08350db0;
L08350d9a:
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350dac;
L08350da0:
    r1 = 0x08330EFDu;
    r0 = 0x0832E881u;
    r2 = 0x1171u;
    r0 = ext_08366848(r0, r1, r2, r3);
L08350dac:
    r4 = 0x00000002u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08350db6;
L08350db0:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r4 = r4 & 0xFFFFu;
L08350db6:
    { int64_t _d = (int64_t)(r4) - (r9);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r9)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350dde;
L08350dba:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 18)) = (uint16_t)r3;
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350dce;
L08350dc4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 64));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 64)) = (uint8_t)r3;
L08350dce:
    r2 = r6;
    r1 = r5;
    r0 = r7;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08350a98(r0, r1, r2, r3);
L08350dde:
    if ((!fC || fZ)) goto L08350d26;
L08350de0:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000AF0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000AF0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fC) goto L08350d26;
L08350de8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = r3 + r4;
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350e00;
L08350df2:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + -4));
    { int64_t _d = (int64_t)(r2) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000006u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350e00;
L08350dfa:
    { int64_t _d = (int64_t)(r4) - (0x000003E8u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x000003E8u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08350e88;
L08350e00:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r3;
    r0 = ext_08346e74(r0, r1, r2, r3);
    r11 = r0;
    if (r0 != 0) goto L08350e1c;
L08350e0c:
    r0 = r5;
    r0 = ext_0834714c(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x060CCC50u;
    r3 = r3 + r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08350c4a;
L08350e1c:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    { uint64_t _s = (uint64_t)(r0) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r2)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r10) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000000u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350e74;
L08350e2c:
    r3 = 0x04025B98u;
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 340));
    r4 = (r4 & 0x00000010u);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08350e74;
L08350e38:
    r3 = 0x14245372u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r3 = 0x142453ACu;
    r2 = 0x142453AAu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r0;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r3 = r3 + r9;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    r3 = 0x142453B0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r5;
L08350e52:
    { int64_t _d = (int64_t)(r9) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000003u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08350e68;
L08350e58:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r0 = ext_08366908(r0, r1, r2, r3);
    if (r0 == 0) goto L08350e68;
L08350e62:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 389)) = (uint8_t)r3;
L08350e68:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08350d26;
L08350e6e:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08350e74:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = r5;
    r2 = r2 + r9;
    r0 = r11;
    r0 = ext_08342ba0(r0, r1, r2, r3);
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r11;
    goto L08350e52;
L08350e88:
    *(volatile uint32_t *)((_frame + 968)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r5;
    r1 = 0x060CCCB9u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
    r4 = 0x00000001u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r5;
    goto L08350e52;
    return r0;
}
