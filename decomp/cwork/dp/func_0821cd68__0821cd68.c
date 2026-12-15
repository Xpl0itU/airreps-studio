/*
 * func_0821cd68 — S865 CM4 image, flash 0x0821CD68, 758 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0821cd68  push {r4, r5, r6, lr}
 *   0x0821cd6a  sub sp, #0x40
 *   0x0821cd6c  mov r5, r0
 *   0x0821cd6e  str r1, [sp]
 *   0x0821cd70  mov r3, r0
 *   0x0821cd72  mov r4, r1
 *   0x0821cd74  ldr r0, [pc, #0x2e8]
 *   0x0821cd76  ldr r1, [pc, #0x2ec]
 *   0x0821cd78  movs r2, #2
 *   0x0821cd7a  bl #0x8309260
 *   0x0821cd7e  cmp r5, #0x20
 *   0x0821cd80  beq.w #0x821d046
 *   0x0821cd84  bhi #0x821cd9a
 *   0x0821cd86  cmp r5, #8
 *   0x0821cd88  beq.w #0x821cf30
 *   0x0821cd8c  cmp r5, #0x10
 *   0x0821cd8e  beq.w #0x821cf96
 *   0x0821cd92  cmp r5, #4
 *   0x0821cd94  beq #0x821ce84
 *   0x0821cd96  add sp, #0x40
 *   0x0821cd98  pop {r4, r5, r6, pc}
 *   0x0821cd9a  cmp r5, #0x80
 *   0x0821cd9c  beq.w #0x821d056
 *   0x0821cda0  cmp.w r5, #0x100
 *   0x0821cda4  beq.w #0x821d05a
 *   0x0821cda8  cmp r5, #0x40
 *   0x0821cdaa  bne #0x821cd96
 *   0x0821cdac  ldr r3, [r4]
 *   0x0821cdae  str r3, [sp, #0xc]
 *   0x0821cdb0  add r1, sp, #0xc
 *   0x0821cdb2  movs r0, #0
 *   0x0821cdb4  bl #0x82186b8
 *   0x0821cdb8  movs r2, #0x30
 *   0x0821cdba  mov r4, r0
 *   0x0821cdbc  movs r1, #0
 *   0x0821cdbe  add r0, sp, #0x10
 *   0x0821cdc0  bl #0x82665c0
 *   0x0821cdc4  cbnz r4, #0x821cdd4
 *   0x0821cdc6  ldr r1, [pc, #0x2a0]
 *   0x0821cdc8  movw r2, #0x654
 *   0x0821cdcc  add.w r0, r1, #0x4e
 *   0x0821cdd0  bl #0x8267e20
 *   0x0821cdd4  add r0, sp, #0x10
 *   0x0821cdd6  adds r6, r4, #4
 *   0x0821cdd8  bl #0x821c3a8
 *   0x0821cddc  movs r1, #8
 *   0x0821cdde  mov r0, r6
 *   0x0821cde0  bl #0x822197c
 *   0x0821cde4  cbz r0, #0x821cdee
 *   0x0821cde6  movw r3, #0xffff
 *   0x0821cdea  strh.w r3, [sp, #0x16]
 *   0x0821cdee  movs r3, #2
 *   0x0821cdf0  strb.w r3, [sp, #0x14]
 *   0x0821cdf4  ldr r3, [r4, #0xc]
 *   0x0821cdf6  ldr r5, [pc, #0x274]
 *   0x0821cdf8  lsls r3, r3, #0x1a
 *   0x0821cdfa  it mi
 *   0x0821cdfc  ldrb.w r3, [sp, #0x3b]
 *   0x0821ce00  mov r0, r6
 *   0x0821ce02  itt mi
 *   0x0821ce04  orr r3, r3, #1
 *   0x0821ce08  strb.w r3, [sp, #0x3b]
 *   0x0821ce0c  bl #0x82192c0
 *   0x0821ce10  cmp r0, #1
 *   0x0821ce12  it eq
 *   0x0821ce14  ldrb.w r3, [sp, #0x3b]
 *   0x0821ce18  mov.w r1, #7
 *   0x0821ce1c  it eq
 *   0x0821ce1e  orr r3, r3, #2
 *   0x0821ce22  mov r0, r6
 *   0x0821ce24  it eq
 *   0x0821ce26  strb.w r3, [sp, #0x3b]
 *   0x0821ce2a  bl #0x822197c
 *   0x0821ce2e  cmp r0, #0
 *   0x0821ce30  ite ne
 *   0x0821ce32  movs r3, #2
 *   0x0821ce34  movs r3, #0
 *   0x0821ce36  strb.w r3, [sp, #0x3a]
 *   0x0821ce3a  ldr r0, [r4, #0x60]
 *   0x0821ce3c  bl #0x828dcc4
 *   0x0821ce40  ldrh r3, [r5]
 *   0x0821ce42  strh.w r0, [sp, #0x3c]
 *   0x0821ce46  mvn.w r2, r3, lsl #16
 *   0x0821ce4a  mvn.w r2, r2, lsr #16
 *   0x0821ce4e  str r2, [sp, #0x10]
 *   0x0821ce50  adds r2, r3, #1
 *   0x0821ce52  uxth r2, r2
 *   0x0821ce54  cmp r2, #0
 *   0x0821ce56  beq.w #0x821d050
 *   0x0821ce5a  strh r2, [r5]
 *   0x0821ce5c  ldr r3, [pc, #0x210]
 *   0x0821ce5e  ldrb r2, [r3]
 *   0x0821ce60  ldr r3, [sp, #0x20]
 *   0x0821ce62  add.w r1, r4, #0x4c
 *   0x0821ce66  orr.w r3, r3, r2, lsl #28
 *   0x0821ce6a  add r0, sp, #0x28
 *   0x0821ce6c  movs r2, #0x12
 *   0x0821ce6e  str r3, [sp, #0x20]
 *   0x0821ce70  bl #0x820e4aa
 *   0x0821ce74  add r1, sp, #0x10
 *   0x0821ce76  mov r0, r6
 *   0x0821ce78  bl #0x821c3f4
 *   0x0821ce7c  ldrh r3, [r5]
 *   0x0821ce7e  ldr r1, [pc, #0x1f4]
 *   0x0821ce80  movs r2, #1
 *   0x0821ce82  b #0x821d038
 *   0x0821ce84  ldr r3, [r4]
 *   0x0821ce86  str r3, [sp, #0xc]
 *   0x0821ce88  bl #0x82186b0
 *   0x0821ce8c  add r1, sp, #0xc
 *   0x0821ce8e  mov r5, r0
 *   0x0821ce90  movs r0, #0
 *   0x0821ce92  bl #0x82186b8
 *   0x0821ce96  movs r2, #0x30
 *   0x0821ce98  mov r4, r0
 *   0x0821ce9a  movs r1, #0
 *   0x0821ce9c  add r0, sp, #0x10
 *   0x0821ce9e  bl #0x82665c0
 *   0x0821cea2  cbnz r4, #0x821ceb2
 *   0x0821cea4  ldr r1, [pc, #0x1d0]
 *   0x0821cea6  movw r2, #0x5be
 *   0x0821ceaa  add.w r0, r1, #0x4e
 *   0x0821ceae  bl #0x8267e20
 *   0x0821ceb2  add r0, sp, #0x10
 *   0x0821ceb4  bl #0x821c3a8
 *   0x0821ceb8  movs r3, #2
 *   0x0821ceba  strb.w r3, [sp, #0x14]
 *   0x0821cebe  ldrb r3, [r5, #0xa]
 *   0x0821cec0  strb.w r3, [sp, #0x15]
 *   0x0821cec4  bl #0x8218d7c
 *   0x0821cec8  str r0, [sp, #0x24]
 *   0x0821ceca  ldr r3, [r4, #0xc]
 *   0x0821cecc  lsls r0, r3, #0x1a
 *   0x0821cece  it mi
 *   0x0821ced0  ldrb.w r3, [sp, #0x3b]
 *   0x0821ced4  add.w r5, r4, #4
 *   0x0821ced8  it mi
 *   0x0821ceda  orr r3, r3, #1
 *   0x0821cede  mov r0, r5
 *   0x0821cee0  it mi
 *   0x0821cee2  strb.w r3, [sp, #0x3b]
 *   0x0821cee6  bl #0x82192c0
 *   0x0821ceea  movs r1, #7
 *   0x0821ceec  mov r6, r0
 *   0x0821ceee  mov r0, r5
 *   0x0821cef0  bl #0x822197c
 *   0x0821cef4  cbnz r0, #0x821cefa
 *   0x0821cef6  cmp r6, #1
 *   0x0821cef8  bne #0x821cf00
 *   0x0821cefa  movs r3, #2
 *   0x0821cefc  strb.w r3, [sp, #0x3a]
 *   0x0821cf00  movw r3, #0xbabc
 *   0x0821cf04  str r3, [sp, #0x20]
 *   0x0821cf06  ldr r0, [r4, #0x60]
 *   0x0821cf08  bl #0x828dcc4
 *   0x0821cf0c  movs r2, #0x12
 *   0x0821cf0e  strh.w r0, [sp, #0x3c]
 *   0x0821cf12  add.w r1, r4, #0x4c
 *   0x0821cf16  add r0, sp, #0x28
 *   0x0821cf18  bl #0x820e4aa
 *   0x0821cf1c  add r1, sp, #0x10
 *   0x0821cf1e  mov r0, r5
 *   0x0821cf20  bl #0x821c3f4
 *   0x0821cf24  ldr r1, [pc, #0x154]
 *   0x0821cf26  movs r2, #0
 *   0x0821cf28  ldr r0, [pc, #0x134]
 *   0x0821cf2a  bl #0x8309260
 *   0x0821cf2e  b #0x821cd96
 *   0x0821cf30  ldr r3, [r4]
 *   0x0821cf32  str r3, [sp, #0xc]
 *   0x0821cf34  add r1, sp, #0xc
 *   0x0821cf36  movs r0, #0
 *   0x0821cf38  bl #0x82186b8
 *   0x0821cf3c  movs r2, #0x30
 *   0x0821cf3e  mov r4, r0
 *   0x0821cf40  movs r1, #0
 *   0x0821cf42  add r0, sp, #0x10
 *   0x0821cf44  bl #0x82665c0
 *   0x0821cf48  cbnz r4, #0x821cf58
 *   0x0821cf4a  ldr r1, [pc, #0x134]
 *   0x0821cf4c  movw r2, #0x5e2
 *   0x0821cf50  add.w r0, r1, #0x4e
 *   0x0821cf54  bl #0x8267e20
 *   0x0821cf58  movs r3, #1
 *   0x0821cf5a  strb.w r3, [sp, #0x14]
 *   0x0821cf5e  movw r3, #0xbabb
 *   0x0821cf62  str r3, [sp, #0x20]
 *   0x0821cf64  ldr r3, [r4, #0xc]
 *   0x0821cf66  lsls r1, r3, #0x1a
 *   0x0821cf68  it mi
 *   0x0821cf6a  ldrb.w r3, [sp, #0x3b]
 *   0x0821cf6e  mov.w r2, #0x12
 *   0x0821cf72  it mi
 *   0x0821cf74  orr r3, r3, #1
 *   0x0821cf78  add.w r1, r4, #0x4c
 *   0x0821cf7c  add r0, sp, #0x28
 *   0x0821cf7e  it mi
 *   0x0821cf80  strb.w r3, [sp, #0x3b]
 *   0x0821cf84  bl #0x820e4aa
 *   0x0821cf88  add r1, sp, #0x10
 *   0x0821cf8a  adds r0, r4, #4
 *   0x0821cf8c  bl #0x821c3f4
 *   0x0821cf90  ldr r1, [pc, #0xf0]
 *   0x0821cf92  movs r2, #0
 *   0x0821cf94  b #0x821cf28
 *   0x0821cf96  ldr r3, [r4]
 *   0x0821cf98  str r3, [sp, #0xc]
 *   0x0821cf9a  movs r2, #0x30
 *   0x0821cf9c  movs r1, #0
 *   0x0821cf9e  add r0, sp, #0x10
 *   0x0821cfa0  bl #0x82665c0
 *   0x0821cfa4  add r1, sp, #0xc
 *   0x0821cfa6  movs r0, #0
 *   0x0821cfa8  bl #0x82186b8
 *   0x0821cfac  mov r5, r0
 *   0x0821cfae  bl #0x82186b0
 *   0x0821cfb2  mov r4, r0
 *   0x0821cfb4  cbnz r5, #0x821cfc4
 *   0x0821cfb6  ldr r1, [pc, #0xd0]
 *   0x0821cfb8  movw r2, #0x604
 *   0x0821cfbc  add.w r0, r1, #0x4e
 *   0x0821cfc0  bl #0x8267e20
 *   0x0821cfc4  ldr r3, [r4, #0x20]
 *   0x0821cfc6  str r3, [sp, #0x20]
 *   0x0821cfc8  ldr r3, [r4, #0x14]
 *   0x0821cfca  str r3, [sp, #0x1c]
 *   0x0821cfcc  ldrh r2, [r4, #0x18]
 *   0x0821cfce  ldrh.w r3, [sp, #0x1a]
 *   0x0821cfd2  bfi r3, r2, #4, #0xc
 *   0x0821cfd6  strh.w r3, [sp, #0x1a]
 *   0x0821cfda  ldr r3, [r4, #0x1c]
 *   0x0821cfdc  strh.w r3, [sp, #0x16]
 *   0x0821cfe0  movs r3, #0xff
 *   0x0821cfe2  strb.w r3, [sp, #0x14]
 *   0x0821cfe6  bl #0x82e6dd4
 *   0x0821cfea  strh.w r0, [sp, #0x18]
 *   0x0821cfee  ldrb r3, [r4, #0xa]
 *   0x0821cff0  strb.w r3, [sp, #0x15]
 *   0x0821cff4  ldr r3, [r4, #0x10]
 *   0x0821cff6  ldr r4, [pc, #0x94]
 *   0x0821cff8  adds r2, r3, #1
 *   0x0821cffa  ldrb.w r2, [sp, #0x1a]
 *   0x0821cffe  it eq
 *   0x0821d000  movs r3, #0
 *   0x0821d002  bfi r2, r3, #0, #4
 *   0x0821d006  strb.w r2, [sp, #0x1a]
 *   0x0821d00a  add.w r1, r5, #0x4c
 *   0x0821d00e  movs r2, #0x12
 *   0x0821d010  add r0, sp, #0x28
 *   0x0821d012  bl #0x820e4aa
 *   0x0821d016  ldrh r3, [r4]
 *   0x0821d018  mvn.w r2, r3, lsl #15
 *   0x0821d01c  mvn.w r2, r2, lsr #15
 *   0x0821d020  str r2, [sp, #0x10]
 *   0x0821d022  adds r2, r3, #1
 *   0x0821d024  uxth r2, r2
 *   0x0821d026  cbz r2, #0x821d040
 *   0x0821d028  strh r2, [r4]
 *   0x0821d02a  add r1, sp, #0x10
 *   0x0821d02c  adds r0, r5, #4
 *   0x0821d02e  bl #0x821c3f4
 *   0x0821d032  ldrh r3, [r4]
 *   0x0821d034  ldr r1, [pc, #0x58]
 *   0x0821d036  movs r2, #1
 *   0x0821d038  ldr r0, [pc, #0x24]
 *   0x0821d03a  bl #0x8309260
 *   0x0821d03e  b #0x821cd96
 *   0x0821d040  adds r3, #2
 *   0x0821d042  strh r3, [r4]
 *   0x0821d044  b #0x821d02a
 *   0x0821d046  movs r1, #0
 *   0x0821d048  ldr r0, [r4]
 *   0x0821d04a  bl #0x821c4d8
 *   0x0821d04e  b #0x821cd96
 *   0x0821d050  adds r3, #2
 *   0x0821d052  strh r3, [r5]
 *   0x0821d054  b #0x821ce5c
 *   0x0821d056  movs r1, #0xff
 *   0x0821d058  b #0x821d048
 *   0x0821d05a  movs r1, #0xfe
 *   0x0821d05c  b #0x821d048
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08218d7c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082192c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821c3a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821c3f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821c4d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0822197c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828dcc4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e6dd4(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_0821cd68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0821cd68;
L0821cd68:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r1;
    r3 = r0;
    r4 = r1;
    r0 = 0x08339484u;
    r1 = 0x0607FF9Eu;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821d046;
L0821cd84:
    if ((fC && !fZ)) goto L0821cd9a;
L0821cd86:
    { int64_t _d = (int64_t)(r5) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000008u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821cf30;
L0821cd8c:
    { int64_t _d = (int64_t)(r5) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000010u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821cf96;
L0821cd92:
    { int64_t _d = (int64_t)(r5) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000004u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821ce84;
L0821cd96:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821cd9a:
    { int64_t _d = (int64_t)(r5) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000080u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821d056;
L0821cda0:
    { int64_t _d = (int64_t)(r5) - (0x00000100u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000100u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821d05a;
L0821cda8:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821cd96;
L0821cdac:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    if (r4 != 0) goto L0821cdd4;
L0821cdc6:
    r1 = 0x060801FAu;
    r2 = 0x0654u;
    r0 = r1 + 0x0000004Eu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821cdd4:
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = ext_0821c3a8(r0, r1, r2, r3);
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_0822197c(r0, r1, r2, r3);
    if (r0 == 0) goto L0821cdee;
L0821cde6:
    r3 = 0xFFFFu;
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r3;
L0821cdee:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r5 = 0x1420733Cu;
    r3 = sh_lsl(r3, 0x0000001Au);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = *(volatile uint8_t *)((_frame + 1003));
    }
    r0 = r6;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = (r3 | 0x00000001u);
    }
    if (fN) {
        *(volatile uint8_t *)((_frame + 1003)) = (uint8_t)r3;
    }
    r0 = ext_082192c0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = *(volatile uint8_t *)((_frame + 1003));
    }
    r1 = 0x00000007u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = (r3 | 0x00000002u);
    }
    r0 = r6;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        *(volatile uint8_t *)((_frame + 1003)) = (uint8_t)r3;
    }
    r0 = ext_0822197c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000002u;
    }
    if (fZ) {
        r3 = 0x00000000u;
    }
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96));
    r0 = ext_0828dcc4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r0;
    r2 = ~sh_lsl(r3, 16u);
    r2 = ~sh_lsr(r2, 16u);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821d050;
L0821ce5a:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5)) = (uint16_t)r2;
L0821ce5c:
    r3 = 0x1423315Du;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = *(volatile uint32_t *)((_frame + 976));
    r1 = r4 + 0x0000004Cu;
    r3 = (r3 | sh_lsl(r2, 28u));
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = r6;
    r0 = ext_0821c3f4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5));
    r1 = 0x06080251u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821d038;
L0821ce84:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r0 = ext_082186b0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r5 = r0;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    if (r4 != 0) goto L0821ceb2;
L0821cea4:
    r1 = 0x0607FFF8u;
    r2 = 0x05BEu;
    r0 = r1 + 0x0000004Eu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821ceb2:
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = ext_0821c3a8(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint8_t *)((_frame + 965)) = (uint8_t)r3;
    r0 = ext_08218d7c(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = sh_lsl(r3, 0x0000001Au);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = *(volatile uint8_t *)((_frame + 1003));
    }
    r5 = r4 + 0x00000004u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = (r3 | 0x00000001u);
    }
    r0 = r5;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        *(volatile uint8_t *)((_frame + 1003)) = (uint8_t)r3;
    }
    r0 = ext_082192c0(r0, r1, r2, r3);
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r0;
    r0 = r5;
    r0 = ext_0822197c(r0, r1, r2, r3);
    if (r0 != 0) goto L0821cefa;
L0821cef6:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821cf00;
L0821cefa:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 1002)) = (uint8_t)r3;
L0821cf00:
    r3 = 0xBABCu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 96));
    r0 = ext_0828dcc4(r0, r1, r2, r3);
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 1004)) = (uint16_t)r0;
    r1 = r4 + 0x0000004Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = r5;
    r0 = ext_0821c3f4(r0, r1, r2, r3);
    r1 = 0x0608004Fu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821cf28:
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0821cd96;
L0821cf30:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    if (r4 != 0) goto L0821cf58;
L0821cf4a:
    r1 = 0x0608009Cu;
    r2 = 0x05E2u;
    r0 = r1 + 0x0000004Eu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821cf58:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    r3 = 0xBABBu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r1 = sh_lsl(r3, 0x0000001Au);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = *(volatile uint8_t *)((_frame + 1003));
    }
    r2 = 0x00000012u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = (r3 | 0x00000001u);
    }
    r1 = r4 + 0x0000004Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        *(volatile uint8_t *)((_frame + 1003)) = (uint8_t)r3;
    }
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0821c3f4(r0, r1, r2, r3);
    r1 = 0x060800F3u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821cf28;
L0821cf96:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r3;
    r2 = 0x00000030u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x0000000Cu;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082186b8(r0, r1, r2, r3);
    r5 = r0;
    r0 = ext_082186b0(r0, r1, r2, r3);
    r4 = r0;
    if (r5 != 0) goto L0821cfc4;
L0821cfb6:
    r1 = 0x06080142u;
    r2 = 0x0604u;
    r0 = r1 + 0x0000004Eu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L0821cfc4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 32));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = *(volatile uint16_t *)((_frame + 970));
    r3 = (r3 & ~0x0000FFF0u) | ((r2 << 4) & 0x0000FFF0u);
    *(volatile uint16_t *)((_frame + 970)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 28));
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r3;
    r3 = 0x000000FFu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    r0 = ext_082e6dd4(r0, r1, r2, r3);
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint8_t *)((_frame + 965)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r4 = 0x1420733Eu;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = *(volatile uint8_t *)((_frame + 970));
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000000u;
    }
    r2 = (r2 & ~0x0000000Fu) | ((r3 << 0) & 0x0000000Fu);
    *(volatile uint8_t *)((_frame + 970)) = (uint8_t)r2;
    r1 = r5 + 0x0000004Cu;
    r2 = 0x00000012u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000028u;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = ~sh_lsl(r3, 15u);
    r2 = ~sh_lsr(r2, 15u);
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r2;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = r2 & 0xFFFFu;
    if (r2 == 0) goto L0821d040;
L0821d028:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r2;
L0821d02a:
    r1 = (uint32_t)(uintptr_t)(_frame + 944) + 0x00000010u;
    { uint64_t _s = (uint64_t)(r5) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0821c3f4(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x06080199u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821d038:
    r0 = 0x08339484u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0821cd96;
L0821d040:
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r3;
    goto L0821d02a;
L0821d046:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821d048:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_0821c4d8(r0, r1, r2, r3);
    goto L0821cd96;
L0821d050:
    { uint64_t _s = (uint64_t)(r3) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5)) = (uint16_t)r3;
    goto L0821ce5c;
L0821d056:
    r1 = 0x000000FFu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821d048;
L0821d05a:
    r1 = 0x000000FEu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821d048;
    return r0;
}
