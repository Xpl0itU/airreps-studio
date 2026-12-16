/*
 * func_081d8aa8 — S865 CM4 image, flash 0x081D8AA8, 618 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081d8aa8  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x081d8aac  cmp r1, #3
 *   0x081d8aae  sub.w sp, sp, #0x214
 *   0x081d8ab2  mov sb, r0
 *   0x081d8ab4  mov r4, r1
 *   0x081d8ab6  mov r7, r2
 *   0x081d8ab8  mov r5, r3
 *   0x081d8aba  bls #0x81d8ad4
 *   0x081d8abc  mov r3, r1
 *   0x081d8abe  ldr r1, [pc, #0x254]
 *   0x081d8ac0  movs r2, #1
 *   0x081d8ac2  ldr r0, [pc, #0x254]
 *   0x081d8ac4  bl #0x8309260
 *   0x081d8ac8  mvn r0, #1
 *   0x081d8acc  add.w sp, sp, #0x214
 *   0x081d8ad0  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x081d8ad4  subs r2, #1
 *   0x081d8ad6  cmp r2, #1
 *   0x081d8ad8  bls #0x81d8ae2
 *   0x081d8ada  ldr r1, [pc, #0x240]
 *   0x081d8adc  mov r3, r7
 *   0x081d8ade  movs r2, #1
 *   0x081d8ae0  b #0x81d8ac2
 *   0x081d8ae2  lsls r2, r3, #0x18
 *   0x081d8ae4  bpl #0x81d8aec
 *   0x081d8ae6  ldr r1, [pc, #0x238]
 *   0x081d8ae8  movs r2, #1
 *   0x081d8aea  b #0x81d8ac2
 *   0x081d8aec  mov.w r2, #0x1f8
 *   0x081d8af0  movs r1, #0
 *   0x081d8af2  add r0, sp, #0x18
 *   0x081d8af4  bl #0x82665c0
 *   0x081d8af8  movs r1, #6
 *   0x081d8afa  ldr.w r8, [pc, #0x234]
 *   0x081d8afe  muls r1, r4, r1
 *   0x081d8b00  movw r3, #0xbb80
 *   0x081d8b04  movw r2, #0xac44
 *   0x081d8b08  cmp r7, #2
 *   0x081d8b0a  it ne
 *   0x081d8b0c  mov r3, r2
 *   0x081d8b0e  str r3, [sp, #0x1d0]
 *   0x081d8b10  add.w r6, r8, r1
 *   0x081d8b14  ldrb.w r3, [r8, r1]
 *   0x081d8b18  cmp.w sb, #0
 *   0x081d8b1c  beq.w #0x81d8c54
 *   0x081d8b20  cmp r3, #0
 *   0x081d8b22  bne #0x81d8c1c
 *   0x081d8b24  movs r2, #1
 *   0x081d8b26  add r1, sp, #0x18
 *   0x081d8b28  movs r0, #0x14
 *   0x081d8b2a  str r3, [sp, #0x14]
 *   0x081d8b2c  bl #0x82263f0
 *   0x081d8b30  ldr r2, [pc, #0x1f0]
 *   0x081d8b32  ldr r1, [pc, #0x1f4]
 *   0x081d8b34  ldr.w sl, [pc, #0x21c]
 *   0x081d8b38  cmp r4, #1
 *   0x081d8b3a  ite ls
 *   0x081d8b3c  mov r8, r1
 *   0x081d8b3e  mov r8, r2
 *   0x081d8b40  lsls r0, r4, #3
 *   0x081d8b42  tst.w r4, #0xfd
 *   0x081d8b46  mov.w r1, #1
 *   0x081d8b4a  mov.w sb, #3
 *   0x081d8b4e  ite eq
 *   0x081d8b50  movs r2, #0
 *   0x081d8b52  movs r2, #0x10
 *   0x081d8b54  lsl.w r3, r1, r0
 *   0x081d8b58  lsl.w sb, sb, r0
 *   0x081d8b5c  cmp r7, r1
 *   0x081d8b5e  str r3, [sp, #0x10]
 *   0x081d8b60  mvn.w fp, sb
 *   0x081d8b64  ldr r3, [sp, #0x14]
 *   0x081d8b66  str r2, [sp, #0x14]
 *   0x081d8b68  bne #0x81d8bfa
 *   0x081d8b6a  mov r1, r3
 *   0x081d8b6c  movs r0, #0x12
 *   0x081d8b6e  bl #0x8309710
 *   0x081d8b72  ldr.w r3, [sl]
 *   0x081d8b76  and.w r3, r3, fp
 *   0x081d8b7a  str.w r3, [sl]
 *   0x081d8b7e  strb r7, [r6, #4]
 *   0x081d8b80  ldr r2, [sp, #0x14]
 *   0x081d8b82  ldr.w r1, [r8]
 *   0x081d8b86  movw r3, #0x17f
 *   0x081d8b8a  lsls r3, r2
 *   0x081d8b8c  lsl.w r0, r5, r2
 *   0x081d8b90  ands r0, r3
 *   0x081d8b92  bic.w r1, r1, r3
 *   0x081d8b96  orrs r1, r0
 *   0x081d8b98  str.w r1, [r8]
 *   0x081d8b9c  ldr.w r6, [r8]
 *   0x081d8ba0  orr r1, r5, #0x100
 *   0x081d8ba4  lsl.w r2, r1, r2
 *   0x081d8ba8  ands r2, r3
 *   0x081d8baa  bic.w r1, r6, r3
 *   0x081d8bae  orrs r2, r1
 *   0x081d8bb0  str.w r2, [r8]
 *   0x081d8bb4  ldr.w r2, [r8]
 *   0x081d8bb8  ldr r1, [sp, #0x10]
 *   0x081d8bba  bic.w r3, r2, r3
 *   0x081d8bbe  orrs r3, r0
 *   0x081d8bc0  ldr r2, [pc, #0x168]
 *   0x081d8bc2  str.w r3, [r8]
 *   0x081d8bc6  ldr r3, [r2]
 *   0x081d8bc8  ldr r0, [pc, #0x164]
 *   0x081d8bca  bic.w r3, r3, r1
 *   0x081d8bce  str r3, [r2]
 *   0x081d8bd0  movs r2, #6
 *   0x081d8bd2  muls r2, r4, r2
 *   0x081d8bd4  adds r1, r0, r2
 *   0x081d8bd6  ldrh r3, [r1, #2]
 *   0x081d8bd8  strb r5, [r1, #5]
 *   0x081d8bda  adds r3, #1
 *   0x081d8bdc  strh r3, [r1, #2]
 *   0x081d8bde  movs r1, #1
 *   0x081d8be0  strb r1, [r0, r2]
 *   0x081d8be2  sxth r3, r3
 *   0x081d8be4  ldr r1, [pc, #0x14c]
 *   0x081d8be6  str r7, [sp]
 *   0x081d8be8  strd r5, r3, [sp, #4]
 *   0x081d8bec  movs r2, #4
 *   0x081d8bee  mov r3, r4
 *   0x081d8bf0  ldr r0, [pc, #0x124]
 *   0x081d8bf2  bl #0x8309260
 *   0x081d8bf6  movs r0, #0
 *   0x081d8bf8  b #0x81d8acc
 *   0x081d8bfa  movs r0, #0x12
 *   0x081d8bfc  bl #0x8309710
 *   0x081d8c00  ldr.w r3, [sl]
 *   0x081d8c04  and.w fp, r3, fp
 *   0x081d8c08  ldr r3, [sp, #0x10]
 *   0x081d8c0a  and.w sb, sb, r3
 *   0x081d8c0e  orr.w r3, fp, sb
 *   0x081d8c12  str.w r3, [sl]
 *   0x081d8c16  movs r3, #2
 *   0x081d8c18  strb r3, [r6, #4]
 *   0x081d8c1a  b #0x81d8b80
 *   0x081d8c1c  ldrb r2, [r6, #4]
 *   0x081d8c1e  ldrb r3, [r6, #5]
 *   0x081d8c20  cmp r2, r7
 *   0x081d8c22  bne #0x81d8c3e
 *   0x081d8c24  cmp r5, r3
 *   0x081d8c26  bne #0x81d8c3e
 *   0x081d8c28  ldrh r3, [r6, #2]
 *   0x081d8c2a  ldr r1, [pc, #0x10c]
 *   0x081d8c2c  adds r3, #1
 *   0x081d8c2e  sxth r3, r3
 *   0x081d8c30  strh r3, [r6, #2]
 *   0x081d8c32  strd r5, r3, [sp, #4]
 *   0x081d8c36  str r2, [sp]
 *   0x081d8c38  mov r3, r4
 *   0x081d8c3a  movs r2, #4
 *   0x081d8c3c  b #0x81d8bf0
 *   0x081d8c3e  strd r7, r5, [sp, #8]
 *   0x081d8c42  ldr r1, [pc, #0xf8]
 *   0x081d8c44  strd r2, r3, [sp]
 *   0x081d8c48  mov r3, r4
 *   0x081d8c4a  movs r2, #5
 *   0x081d8c4c  ldr r0, [pc, #0xc8]
 *   0x081d8c4e  bl #0x8309260
 *   0x081d8c52  b #0x81d8ce6
 *   0x081d8c54  cmp r3, #0
 *   0x081d8c56  beq #0x81d8d00
 *   0x081d8c58  ldrb r3, [r6, #4]
 *   0x081d8c5a  ldrb r2, [r6, #5]
 *   0x081d8c5c  cmp r3, r7
 *   0x081d8c5e  bne #0x81d8cf0
 *   0x081d8c60  cmp r5, r2
 *   0x081d8c62  bne #0x81d8cf0
 *   0x081d8c64  ldrh r0, [r6, #2]
 *   0x081d8c66  subs r0, #1
 *   0x081d8c68  sxth r7, r0
 *   0x081d8c6a  cmp r7, #0
 *   0x081d8c6c  strh r7, [r6, #2]
 *   0x081d8c6e  bne #0x81d8ccc
 *   0x081d8c70  ldr.w ip, [pc, #0xb8]
 *   0x081d8c74  lsl.w lr, r4, #3
 *   0x081d8c78  ldr.w r2, [ip]
 *   0x081d8c7c  movs r0, #1
 *   0x081d8c7e  lsl.w r0, r0, lr
 *   0x081d8c82  bic.w r2, r2, r0
 *   0x081d8c86  orrs r2, r0
 *   0x081d8c88  str.w r2, [ip]
 *   0x081d8c8c  ldr r0, [pc, #0x88]
 *   0x081d8c8e  strb.w r7, [r8, r1]
 *   0x081d8c92  strh r7, [r6, #2]
 *   0x081d8c94  strh r7, [r6, #4]
 *   0x081d8c96  ldr r1, [pc, #0xa8]
 *   0x081d8c98  str r3, [sp]
 *   0x081d8c9a  strd r5, r7, [sp, #4]
 *   0x081d8c9e  mov r3, r4
 *   0x081d8ca0  movs r2, #4
 *   0x081d8ca2  bl #0x8309260
 *   0x081d8ca6  ldrh.w r4, [r8, #8]
 *   0x081d8caa  ldrh.w r0, [r8, #2]
 *   0x081d8cae  orrs r0, r4
 *   0x081d8cb0  ldrh.w r4, [r8, #0xe]
 *   0x081d8cb4  orrs r0, r4
 *   0x081d8cb6  ldrh.w r4, [r8, #0x14]
 *   0x081d8cba  orrs r0, r4
 *   0x081d8cbc  sxth r4, r0
 *   0x081d8cbe  cbnz r4, #0x81d8d0e
 *   0x081d8cc0  mov r2, r4
 *   0x081d8cc2  add r1, sp, #0x18
 *   0x081d8cc4  movs r0, #0x14
 *   0x081d8cc6  bl #0x82263f0
 *   0x081d8cca  b #0x81d8bf6
 *   0x081d8ccc  str r3, [sp]
 *   0x081d8cce  strd r5, r7, [sp, #4]
 *   0x081d8cd2  mov r3, r4
 *   0x081d8cd4  mov.w r2, #4
 *   0x081d8cd8  bge #0x81d8cec
 *   0x081d8cda  ldr r1, [pc, #0x68]
 *   0x081d8cdc  ldr r0, [pc, #0x38]
 *   0x081d8cde  bl #0x8309260
 *   0x081d8ce2  strh.w sb, [r6, #2]
 *   0x081d8ce6  mov.w r0, #-1
 *   0x081d8cea  b #0x81d8acc
 *   0x081d8cec  ldr r1, [pc, #0x58]
 *   0x081d8cee  b #0x81d8bf0
 *   0x081d8cf0  strd r3, r2, [sp]
 *   0x081d8cf4  strd r7, r5, [sp, #8]
 *   0x081d8cf8  ldr r1, [pc, #0x50]
 *   0x081d8cfa  mov r3, r4
 *   0x081d8cfc  movs r2, #5
 *   0x081d8cfe  b #0x81d8c4c
 *   0x081d8d00  ldr r1, [pc, #0x4c]
 *   0x081d8d02  ldr r0, [pc, #0x14]
 *   0x081d8d04  mov r3, r4
 *   0x081d8d06  movs r2, #1
 *   0x081d8d08  bl #0x8309260
 *   0x081d8d0c  b #0x81d8ce6
 *   0x081d8d0e  mov r0, r7
 *   0x081d8d10  b #0x81d8acc
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082263f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309710(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_081d8aa8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L081d8aa8;
L081d8aa8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
    r4 = r1;
    r7 = r2;
    r5 = r3;
    if ((!fC || fZ)) goto L081d8ad4;
L081d8abc:
    r3 = r1;
    r1 = 0x0600D24Au;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d8ac2:
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ~0x00000001u;
L081d8acc:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L081d8ad4:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081d8ae2;
L081d8ada:
    r1 = 0x0600D282u;
    r3 = r7;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8ac2;
L081d8ae2:
    r2 = sh_lsl(r3, 0x00000018u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081d8aec;
L081d8ae6:
    r1 = 0x0600D2B4u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8ac2;
L081d8aec:
    r2 = 0x000001F8u;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 456) + 0x00000018u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r1 = 0x00000006u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = 0x1420A14Eu;
    r1 = r4 * r1;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0xBB80u;
    r2 = 0xAC44u;
    { int64_t _d = (int64_t)(r7) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000002u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = r2;
    }
    *(volatile uint32_t *)((_frame + 920)) = (uint32_t)r3;
    r6 = r8 + r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r1));
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d8c54;
L081d8b20:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8c1c;
L081d8b24:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 456) + 0x00000018u;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 476)) = (uint32_t)r3;
    r0 = ext_082263f0(r0, r1, r2, r3);
    r2 = 0xA202030Cu;
    r1 = 0xA2020308u;
    r10 = 0xA2020304u;
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if ((!fC || fZ)) {
        r8 = r1;
    }
    if ((fC && !fZ)) {
        r8 = r2;
    }
    r0 = sh_lsl(r4, 0x00000003u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    _res = (r4 & 0x000000FDu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    r9 = 0x00000003u;
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000000u;
    }
    if (!fZ) {
        r2 = 0x00000010u;
    }
    r3 = r1 << (r0 & 0xFFu);
    r9 = r9 << (r0 & 0xFFu);
    { int64_t _d = (int64_t)(r7) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r1)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 472)) = (uint32_t)r3;
    r11 = ~r9;
    r3 = *(volatile uint32_t *)((_frame + 476));
    *(volatile uint32_t *)((_frame + 476)) = (uint32_t)r2;
    if (!fZ) goto L081d8bfa;
L081d8b6a:
    r1 = r3;
    r0 = 0x00000012u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309710(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r3 = (r3 & r11);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint8_t)r7;
L081d8b80:
    r2 = *(volatile uint32_t *)((_frame + 476));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r3 = 0x017Fu;
    r3 = sh_lsl(r3, r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = r5 << (r2 & 0xFFu);
    r0 = (r0 & r3);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 & ~r3);
    r1 = (r1 | r0);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r1;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r1 = (r5 | 0x00000100u);
    r2 = r1 << (r2 & 0xFFu);
    r2 = (r2 & r3);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r6 & ~r3);
    r2 = (r2 | r1);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8));
    r1 = *(volatile uint32_t *)((_frame + 472));
    r3 = (r2 & ~r3);
    r3 = (r3 | r0);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0xA2020300u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = 0x1420A14Eu;
    r3 = (r3 & ~r1);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2)) = (uint32_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r4 * r2;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r0) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 5)) = (uint8_t)r5;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 2)) = (uint16_t)r3;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r2)) = (uint8_t)r1;
    r3 = (uint32_t)((int32_t)(r3 << 16) >> 16);
    r1 = 0x0600D2E9u;
    *(volatile uint32_t *)((_frame + 456)) = (uint32_t)r7;
    *(volatile uint32_t *)((_frame + 460)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 460)) + 4) = r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r4;
L081d8bf0:
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
L081d8bf6:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8acc;
L081d8bfa:
    r0 = 0x00000012u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309710(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r11 = (r3 & r11);
    r3 = *(volatile uint32_t *)((_frame + 472));
    r9 = (r9 & r3);
    r3 = (r11 | r9);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10)) = (uint32_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint8_t)r3;
    goto L081d8b80;
L081d8c1c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    { int64_t _d = (int64_t)(r2) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r7)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8c3e;
L081d8c24:
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8c3e;
L081d8c28:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    r1 = 0x0600D33Au;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (uint32_t)((int32_t)(r3 << 16) >> 16);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 460)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 460)) + 4) = r3;
    *(volatile uint32_t *)((_frame + 456)) = (uint32_t)r2;
    r3 = r4;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8bf0;
L081d8c3e:
    *(volatile uint32_t *)((_frame + 464)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 464)) + 4) = r5;
    r1 = 0x0600D391u;
    *(volatile uint32_t *)((_frame + 456)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 456)) + 4) = r3;
    r3 = r4;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L081d8c4c:
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081d8ce6;
L081d8c54:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081d8d00;
L081d8c58:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    { int64_t _d = (int64_t)(r3) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r7)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8cf0;
L081d8c60:
    { int64_t _d = (int64_t)(r5) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r2)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081d8cf0;
L081d8c64:
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r7 = (uint32_t)((int32_t)(r0 << 16) >> 16);
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint16_t)r7;
    if (!fZ) goto L081d8ccc;
L081d8c70:
    r12 = 0xA2020300u;
    lr_ = r4 << (0x00000003u & 0xFFu);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12));
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 << (lr_ & 0xFFu);
    r2 = (r2 & ~r0);
    r2 = (r2 | r0);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r12)) = (uint32_t)r2;
    r0 = 0x08339318u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + r1)) = (uint8_t)r7;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint16_t)r7;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint16_t)r7;
    r1 = 0x0600D40Du;
    *(volatile uint32_t *)((_frame + 456)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 460)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 460)) + 4) = r7;
    r3 = r4;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 8));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 2));
    r0 = (r0 | r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 14));
    r0 = (r0 | r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8 + 20));
    r0 = (r0 | r4);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = (uint32_t)((int32_t)(r0 << 16) >> 16);
    if (r4 != 0) goto L081d8d0e;
L081d8cc0:
    r2 = r4;
    r1 = (uint32_t)(uintptr_t)(_frame + 456) + 0x00000018u;
    r0 = 0x00000014u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082263f0(r0, r1, r2, r3);
    goto L081d8bf6;
L081d8ccc:
    *(volatile uint32_t *)((_frame + 456)) = (uint32_t)r3;
    *(volatile uint32_t *)((_frame + 460)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 460)) + 4) = r7;
    r3 = r4;
    r2 = 0x00000004u;
    if ((fN == fV)) goto L081d8cec;
L081d8cda:
    r1 = 0x0600D45Fu;
    r0 = 0x08339318u;
    r0 = ext_08309260(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 2)) = (uint16_t)r9;
L081d8ce6:
    r0 = 0xFFFFFFFFu;
    goto L081d8acc;
L081d8cec:
    r1 = 0x0600D4C0u;
    goto L081d8bf0;
L081d8cf0:
    *(volatile uint32_t *)((_frame + 456)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 456)) + 4) = r2;
    *(volatile uint32_t *)((_frame + 464)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 464)) + 4) = r5;
    r1 = 0x0600D518u;
    r3 = r4;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081d8c4c;
L081d8d00:
    r1 = 0x0600D5A0u;
    r0 = 0x08339318u;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L081d8ce6;
L081d8d0e:
    r0 = r7;
    goto L081d8acc;
    return r0;
}
