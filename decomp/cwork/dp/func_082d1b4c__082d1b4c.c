/*
 * func_082d1b4c — S865 CM4 image, flash 0x082D1B4C, 560 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082d1b4c  push.w {r0, r1, r4, r5, r6, r7, r8, lr}
 *   0x082d1b50  ldrh.w r8, [r0]
 *   0x082d1b54  add.w r6, r8, r0
 *   0x082d1b58  mov r4, r0
 *   0x082d1b5a  ldrb r3, [r6, #1]
 *   0x082d1b5c  and r3, r3, #0xc0
 *   0x082d1b60  cmp r3, #0xc0
 *   0x082d1b62  bne #0x82d1b70
 *   0x082d1b64  ldr r1, [pc, #0x214]
 *   0x082d1b66  ldr r0, [pc, #0x218]
 *   0x082d1b68  movw r2, #0x481
 *   0x082d1b6c  bl #0x8267dd4
 *   0x082d1b70  ldrb r3, [r6, #1]
 *   0x082d1b72  ands r5, r3, #0xc0
 *   0x082d1b76  bne.w #0x82d1d00
 *   0x082d1b7a  ldrb.w r0, [r8, r4]
 *   0x082d1b7e  and r3, r3, #0xf
 *   0x082d1b82  orr.w r0, r0, r3, lsl #8
 *   0x082d1b86  bl #0x82d0d34
 *   0x082d1b8a  mov r7, r0
 *   0x082d1b8c  cbnz r0, #0x82d1bd2
 *   0x082d1b8e  movs r1, #0x13
 *   0x082d1b90  movs r0, #5
 *   0x082d1b92  bl #0x82abd14
 *   0x082d1b96  mov r7, r0
 *   0x082d1b98  cbnz r0, #0x82d1ba4
 *   0x082d1b9a  movs r5, #1
 *   0x082d1b9c  mov r0, r5
 *   0x082d1b9e  add sp, #8
 *   0x082d1ba0  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082d1ba4  ldrh r3, [r0]
 *   0x082d1ba6  ldrb r1, [r6, #1]
 *   0x082d1ba8  ldrb.w r2, [r8, r4]
 *   0x082d1bac  add r3, r0
 *   0x082d1bae  and r1, r1, #0xf
 *   0x082d1bb2  orr.w r2, r2, r1, lsl #8
 *   0x082d1bb6  strh.w r2, [r3, #3]
 *   0x082d1bba  movs r2, #1
 *   0x082d1bbc  strb r2, [r3, #2]
 *   0x082d1bbe  movs r5, #0
 *   0x082d1bc0  mov r0, r4
 *   0x082d1bc2  strb r2, [r3, #5]
 *   0x082d1bc4  strb r5, [r3, #6]
 *   0x082d1bc6  bl #0x8309150
 *   0x082d1bca  mov r0, r7
 *   0x082d1bcc  bl #0x82abc2c
 *   0x082d1bd0  b #0x82d1b9c
 *   0x082d1bd2  movs r2, #0x10
 *   0x082d1bd4  mov r1, r5
 *   0x082d1bd6  adds r0, r4, #4
 *   0x082d1bd8  bl #0x82665c0
 *   0x082d1bdc  ldrh r3, [r4]
 *   0x082d1bde  adds r3, #4
 *   0x082d1be0  uxth r3, r3
 *   0x082d1be2  strh r3, [r4]
 *   0x082d1be4  ldrh r2, [r6, #2]
 *   0x082d1be6  strh r2, [r4, #0x10]
 *   0x082d1be8  ldrb r2, [r6, #1]
 *   0x082d1bea  ubfx r2, r2, #4, #2
 *   0x082d1bee  strb r2, [r4, #8]
 *   0x082d1bf0  ldrb r2, [r6, #1]
 *   0x082d1bf2  ubfx r2, r2, #6, #2
 *   0x082d1bf6  strb r2, [r4, #9]
 *   0x082d1bf8  ldrb r2, [r7]
 *   0x082d1bfa  cmp r2, #0
 *   0x082d1bfc  bne #0x82d1c72
 *   0x082d1bfe  ldrb.w r2, [r7, #0x251]
 *   0x082d1c02  cmp r2, #0
 *   0x082d1c04  bne #0x82d1b8e
 *   0x082d1c06  add r3, r4
 *   0x082d1c08  ldrb r1, [r7, #4]
 *   0x082d1c0a  ldr r5, [pc, #0x178]
 *   0x082d1c0c  strb r1, [r3, #-0x2]
 *   0x082d1c10  ldr r1, [r5, #0x38]
 *   0x082d1c12  cmp r1, #0
 *   0x082d1c14  beq #0x82d1ce8
 *   0x082d1c16  ldrh r3, [r4]
 *   0x082d1c18  add r3, r4
 *   0x082d1c1a  ldrh r0, [r3, #2]
 *   0x082d1c1c  subs r0, #8
 *   0x082d1c1e  cmp r0, #1
 *   0x082d1c20  bhi #0x82d1c64
 *   0x082d1c22  ldrb.w r5, [r5, #0x80]
 *   0x082d1c26  cbnz r5, #0x82d1c58
 *   0x082d1c28  ldrb r2, [r1, #5]
 *   0x082d1c2a  and r2, r2, #0xf0
 *   0x082d1c2e  cmp r2, #0x40
 *   0x082d1c30  beq #0x82d1c58
 *   0x082d1c32  ldrb r2, [r3, #-0x1]
 *   0x082d1c36  bfi r2, r5, #0, #1
 *   0x082d1c3a  strb r2, [r3, #-0x1]
 *   0x082d1c3e  ldrh r3, [r4]
 *   0x082d1c40  add r3, r4
 *   0x082d1c42  movs r1, #6
 *   0x082d1c44  ldrb r2, [r3, #-0x1]
 *   0x082d1c48  bfi r2, r5, #1, #1
 *   0x082d1c4c  strb r2, [r3, #-0x1]
 *   0x082d1c50  mov r0, r4
 *   0x082d1c52  bl #0x82d11a0
 *   0x082d1c56  b #0x82d1b9c
 *   0x082d1c58  ldr r1, [pc, #0x12c]
 *   0x082d1c5a  movs r2, #0
 *   0x082d1c5c  mov r0, r2
 *   0x082d1c5e  bl #0x81fd370
 *   0x082d1c62  b #0x82d1b8e
 *   0x082d1c64  ldrb r3, [r1, #5]
 *   0x082d1c66  and r3, r3, #0xf0
 *   0x082d1c6a  cmp r3, #0x30
 *   0x082d1c6c  bne #0x82d1ce8
 *   0x082d1c6e  ldr r1, [pc, #0x11c]
 *   0x082d1c70  b #0x82d1c5c
 *   0x082d1c72  cmp r2, #1
 *   0x082d1c74  bne #0x82d1cf2
 *   0x082d1c76  ldrb r3, [r7, #0xf]
 *   0x082d1c78  lsls r2, r3, #0x1f
 *   0x082d1c7a  bpl #0x82d1c9c
 *   0x082d1c7c  ldrh r2, [r6, #2]
 *   0x082d1c7e  ldrb r3, [r7, #4]
 *   0x082d1c80  str r2, [sp, #4]
 *   0x082d1c82  ldrb r1, [r6, #1]
 *   0x082d1c84  ldrb.w r2, [r8, r4]
 *   0x082d1c88  and r1, r1, #0xf
 *   0x082d1c8c  orr.w r2, r2, r1, lsl #8
 *   0x082d1c90  str r2, [sp]
 *   0x082d1c92  ldr r1, [pc, #0xfc]
 *   0x082d1c94  movs r2, #3
 *   0x082d1c96  mov r0, r5
 *   0x082d1c98  bl #0x81fd344
 *   0x082d1c9c  ldrb.w r3, [r7, #0xfc]
 *   0x082d1ca0  cmp r3, #1
 *   0x082d1ca2  beq.w #0x82d1b8e
 *   0x082d1ca6  ldrb r3, [r6, #1]
 *   0x082d1ca8  and r2, r3, #0x30
 *   0x082d1cac  lsls r3, r3, #0x1b
 *   0x082d1cae  bmi #0x82d1cbe
 *   0x082d1cb0  ldrh r3, [r6, #2]
 *   0x082d1cb2  cbnz r3, #0x82d1cbe
 *   0x082d1cb4  ldrb r3, [r7, #0xe]
 *   0x082d1cb6  orr r3, r3, #0x80
 *   0x082d1cba  strb r3, [r7, #0xe]
 *   0x082d1cbc  b #0x82d1b8e
 *   0x082d1cbe  cmp r2, #0x10
 *   0x082d1cc0  bne #0x82d1cde
 *   0x082d1cc2  ldrsb.w r3, [r7, #0xe]
 *   0x082d1cc6  cmp r3, #0
 *   0x082d1cc8  bge #0x82d1cde
 *   0x082d1cca  ldrb r3, [r6, #1]
 *   0x082d1ccc  movs r2, #0
 *   0x082d1cce  bfc r3, #4, #2
 *   0x082d1cd2  strb r3, [r6, #1]
 *   0x082d1cd4  strb r2, [r4, #8]
 *   0x082d1cd6  ldrb r3, [r7, #0xe]
 *   0x082d1cd8  bfi r3, r2, #7, #1
 *   0x082d1cdc  strb r3, [r7, #0xe]
 *   0x082d1cde  ldrh r3, [r4]
 *   0x082d1ce0  ldrb r2, [r7, #4]
 *   0x082d1ce2  add r3, r4
 *   0x082d1ce4  strb r2, [r3, #-0x2]
 *   0x082d1ce8  mov r0, r4
 *   0x082d1cea  bl #0x82d1b40
 *   0x082d1cee  movs r5, #0
 *   0x082d1cf0  b #0x82d1b9c
 *   0x082d1cf2  ldr r1, [pc, #0x88]
 *   0x082d1cf4  ldr r0, [pc, #0x88]
 *   0x082d1cf6  movw r2, #0x4dc
 *   0x082d1cfa  bl #0x8267dd4
 *   0x082d1cfe  b #0x82d1b9c
 *   0x082d1d00  cmp r5, #0x40
 *   0x082d1d02  beq #0x82d1d08
 *   0x082d1d04  cmp r5, #0x80
 *   0x082d1d06  bne #0x82d1cee
 *   0x082d1d08  movs r0, #0
 *   0x082d1d0a  bl #0x82d029c
 *   0x082d1d0e  mov r5, r0
 *   0x082d1d10  cbz r0, #0x82d1d50
 *   0x082d1d12  ldrb r3, [r6, #1]
 *   0x082d1d14  ldrb.w r0, [r8, r4]
 *   0x082d1d18  and r3, r3, #0xf
 *   0x082d1d1c  orr.w r0, r0, r3, lsl #8
 *   0x082d1d20  bl #0x82d1868
 *   0x082d1d24  movs r2, #0x10
 *   0x082d1d26  movs r1, #0
 *   0x082d1d28  adds r0, r4, #4
 *   0x082d1d2a  bl #0x82665c0
 *   0x082d1d2e  ldrh r3, [r4]
 *   0x082d1d30  adds r3, #4
 *   0x082d1d32  strh r3, [r4]
 *   0x082d1d34  ldrh r3, [r6, #2]
 *   0x082d1d36  strh r3, [r4, #0x10]
 *   0x082d1d38  ldrb r3, [r6, #1]
 *   0x082d1d3a  ubfx r3, r3, #4, #2
 *   0x082d1d3e  strb r3, [r4, #8]
 *   0x082d1d40  ldrb r3, [r6, #1]
 *   0x082d1d42  ubfx r3, r3, #6, #2
 *   0x082d1d46  strb r3, [r4, #9]
 *   0x082d1d48  mov r0, r4
 *   0x082d1d4a  bl #0x82d1b46
 *   0x082d1d4e  b #0x82d1cee
 *   0x082d1d50  movs r1, #0x13
 *   0x082d1d52  movs r0, #5
 *   0x082d1d54  bl #0x82abd14
 *   0x082d1d58  mov r7, r0
 *   0x082d1d5a  cmp r0, #0
 *   0x082d1d5c  beq.w #0x82d1b9a
 *   0x082d1d60  ldrh r3, [r0]
 *   0x082d1d62  ldrb r1, [r6, #1]
 *   0x082d1d64  ldrb.w r2, [r8, r4]
 *   0x082d1d68  add r3, r0
 *   0x082d1d6a  and r1, r1, #0xf
 *   0x082d1d6e  orr.w r2, r2, r1, lsl #8
 *   0x082d1d72  strh.w r2, [r3, #3]
 *   0x082d1d76  movs r2, #1
 *   0x082d1d78  strb r2, [r3, #2]
 *   0x082d1d7a  b #0x82d1bc0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd370(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d029c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1b40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d1b46(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082d1b4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d1b4c;
L082d1b4c:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r6 = r8 + r0;
    r4 = r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r3 = (r3 & 0x000000C0u);
    { int64_t _d = (int64_t)(r3) - (0x000000C0u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000C0u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1b70;
L082d1b64:
    r1 = 0x083306FBu;
    r0 = 0x0832E881u;
    r2 = 0x0481u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
L082d1b70:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r5 = (r3 & 0x000000C0u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1d00;
L082d1b7a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r4));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_082d0d34(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L082d1bd2;
L082d1b8e:
    r1 = 0x00000013u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r7 = r0;
    if (r0 != 0) goto L082d1ba4;
L082d1b9a:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d1b9c:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082d1ba4:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r4));
    r3 = r3 + r0;
    r1 = (r1 & 0x0000000Fu);
    r2 = (r2 | sh_lsl(r1, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d1bc0:
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint8_t)r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r7;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    goto L082d1b9c;
L082d1bd2:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = (r2 >> 4) & 0x00000003u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = (r2 >> 6) & 0x00000003u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1c72;
L082d1bfe:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 593));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1b8e;
L082d1c06:
    r3 = r3 + r4;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r5 = 0x14242DCCu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2)) = (uint8_t)r1;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d1ce8;
L082d1c16:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r3 + r4;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    { int64_t _d = (int64_t)(r0) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000008u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082d1c64;
L082d1c22:
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 128));
    if (r5 != 0) goto L082d1c58;
L082d1c28:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5));
    r2 = (r2 & 0x000000F0u);
    { int64_t _d = (int64_t)(r2) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000040u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d1c58;
L082d1c32:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -1));
    r2 = (r2 & ~0x00000001u) | ((r5 << 0) & 0x00000001u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -1)) = (uint8_t)r2;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = r3 + r4;
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -1));
    r2 = (r2 & ~0x00000002u) | ((r5 << 1) & 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -1)) = (uint8_t)r2;
    r0 = r4;
    r0 = ext_082d11a0(r0, r1, r2, r3);
    goto L082d1b9c;
L082d1c58:
    r1 = 0x0605D282u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d1c5c:
    r0 = r2;
    r0 = ext_081fd370(r0, r1, r2, r3);
    goto L082d1b8e;
L082d1c64:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5));
    r3 = (r3 & 0x000000F0u);
    { int64_t _d = (int64_t)(r3) - (0x00000030u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000030u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1ce8;
L082d1c6e:
    r1 = 0x0605D248u;
    goto L082d1c5c;
L082d1c72:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1cf2;
L082d1c76:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 15));
    r2 = sh_lsl(r3, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d1c9c;
L082d1c7c:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r2;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r4));
    r1 = (r1 & 0x0000000Fu);
    r2 = (r2 | sh_lsl(r1, 8u));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = 0x060CB0FBu;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_081fd344(r0, r1, r2, r3);
L082d1c9c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 252));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d1b8e;
L082d1ca6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = (r3 & 0x00000030u);
    r3 = sh_lsl(r3, 0x0000001Bu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L082d1cbe;
L082d1cb0:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    if (r3 != 0) goto L082d1cbe;
L082d1cb4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14));
    r3 = (r3 | 0x00000080u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint8_t)r3;
    goto L082d1b8e;
L082d1cbe:
    { int64_t _d = (int64_t)(r2) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000010u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1cde;
L082d1cc2:
    r3 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r7 + 14)));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082d1cde;
L082d1cca:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 &= ~0x00000030u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14));
    r3 = (r3 & ~0x00000080u) | ((r2 << 7) & 0x00000080u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 14)) = (uint8_t)r3;
L082d1cde:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r3 = r3 + r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + -2)) = (uint8_t)r2;
L082d1ce8:
    r0 = r4;
    r0 = ext_082d1b40(r0, r1, r2, r3);
L082d1cee:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d1b9c;
L082d1cf2:
    r1 = 0x083306FBu;
    r0 = 0x0832E881u;
    r2 = 0x04DCu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082d1b9c;
L082d1d00:
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d1d08;
L082d1d04:
    { int64_t _d = (int64_t)(r5) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000080u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d1cee;
L082d1d08:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d029c(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082d1d50;
L082d1d12:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r4));
    r3 = (r3 & 0x0000000Fu);
    r0 = (r0 | sh_lsl(r3, 8u));
    r0 = ext_082d1868(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    { uint64_t _s = (uint64_t)(r3) + (0x00000004u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000004u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r3 = (r3 >> 4) & 0x00000003u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r3 = (r3 >> 6) & 0x00000003u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_082d1b46(r0, r1, r2, r3);
    goto L082d1cee;
L082d1d50:
    r1 = 0x00000013u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d1b9a;
L082d1d60:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r4));
    r3 = r3 + r0;
    r1 = (r1 & 0x0000000Fu);
    r2 = (r2 | sh_lsl(r1, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r2;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    goto L082d1bc0;
    return r0;
}
