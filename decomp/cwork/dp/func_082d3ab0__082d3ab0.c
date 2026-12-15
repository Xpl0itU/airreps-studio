/*
 * func_082d3ab0 — S865 CM4 image, flash 0x082D3AB0, 736 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082d3ab0  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082d3ab4  sub sp, #0x5c
 *   0x082d3ab6  cmp r1, #1
 *   0x082d3ab8  mov r4, r0
 *   0x082d3aba  str r1, [sp, #4]
 *   0x082d3abc  bne #0x82d3b3a
 *   0x082d3abe  ldrh.w r5, [r0, #0x5a]
 *   0x082d3ac2  ldrh.w r6, [r0, #0x58]
 *   0x082d3ac6  cmp r5, #2
 *   0x082d3ac8  itte ls
 *   0x082d3aca  lsls r5, r5, #1
 *   0x082d3acc  uxth r5, r5
 *   0x082d3ace  movs r5, #4
 *   0x082d3ad0  add.w sl, sp, #0x1c
 *   0x082d3ad4  movs r2, #0x3c
 *   0x082d3ad6  movs r1, #0
 *   0x082d3ad8  mov r0, sl
 *   0x082d3ada  movs r7, #0
 *   0x082d3adc  ldr.w fp, [pc, #0x2b0]
 *   0x082d3ae0  bl #0x82665c0
 *   0x082d3ae4  mov r4, r7
 *   0x082d3ae6  movs r2, #0xc
 *   0x082d3ae8  cmp r7, #8
 *   0x082d3aea  bne #0x82d3b74
 *   0x082d3aec  cmp r6, #0xc
 *   0x082d3aee  ldr.w fp, [pc, #0x2a4]
 *   0x082d3af2  mov r7, r6
 *   0x082d3af4  mov.w r8, #0
 *   0x082d3af8  it hs
 *   0x082d3afa  movs r7, #0xc
 *   0x082d3afc  mov.w sb, #6
 *   0x082d3b00  uxtb.w r3, r8
 *   0x082d3b04  cmp r4, r3
 *   0x082d3b06  bhi.w #0x82d3c6a
 *   0x082d3b0a  cmp r4, #1
 *   0x082d3b0c  bhi.w #0x82d3d02
 *   0x082d3b10  cmp r4, #0
 *   0x082d3b12  beq.w #0x82d3d8c
 *   0x082d3b16  cmp r4, #1
 *   0x082d3b18  bne.w #0x82d3d7a
 *   0x082d3b1c  ldr r3, [sp, #4]
 *   0x082d3b1e  cmp r3, #1
 *   0x082d3b20  bne.w #0x82d3d10
 *   0x082d3b24  ldrh.w r0, [sp, #0x1c]
 *   0x082d3b28  ldrh.w r3, [sp, #0x1e]
 *   0x082d3b2c  add r0, r3
 *   0x082d3b2e  sdiv r5, r0, r7
 *   0x082d3b32  mls r0, r7, r5, r0
 *   0x082d3b36  uxth r0, r0
 *   0x082d3b38  b #0x82d3d28
 *   0x082d3b3a  ldr r3, [sp, #4]
 *   0x082d3b3c  cmp r3, #2
 *   0x082d3b3e  bne #0x82d3b6c
 *   0x082d3b40  ldr.w r3, [r0, #0x2ac]
 *   0x082d3b44  ldrb r2, [r3]
 *   0x082d3b46  cmp r2, #3
 *   0x082d3b48  bne #0x82d3b66
 *   0x082d3b4a  ldrb r0, [r3, #0x12]
 *   0x082d3b4c  ldrb r6, [r3, #0x13]
 *   0x082d3b4e  bl #0x82c07d4
 *   0x082d3b52  mov r5, r0
 *   0x082d3b54  mov r0, r6
 *   0x082d3b56  bl #0x82c07d4
 *   0x082d3b5a  ldr.w r3, [r4, #0x2ac]
 *   0x082d3b5e  add r0, r5
 *   0x082d3b60  ldrb r6, [r3, #0xe]
 *   0x082d3b62  uxth r5, r0
 *   0x082d3b64  b #0x82d3ad0
 *   0x082d3b66  ldrb r6, [r3, #0xd]
 *   0x082d3b68  ldr r5, [sp, #4]
 *   0x082d3b6a  b #0x82d3ad0
 *   0x082d3b6c  movs r5, #0
 *   0x082d3b6e  movw r6, #0xffff
 *   0x082d3b72  b #0x82d3ad0
 *   0x082d3b74  mul r1, r2, r7
 *   0x082d3b78  ldr.w r3, [r1, fp]
 *   0x082d3b7c  cmp r3, #0
 *   0x082d3b7e  beq #0x82d3c3e
 *   0x082d3b80  ldrb r0, [r3]
 *   0x082d3b82  cmp r0, #0
 *   0x082d3b84  bne #0x82d3c3e
 *   0x082d3b86  ldrb r0, [r3, #5]
 *   0x082d3b88  cmp r0, #0
 *   0x082d3b8a  bne #0x82d3c3e
 *   0x082d3b8c  add r1, fp
 *   0x082d3b8e  ldrb r1, [r1, #4]
 *   0x082d3b90  lsls r0, r1, #0x1f
 *   0x082d3b92  bpl #0x82d3bd6
 *   0x082d3b94  movs r1, #6
 *   0x082d3b96  add.w lr, sp, #0x58
 *   0x082d3b9a  ldrh.w r0, [r3, #0x5a]
 *   0x082d3b9e  ldrh.w r8, [r3, #0x5e]
 *   0x082d3ba2  ldrh.w ip, [r3, #0x58]
 *   0x082d3ba6  mla lr, r1, r4, lr
 *   0x082d3baa  cmp r0, #2
 *   0x082d3bac  strh r8, [lr, #-0x3c]
 *   0x082d3bb0  add.w lr, sp, #0x58
 *   0x082d3bb4  it ls
 *   0x082d3bb6  lsls r0, r0, #1
 *   0x082d3bb8  mla r1, r1, r4, lr
 *   0x082d3bbc  ite ls
 *   0x082d3bbe  uxth r0, r0
 *   0x082d3bc0  movs r0, #4
 *   0x082d3bc2  strh r0, [r1, #-0x3a]
 *   0x082d3bc6  movs r0, #1
 *   0x082d3bc8  cmp r6, ip
 *   0x082d3bca  add r4, r0
 *   0x082d3bcc  strb r0, [r1, #-0x38]
 *   0x082d3bd0  it hs
 *   0x082d3bd2  mov r6, ip
 *   0x082d3bd4  uxtb r4, r4
 *   0x082d3bd6  mla r1, r2, r7, fp
 *   0x082d3bda  ldrb r1, [r1, #4]
 *   0x082d3bdc  lsls r1, r1, #0x1e
 *   0x082d3bde  bpl #0x82d3c3e
 *   0x082d3be0  ldr.w ip, [r3, #0x2ac]
 *   0x082d3be4  cmp.w ip, #0
 *   0x082d3be8  beq #0x82d3c3e
 *   0x082d3bea  ldrb.w r0, [ip]
 *   0x082d3bee  cmp r0, #3
 *   0x082d3bf0  bne #0x82d3c42
 *   0x082d3bf2  ldrb.w r3, [ip, #0xe]
 *   0x082d3bf6  str r3, [sp, #8]
 *   0x082d3bf8  mov.w r8, #6
 *   0x082d3bfc  add r3, sp, #0x58
 *   0x082d3bfe  mla r8, r8, r4, r3
 *   0x082d3c02  ldrb.w r1, [ip, #0x13]
 *   0x082d3c06  ldrb.w r0, [ip, #0x12]
 *   0x082d3c0a  ldrb.w ip, [ip, #0xf]
 *   0x082d3c0e  strh ip, [r8, #-0x3c]
 *   0x082d3c12  str r1, [sp, #0xc]
 *   0x082d3c14  bl #0x82c07d4
 *   0x082d3c18  ldr r1, [sp, #0xc]
 *   0x082d3c1a  mov sb, r0
 *   0x082d3c1c  mov r0, r1
 *   0x082d3c1e  bl #0x82c07d4
 *   0x082d3c22  movs r1, #2
 *   0x082d3c24  add r0, sb
 *   0x082d3c26  ldr r3, [sp, #8]
 *   0x082d3c28  strh r0, [r8, #-0x3a]
 *   0x082d3c2c  strb r1, [r8, #-0x38]
 *   0x082d3c30  movs r2, #0xc
 *   0x082d3c32  cmp r6, r3
 *   0x082d3c34  add.w r4, r4, #1
 *   0x082d3c38  it hs
 *   0x082d3c3a  mov r6, r3
 *   0x082d3c3c  uxtb r4, r4
 *   0x082d3c3e  adds r7, #1
 *   0x082d3c40  b #0x82d3ae8
 *   0x082d3c42  cmp r0, #2
 *   0x082d3c44  bne #0x82d3c66
 *   0x082d3c46  movs r1, #6
 *   0x082d3c48  add.w lr, sp, #0x58
 *   0x082d3c4c  mla r1, r1, r4, lr
 *   0x082d3c50  ldrb.w r3, [ip, #0xd]
 *   0x082d3c54  ldrb.w ip, [ip, #0xe]
 *   0x082d3c58  strh ip, [r1, #-0x3c]
 *   0x082d3c5c  strh r0, [r1, #-0x3a]
 *   0x082d3c60  strb r0, [r1, #-0x38]
 *   0x082d3c64  b #0x82d3c32
 *   0x082d3c66  movs r3, #0
 *   0x082d3c68  b #0x82d3c32
 *   0x082d3c6a  cbz r6, #0x82d3c86
 *   0x082d3c6c  mul r2, sb, r8
 *   0x082d3c70  ldrh.w r1, [sl, r2]
 *   0x082d3c74  udiv r3, r1, r7
 *   0x082d3c78  mls r3, r7, r3, r1
 *   0x082d3c7c  strh.w r3, [sl, r2]
 *   0x082d3c80  add.w r8, r8, #1
 *   0x082d3c84  b #0x82d3b00
 *   0x082d3c86  mov r2, r6
 *   0x082d3c88  mov r1, fp
 *   0x082d3c8a  mov r0, r6
 *   0x082d3c8c  bl #0x81fd344
 *   0x082d3c90  b #0x82d3c80
 *   0x082d3c92  mul r6, sb, r2
 *   0x082d3c96  add r1, sp, #0x58
 *   0x082d3c98  mla r2, r2, sb, sb
 *   0x082d3c9c  add r0, sp, #0x58
 *   0x082d3c9e  add r1, r6
 *   0x082d3ca0  add r2, r0
 *   0x082d3ca2  ldrh r1, [r1, #-0x3c]
 *   0x082d3ca6  ldrh r2, [r2, #-0x3c]
 *   0x082d3caa  cmp r1, r2
 *   0x082d3cac  bls #0x82d3cdc
 *   0x082d3cae  str r3, [sp, #0xc]
 *   0x082d3cb0  add r3, sp, #0x1c
 *   0x082d3cb2  add.w fp, r3, r6
 *   0x082d3cb6  movs r2, #6
 *   0x082d3cb8  mov r1, fp
 *   0x082d3cba  add r0, sp, #0x14
 *   0x082d3cbc  bl #0x8309de0
 *   0x082d3cc0  adds r6, #6
 *   0x082d3cc2  add r3, sp, #0x1c
 *   0x082d3cc4  add r6, r3
 *   0x082d3cc6  movs r2, #6
 *   0x082d3cc8  mov r1, r6
 *   0x082d3cca  mov r0, fp
 *   0x082d3ccc  bl #0x8309de0
 *   0x082d3cd0  movs r2, #6
 *   0x082d3cd2  add r1, sp, #0x14
 *   0x082d3cd4  mov r0, r6
 *   0x082d3cd6  bl #0x8309de0
 *   0x082d3cda  ldr r3, [sp, #0xc]
 *   0x082d3cdc  add.w sl, sl, #1
 *   0x082d3ce0  uxtb.w r2, sl
 *   0x082d3ce4  cmp r2, r3
 *   0x082d3ce6  blt #0x82d3c92
 *   0x082d3ce8  add.w r8, r8, #1
 *   0x082d3cec  ldr r2, [sp, #8]
 *   0x082d3cee  uxtb.w r3, r8
 *   0x082d3cf2  cmp r3, r2
 *   0x082d3cf4  bge.w #0x82d3b10
 *   0x082d3cf8  subs r3, r4, r3
 *   0x082d3cfa  mov.w sl, #0
 *   0x082d3cfe  subs r3, #1
 *   0x082d3d00  b #0x82d3ce0
 *   0x082d3d02  subs r3, r4, #1
 *   0x082d3d04  mov.w r8, #0
 *   0x082d3d08  str r3, [sp, #8]
 *   0x082d3d0a  mov.w sb, #6
 *   0x082d3d0e  b #0x82d3cec
 *   0x082d3d10  ldr r3, [sp, #4]
 *   0x082d3d12  cmp r3, #2
 *   0x082d3d14  bne #0x82d3d8c
 *   0x082d3d16  ldrh.w r0, [sp, #0x1c]
 *   0x082d3d1a  add r0, r7
 *   0x082d3d1c  subs r5, r0, r5
 *   0x082d3d1e  sdiv r0, r5, r7
 *   0x082d3d22  mls r5, r7, r0, r5
 *   0x082d3d26  uxth r0, r5
 *   0x082d3d28  add sp, #0x5c
 *   0x082d3d2a  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x082d3d2e  subs r3, r2, #1
 *   0x082d3d30  uxtb r3, r3
 *   0x082d3d32  b #0x82d3d42
 *   0x082d3d34  adds r2, #1
 *   0x082d3d36  uxtb r3, r2
 *   0x082d3d38  cmp r4, r3
 *   0x082d3d3a  bls #0x82d3d28
 *   0x082d3d3c  cmp r3, #0
 *   0x082d3d3e  bne #0x82d3d2e
 *   0x082d3d40  mov r3, r6
 *   0x082d3d42  add r1, sp, #0x58
 *   0x082d3d44  mla r3, ip, r3, r1
 *   0x082d3d48  ldrh r0, [r3, #-0x3c]
 *   0x082d3d4c  ldrh r3, [r3, #-0x3a]
 *   0x082d3d50  add r0, r3
 *   0x082d3d52  mul r3, ip, r2
 *   0x082d3d56  uxth r0, r0
 *   0x082d3d58  ldrh.w r3, [r3, lr]
 *   0x082d3d5c  adds r1, r3, r7
 *   0x082d3d5e  subs r1, r1, r0
 *   0x082d3d60  cmp r1, #0
 *   0x082d3d62  ble #0x82d3d34
 *   0x082d3d64  cmp r5, r1
 *   0x082d3d66  bgt #0x82d3d34
 *   0x082d3d68  ldr r2, [sp, #4]
 *   0x082d3d6a  cmp r2, #2
 *   0x082d3d6c  ittt eq
 *   0x082d3d6e  subs r0, r7, r5
 *   0x082d3d70  adds r0, r0, r3
 *   0x082d3d72  uxth r0, r0
 *   0x082d3d74  udiv r5, r0, r7
 *   0x082d3d78  b #0x82d3b32
 *   0x082d3d7a  movs r2, #0
 *   0x082d3d7c  subs r6, r4, #1
 *   0x082d3d7e  mov r0, r2
 *   0x082d3d80  uxtb r6, r6
 *   0x082d3d82  mov.w ip, #6
 *   0x082d3d86  add.w lr, sp, #0x1c
 *   0x082d3d8a  b #0x82d3d36
 *   0x082d3d8c  movs r0, #0
 *   0x082d3d8e  b #0x82d3d28
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c07d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082d3ab0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082d3ab0;
L082d3ab0:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r0;
    *(volatile uint32_t *)((_frame + 900)) = (uint32_t)r1;
    if (!fZ) goto L082d3b3a;
L082d3abe:
    r5 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 90));
    r6 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 88));
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itte: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r5 = r5 << (0x00000001u & 0xFFu);
    }
    if ((!fC || fZ)) {
        r5 = r5 & 0xFFFFu;
    }
    if ((fC && !fZ)) {
        r5 = 0x00000004u;
    }
L082d3ad0:
    r10 = (uint32_t)(uintptr_t)(_frame + 896) + 0x0000001Cu;
    r2 = 0x0000003Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r10;
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = 0x14244CA8u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r4 = r7;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d3ae8:
    { int64_t _d = (int64_t)(r7) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000008u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d3b74;
L082d3aec:
    { int64_t _d = (int64_t)(r6) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x0000000Cu)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r11 = 0x060CB490u;
    r7 = r6;
    r8 = 0x00000000u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r7 = 0x0000000Cu;
    }
    r9 = 0x00000006u;
L082d3b00:
    r3 = r8 & 0xFFu;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082d3c6a;
L082d3b0a:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082d3d02;
L082d3b10:
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d3d8c;
L082d3b16:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d3d7a;
L082d3b1c:
    r3 = *(volatile uint32_t *)((_frame + 900));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d3d10;
L082d3b24:
    r0 = *(volatile uint16_t *)((_frame + 924));
    r3 = *(volatile uint16_t *)((_frame + 926));
    r0 = r0 + r3;
    r5 = (uint32_t)(r7 == 0 ? 0 : ((int32_t)r0 == (-2147483647 - 1) && (int32_t)r7 == -1) ? (-2147483647 - 1) : (int32_t)r0 / (int32_t)r7);
L082d3b32:
    r0 = r0 - r7 * r5;
    r0 = r0 & 0xFFFFu;
    goto L082d3d28;
L082d3b3a:
    r3 = *(volatile uint32_t *)((_frame + 900));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d3b6c;
L082d3b40:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 684));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d3b66;
L082d3b4a:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 18));
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 19));
    r0 = ext_082c07d4(r0, r1, r2, r3);
    r5 = r0;
    r0 = r6;
    r0 = ext_082c07d4(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 684));
    r0 = r0 + r5;
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 14));
    r5 = r0 & 0xFFFFu;
    goto L082d3ad0;
L082d3b66:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13));
    r5 = *(volatile uint32_t *)((_frame + 900));
    goto L082d3ad0;
L082d3b6c:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0xFFFFu;
    goto L082d3ad0;
L082d3b74:
    r1 = r2 * r7;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + r11));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d3c3e;
L082d3b80:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d3c3e;
L082d3b86:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d3c3e;
L082d3b8c:
    r1 = r1 + r11;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r0 = sh_lsl(r1, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d3bd6;
L082d3b94:
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000058u;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 90));
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 94));
    r12 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 88));
    lr_ = r1 * r4 + lr_;
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)lr_ + -60)) = (uint16_t)r8;
    lr_ = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000058u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r0 = r0 << (0x00000001u & 0xFFu);
    }
    r1 = r1 * r4 + lr_;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r0 = r0 & 0xFFFFu;
    }
    if ((fC && !fZ)) {
        r0 = 0x00000004u;
    }
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + -58)) = (uint16_t)r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r6) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r12)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + -56)) = (uint8_t)r0;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = r12;
    }
    r4 = r4 & 0xFFu;
L082d3bd6:
    r1 = r2 * r7 + r11;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r1 = sh_lsl(r1, 0x0000001Eu);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082d3c3e;
L082d3be0:
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 684));
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082d3c3e;
L082d3bea:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12));
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d3c42;
L082d3bf2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 14));
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r8 = 0x00000006u;
    r3 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000058u;
    r8 = r8 * r4 + r3;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 19));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 18));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 15));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + -60)) = (uint16_t)r12;
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r1;
    r0 = ext_082c07d4(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 908));
    r9 = r0;
    r0 = r1;
    r0 = ext_082c07d4(r0, r1, r2, r3);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + r9;
    r3 = *(volatile uint32_t *)((_frame + 904));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + -58)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + -56)) = (uint8_t)r1;
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082d3c32:
    { int64_t _d = (int64_t)(r6) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r3)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = r4 + 0x00000001u;
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fC) {
        r6 = r3;
    }
    r4 = r4 & 0xFFu;
L082d3c3e:
    { uint64_t _s = (uint64_t)(r7) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r7) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = _res;
    goto L082d3ae8;
L082d3c42:
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d3c66;
L082d3c46:
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    lr_ = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000058u;
    r1 = r1 * r4 + lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 13));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r12 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + -60)) = (uint16_t)r12;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + -58)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + -56)) = (uint8_t)r0;
    goto L082d3c32;
L082d3c66:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d3c32;
L082d3c6a:
    if (r6 == 0) goto L082d3c86;
L082d3c6c:
    r2 = r9 * r8;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + r2));
    r3 = r7 ? (r1 / r7) : 0;
    r3 = r1 - r7 * r3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r10 + r2)) = (uint16_t)r3;
L082d3c80:
    r8 = r8 + 0x00000001u;
    goto L082d3b00;
L082d3c86:
    r2 = r6;
    r1 = r11;
    r0 = r6;
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L082d3c80;
L082d3c92:
    r6 = r9 * r2;
    r1 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000058u;
    r2 = r2 * r9 + r9;
    r0 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000058u;
    r1 = r1 + r6;
    r2 = r2 + r0;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + -60));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + -60));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082d3cdc;
L082d3cae:
    *(volatile uint32_t *)((_frame + 908)) = (uint32_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 896) + 0x0000001Cu;
    r11 = r3 + r6;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r11;
    r0 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000014u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r6) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r3 = (uint32_t)(uintptr_t)(_frame + 896) + 0x0000001Cu;
    r6 = r6 + r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = r11;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000014u;
    r0 = r6;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 908));
L082d3cdc:
    r10 = r10 + 0x00000001u;
L082d3ce0:
    r2 = r10 & 0xFFu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L082d3c92;
L082d3ce8:
    r8 = r8 + 0x00000001u;
L082d3cec:
    r2 = *(volatile uint32_t *)((_frame + 904));
    r3 = r8 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L082d3b10;
L082d3cf8:
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r10 = 0x00000000u;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    goto L082d3ce0;
L082d3d02:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r8 = 0x00000000u;
    *(volatile uint32_t *)((_frame + 904)) = (uint32_t)r3;
    r9 = 0x00000006u;
    goto L082d3cec;
L082d3d10:
    r3 = *(volatile uint32_t *)((_frame + 900));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d3d8c;
L082d3d16:
    r0 = *(volatile uint16_t *)((_frame + 924));
    r0 = r0 + r7;
    { int64_t _d = (int64_t)(r0) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r5)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r0 = (uint32_t)(r7 == 0 ? 0 : ((int32_t)r5 == (-2147483647 - 1) && (int32_t)r7 == -1) ? (-2147483647 - 1) : (int32_t)r5 / (int32_t)r7);
    r5 = r5 - r7 * r0;
    r0 = r5 & 0xFFFFu;
L082d3d28:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L082d3d2e:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
    goto L082d3d42;
L082d3d34:
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
L082d3d36:
    r3 = r2 & 0xFFu;
    { int64_t _d = (int64_t)(r4) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (r3)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L082d3d28;
L082d3d3c:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082d3d2e;
L082d3d40:
    r3 = r6;
L082d3d42:
    r1 = (uint32_t)(uintptr_t)(_frame + 896) + 0x00000058u;
    r3 = r12 * r3 + r1;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + -60));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + -58));
    r0 = r0 + r3;
    r3 = r12 * r2;
    r0 = r0 & 0xFFFFu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + lr_));
    { uint64_t _s = (uint64_t)(r3) + (r7);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r1) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r0)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fZ || (fN != fV))) goto L082d3d34;
L082d3d64:
    { int64_t _d = (int64_t)(r5) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r1)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fZ && (fN == fV))) goto L082d3d34;
L082d3d68:
    r2 = *(volatile uint32_t *)((_frame + 900));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ittt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r0 = r7 - r5;
    }
    if (fZ) {
        r0 = r0 + r3;
    }
    if (fZ) {
        r0 = r0 & 0xFFFFu;
    }
    r5 = r7 ? (r0 / r7) : 0;
    goto L082d3b32;
L082d3d7a:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r0 = r2;
    r6 = r6 & 0xFFu;
    r12 = 0x00000006u;
    lr_ = (uint32_t)(uintptr_t)(_frame + 896) + 0x0000001Cu;
    goto L082d3d36;
L082d3d8c:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082d3d28;
    return r0;
}
