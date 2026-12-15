/*
 * func_0829efb8 — S865 CM4 image, flash 0x0829EFB8, 726 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0829efb8  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0829efbc  vpush {d8}
 *   0x0829efc0  sub sp, #0x1c
 *   0x0829efc2  ldrh r3, [r0]
 *   0x0829efc4  ldr r4, [pc, #0x2c8]
 *   0x0829efc6  str r3, [sp, #0x14]
 *   0x0829efc8  movw r3, #0x1030
 *   0x0829efcc  str r0, [sp, #0xc]
 *   0x0829efce  ldrb r5, [r4, r3]
 *   0x0829efd0  cmp r5, #0
 *   0x0829efd2  beq.w #0x829f1fa
 *   0x0829efd6  subs r5, #1
 *   0x0829efd8  uxtb r5, r5
 *   0x0829efda  ldr r2, [pc, #0x2b8]
 *   0x0829efdc  add.w r6, r5, r5, lsl #1
 *   0x0829efe0  add.w r6, r6, r6, lsl #3
 *   0x0829efe4  mov r3, r5
 *   0x0829efe6  add r6, r2
 *   0x0829efe8  cmp r5, #0
 *   0x0829efea  beq.w #0x829f202
 *   0x0829efee  subs r3, #1
 *   0x0829eff0  uxtb r3, r3
 *   0x0829eff2  ldr r7, [pc, #0x2a4]
 *   0x0829eff4  str r3, [sp, #8]
 *   0x0829eff6  ldr r3, [r7]
 *   0x0829eff8  cmp r3, #1
 *   0x0829effa  bne #0x829f04a
 *   0x0829effc  bl #0x8309ce0
 *   0x0829f000  ldr r2, [pc, #0x290]
 *   0x0829f002  movs r3, #0x1b
 *   0x0829f004  mla r3, r3, r5, r2
 *   0x0829f008  bic r0, r0, #0xfc000000
 *   0x0829f00c  ldr r3, [r3, #8]
 *   0x0829f00e  bic r3, r3, #0xfc000000
 *   0x0829f012  cmp r0, r3
 *   0x0829f014  bhi.w #0x829f1e8
 *   0x0829f018  movw r2, #0x107d
 *   0x0829f01c  movs r3, #0
 *   0x0829f01e  strb r3, [r4, r2]
 *   0x0829f020  movw r1, #0x103f
 *   0x0829f024  movw r2, #0x103b
 *   0x0829f028  strb r3, [r4, r1]
 *   0x0829f02a  strb r3, [r4, r2]
 *   0x0829f02c  strb r3, [r7, #1]
 *   0x0829f02e  strb r3, [r7, #2]
 *   0x0829f030  strb r3, [r7, #3]
 *   0x0829f032  strb r3, [r7, #-0x3d]
 *   0x0829f036  strb r3, [r7, #-0x3c]
 *   0x0829f03a  strb r3, [r7, #-0x3b]
 *   0x0829f03e  strb r3, [r7, #-0x41]
 *   0x0829f042  strb r3, [r7, #-0x40]
 *   0x0829f046  strb r3, [r7, #-0x3f]
 *   0x0829f04a  movw r7, #0x1057
 *   0x0829f04e  ldrb r2, [r4, r7]
 *   0x0829f050  cmp r2, #1
 *   0x0829f052  bne #0x829f06a
 *   0x0829f054  ldr r1, [pc, #0x23c]
 *   0x0829f056  movs r3, #0x1b
 *   0x0829f058  mla r3, r3, r5, r1
 *   0x0829f05c  movs r0, #2
 *   0x0829f05e  ldr r3, [r3]
 *   0x0829f060  ldr r1, [pc, #0x238]
 *   0x0829f062  bl #0x81fd344
 *   0x0829f066  movs r3, #0
 *   0x0829f068  strb r3, [r4, r7]
 *   0x0829f06a  mov r0, r6
 *   0x0829f06c  bl #0x82d591c
 *   0x0829f070  mov r8, r0
 *   0x0829f072  mov r0, r6
 *   0x0829f074  bl #0x82d5814
 *   0x0829f078  movw r3, #0x1082
 *   0x0829f07c  movs r2, #0
 *   0x0829f07e  strb r2, [r4, r3]
 *   0x0829f080  ldr r3, [pc, #0x21c]
 *   0x0829f082  str r0, [sp, #4]
 *   0x0829f084  ldr r0, [r3]
 *   0x0829f086  movw r3, #0x103b
 *   0x0829f08a  add.w fp, r0, #1
 *   0x0829f08e  str.w fp, [r4, r3]
 *   0x0829f092  ldr r3, [pc, #0x210]
 *   0x0829f094  ldrb r3, [r3]
 *   0x0829f096  cmp r3, #0
 *   0x0829f098  bne.w #0x829f210
 *   0x0829f09c  movw r2, #0x101c
 *   0x0829f0a0  movw r3, #0x1081
 *   0x0829f0a4  ldr r2, [r4, r2]
 *   0x0829f0a6  ldrb r3, [r4, r3]
 *   0x0829f0a8  ldrh r2, [r2, #0x16]
 *   0x0829f0aa  cmp r2, #0xff
 *   0x0829f0ac  bne.w #0x829f206
 *   0x0829f0b0  cmp r3, #0
 *   0x0829f0b2  ite ne
 *   0x0829f0b4  movs r3, #0x20
 *   0x0829f0b6  movs r3, #0x80
 *   0x0829f0b8  cmp fp, r3
 *   0x0829f0ba  bne.w #0x829f1e8
 *   0x0829f0be  ldr r6, [pc, #0x1e8]
 *   0x0829f0c0  mov sl, r6
 *   0x0829f0c2  mov sb, r6
 *   0x0829f0c4  ldr r2, [r6]
 *   0x0829f0c6  ldr r0, [sl, #0x10]!
 *   0x0829f0ca  mov r1, r8
 *   0x0829f0cc  bl #0x82d57ec
 *   0x0829f0d0  ldr r3, [sb], #4
 *   0x0829f0d4  ldr r1, [sp, #4]
 *   0x0829f0d6  vmov s16, r3
 *   0x0829f0da  movw r3, #0x101c
 *   0x0829f0de  mov r0, r1
 *   0x0829f0e0  ldr r3, [r4, r3]
 *   0x0829f0e2  ldr r1, [pc, #0x1c8]
 *   0x0829f0e4  ldr r2, [r3, #8]
 *   0x0829f0e6  movs r7, #0
 *   0x0829f0e8  mov r3, r7
 *   0x0829f0ea  umull r0, r1, r0, r1
 *   0x0829f0ee  bl #0x81cae38
 *   0x0829f0f2  mov r3, r6
 *   0x0829f0f4  vmov r2, s16
 *   0x0829f0f8  mov r1, r0
 *   0x0829f0fa  ldr r0, [r3, #0x14]!
 *   0x0829f0fe  str r3, [sp, #0x10]
 *   0x0829f100  bl #0x82d57ec
 *   0x0829f104  movw r2, #0x1043
 *   0x0829f108  mov.w r3, #-1
 *   0x0829f10c  strb r3, [r4, r2]
 *   0x0829f10e  movw r2, #0x103b
 *   0x0829f112  strb.w r3, [sb, #1]
 *   0x0829f116  strb r7, [r4, r2]
 *   0x0829f118  strb.w r3, [sb, #2]
 *   0x0829f11c  movs r3, #0x7f
 *   0x0829f11e  strb.w r3, [sb, #3]
 *   0x0829f122  ldr r3, [r6]
 *   0x0829f124  strb r7, [r6, #-0x3]
 *   0x0829f128  adds r3, #1
 *   0x0829f12a  movw r2, #0x103f
 *   0x0829f12e  cmp r3, #0x3f
 *   0x0829f130  str r3, [r4, r2]
 *   0x0829f132  strb r7, [r6, #-0x2]
 *   0x0829f136  strb r7, [r6, #-0x1]
 *   0x0829f13a  bne #0x829f1d0
 *   0x0829f13c  movw r3, #0x101c
 *   0x0829f140  ldr r2, [r4, r3]
 *   0x0829f142  ldrh r3, [r2, #0x16]
 *   0x0829f144  cmp r3, #2
 *   0x0829f146  beq #0x829f214
 *   0x0829f148  cmp r3, #0xff
 *   0x0829f14a  beq.w #0x829f254
 *   0x0829f14e  cmp r3, #0
 *   0x0829f150  bne.w #0x829f282
 *   0x0829f154  movw r1, #0x1024
 *   0x0829f158  ldr r7, [r6]
 *   0x0829f15a  ldrb.w ip, [r4, r1]
 *   0x0829f15e  add.w r1, ip, #-1
 *   0x0829f162  uxtb r1, r1
 *   0x0829f164  cmp r1, #0xfd
 *   0x0829f166  ldr r1, [sp, #0x10]
 *   0x0829f168  ldr.w sb, [r1]
 *   0x0829f16c  bls #0x829f234
 *   0x0829f16e  movw r1, #0x1031
 *   0x0829f172  ldrb r0, [r4, r1]
 *   0x0829f174  ldr r1, [sp, #4]
 *   0x0829f176  mul r0, fp, r0
 *   0x0829f17a  add.w r0, r1, r0, lsl #7
 *   0x0829f17e  ldr r1, [pc, #0x12c]
 *   0x0829f180  ldr r2, [r2, #8]
 *   0x0829f182  umull r0, r1, r0, r1
 *   0x0829f186  bl #0x81cae38
 *   0x0829f18a  mov r2, r7
 *   0x0829f18c  mov r1, r0
 *   0x0829f18e  mov r0, sb
 *   0x0829f190  bl #0x82d57ec
 *   0x0829f194  ldr r2, [r6]
 *   0x0829f196  ldr.w r0, [sl]
 *   0x0829f19a  mov r1, r8
 *   0x0829f19c  bl #0x82d57ec
 *   0x0829f1a0  ldr r4, [pc, #0xec]
 *   0x0829f1a2  ldrb.w r3, [r4, #0x154]
 *   0x0829f1a6  cmp r3, #8
 *   0x0829f1a8  beq #0x829f1d0
 *   0x0829f1aa  ldr r2, [sp, #0xc]
 *   0x0829f1ac  ldr r3, [sp, #0x14]
 *   0x0829f1ae  ldr r0, [pc, #0x100]
 *   0x0829f1b0  add r3, r2
 *   0x0829f1b2  ldr.w r2, [r3, #1]
 *   0x0829f1b6  str r2, [r0]
 *   0x0829f1b8  ldr.w r3, [r3, #5]
 *   0x0829f1bc  str r3, [r0, #4]
 *   0x0829f1be  bl #0x8219ac8
 *   0x0829f1c2  movw r3, #0x1081
 *   0x0829f1c6  ldrb r2, [r4, r3]
 *   0x0829f1c8  cmp r2, #1
 *   0x0829f1ca  itt eq
 *   0x0829f1cc  movs r2, #0
 *   0x0829f1ce  strb r2, [r4, r3]
 *   0x0829f1d0  ldr r3, [pc, #0xd4]
 *   0x0829f1d2  ldr r2, [r3]
 *   0x0829f1d4  cmp r2, #0x40
 *   0x0829f1d6  bne #0x829f1e8
 *   0x0829f1d8  ldr r0, [pc, #0xb4]
 *   0x0829f1da  movw r1, #0x103f
 *   0x0829f1de  movs r2, #0
 *   0x0829f1e0  strb r2, [r0, r1]
 *   0x0829f1e2  strb r2, [r3, #1]
 *   0x0829f1e4  strb r2, [r3, #2]
 *   0x0829f1e6  strb r2, [r3, #3]
 *   0x0829f1e8  ldr r0, [sp, #0xc]
 *   0x0829f1ea  bl #0x8309150
 *   0x0829f1ee  movs r0, #0
 *   0x0829f1f0  add sp, #0x1c
 *   0x0829f1f2  vpop {d8}
 *   0x0829f1f6  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0829f1fa  movs r3, #0x27
 *   0x0829f1fc  ldr r6, [pc, #0xb4]
 *   0x0829f1fe  mov r5, r3
 *   0x0829f200  b #0x829efee
 *   0x0829f202  movs r3, #0x27
 *   0x0829f204  b #0x829eff2
 *   0x0829f206  cmp r3, #0
 *   0x0829f208  ite eq
 *   0x0829f20a  movs r3, #0x20
 *   0x0829f20c  movs r3, #8
 *   0x0829f20e  b #0x829f0b8
 *   0x0829f210  movs r3, #8
 *   0x0829f212  b #0x829f0b8
 *   0x0829f214  ldr r3, [sp, #4]
 *   0x0829f216  ldr r4, [r6]
 *   0x0829f218  add.w r0, r3, fp, lsl #10
 *   0x0829f21c  ldr r1, [pc, #0x8c]
 *   0x0829f21e  ldr r2, [r2, #8]
 *   0x0829f220  mov r3, r7
 *   0x0829f222  umull r0, r1, r0, r1
 *   0x0829f226  bl #0x81cae38
 *   0x0829f22a  ldr r3, [sp, #0x10]
 *   0x0829f22c  mov r1, r0
 *   0x0829f22e  mov r2, r4
 *   0x0829f230  ldr r0, [r3]
 *   0x0829f232  b #0x829f190
 *   0x0829f234  ldr r4, [pc, #0x5c]
 *   0x0829f236  movs r1, #0x1b
 *   0x0829f238  mla r5, r1, r5, r4
 *   0x0829f23c  ldr r0, [r5, #4]
 *   0x0829f23e  ldr r5, [sp, #8]
 *   0x0829f240  mla r1, r1, r5, r4
 *   0x0829f244  ldr r1, [r1, #4]
 *   0x0829f246  subs r0, r0, r1
 *   0x0829f248  ldr r1, [sp, #4]
 *   0x0829f24a  udiv r0, r0, ip
 *   0x0829f24e  mla r0, fp, r0, r1
 *   0x0829f252  b #0x829f17e
 *   0x0829f254  movw r3, #0x1024
 *   0x0829f258  ldrb r1, [r4, r3]
 *   0x0829f25a  cmp r1, #0
 *   0x0829f25c  beq #0x829f1a0
 *   0x0829f25e  ldr r3, [pc, #0x34]
 *   0x0829f260  ldr r4, [r6]
 *   0x0829f262  mov.w ip, #0x1b
 *   0x0829f266  mla r5, ip, r5, r3
 *   0x0829f26a  ldr r0, [r5, #4]
 *   0x0829f26c  ldr r5, [sp, #8]
 *   0x0829f26e  mla r3, ip, r5, r3
 *   0x0829f272  ldr r3, [r3, #4]
 *   0x0829f274  subs r0, r0, r3
 *   0x0829f276  ldr r3, [sp, #4]
 *   0x0829f278  udiv r0, r0, r1
 *   0x0829f27c  mla r0, fp, r0, r3
 *   0x0829f280  b #0x829f21c
 *   0x0829f282  ldr r1, [pc, #0x34]
 *   0x0829f284  movs r2, #1
 *   0x0829f286  mov r0, r7
 *   0x0829f288  bl #0x81fd344
 *   0x0829f28c  b #0x829f1a0
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cae38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08219ac8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d57ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d5814(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d591c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ce0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0829efb8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    uint32_t s16 = 0;
    uint32_t s17 = 0;
    uint32_t lr_ = 0, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + sizeof(_frame); _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0829efb8;
L0829efb8:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    *(uint32_t *)(_frame + 980) = s16;
    *(uint32_t *)(_frame + 984) = s17;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = 0x04025B98u;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = 0x1030u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r0;
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829f1fa;
L0829efd6:
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 & 0xFFu;
    r2 = 0x142460A8u;
    r6 = r5 + sh_lsl(r5, 1u);
    r6 = r6 + sh_lsl(r6, 3u);
    r3 = r5;
    r6 = r6 + r2;
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829f202;
L0829efee:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = r3 & 0xFFu;
L0829eff2:
    r7 = 0x04026C15u;
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829f04a;
L0829effc:
    r0 = ext_08309ce0(r0, r1, r2, r3);
    r2 = 0x142460A8u;
    r3 = 0x0000001Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r5 + r2;
    r0 = (r0 & ~0xFC000000u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = (r3 & ~0xFC000000u);
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0829f1e8;
L0829f018:
    r2 = 0x107Du;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r2)) = (uint8_t)r3;
    r1 = 0x103Fu;
    r2 = 0x103Bu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r2)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 2)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 3)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + -61)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + -60)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + -59)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + -65)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + -64)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + -63)) = (uint8_t)r3;
L0829f04a:
    r7 = 0x1057u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r7));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829f06a;
L0829f054:
    r1 = 0x142460A8u;
    r3 = 0x0000001Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r3 * r5 + r1;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = 0x06056F57u;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r7)) = (uint8_t)r3;
L0829f06a:
    r0 = r6;
    r0 = ext_082d591c(r0, r1, r2, r3);
    r8 = r0;
    r0 = r6;
    r0 = ext_082d5814(r0, r1, r2, r3);
    r3 = 0x1082u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint8_t)r2;
    r3 = 0x04026BD3u;
    *(volatile uint32_t *)((_frame + 956)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r3 = 0x103Bu;
    r11 = r0 + 0x00000001u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint32_t)r11;
    r3 = 0x142423F2u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829f210;
L0829f09c:
    r2 = 0x101Cu;
    r3 = 0x1081u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r2));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 22));
    { int64_t _d = (int64_t)(r2) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x000000FFu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829f206;
L0829f0b0:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r3 = 0x00000020u;
    }
    if (fZ) {
        r3 = 0x00000080u;
    }
L0829f0b8:
    { int64_t _d = (int64_t)(r11) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (r3)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829f1e8;
L0829f0be:
    r6 = 0x04026BD7u;
    r10 = r6;
    r9 = r6;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r10 + 16));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r10 = (uint32_t)_ea;
    r1 = r8;
    r0 = ext_082d57ec(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9));
    r9 += 4;
    r1 = *(volatile uint32_t *)((_frame + 956));
    s16 = r3;
    r3 = 0x101Cu;
    r0 = r1;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    r1 = 0x000F4240u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r7;
    { uint64_t _p = (uint64_t)r0 * (uint64_t)r1; r0 = (uint32_t)_p; r1 = (uint32_t)(_p >> 32); }
    r0 = ext_081cae38(r0, r1, r2, r3);
    r3 = r6;
    r2 = s16;
    r1 = r0;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r3 + 20));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r3 = (uint32_t)_ea;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r0 = ext_082d57ec(r0, r1, r2, r3);
    r2 = 0x1043u;
    r3 = 0xFFFFFFFFu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r2)) = (uint8_t)r3;
    r2 = 0x103Bu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 1)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r2)) = (uint8_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 2)) = (uint8_t)r3;
    r3 = 0x0000007Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9 + 3)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -3)) = (uint8_t)r7;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x103Fu;
    { int64_t _d = (int64_t)(r3) - (0x0000003Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000003Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r2)) = (uint32_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -2)) = (uint8_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + -1)) = (uint8_t)r7;
    if (!fZ) goto L0829f1d0;
L0829f13c:
    r3 = 0x101Cu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 22));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829f214;
L0829f148:
    { int64_t _d = (int64_t)(r3) - (0x000000FFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x000000FFu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829f254;
L0829f14e:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829f282;
L0829f154:
    r1 = 0x1024u;
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r1));
    r1 = r12 + 0xFFFFFFFFu;
    r1 = r1 & 0xFFu;
    { int64_t _d = (int64_t)(r1) - (0x000000FDu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x000000FDu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint32_t *)((_frame + 968));
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    if ((!fC || fZ)) goto L0829f234;
L0829f16e:
    r1 = 0x1031u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r1));
    r1 = *(volatile uint32_t *)((_frame + 956));
    r0 = r11 * r0;
    r0 = r1 + sh_lsl(r0, 7u);
L0829f17e:
    r1 = 0x000F4240u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    { uint64_t _p = (uint64_t)r0 * (uint64_t)r1; r0 = (uint32_t)_p; r1 = (uint32_t)(_p >> 32); }
    r0 = ext_081cae38(r0, r1, r2, r3);
    r2 = r7;
    r1 = r0;
    r0 = r9;
L0829f190:
    r0 = ext_082d57ec(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r10));
    r1 = r8;
    r0 = ext_082d57ec(r0, r1, r2, r3);
L0829f1a0:
    r4 = 0x04025B98u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 340));
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829f1d0;
L0829f1aa:
    r2 = *(volatile uint32_t *)((_frame + 964));
    r3 = *(volatile uint32_t *)((_frame + 972));
    r0 = 0x14241DF0u;
    r3 = r3 + r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = (uint32_t)r3;
    r0 = ext_08219ac8(r0, r1, r2, r3);
    r3 = 0x1081u;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000000u;
    }
    if (fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3)) = (uint8_t)r2;
    }
L0829f1d0:
    r3 = 0x04026BD7u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000040u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829f1e8;
L0829f1d8:
    r0 = 0x04025B98u;
    r1 = 0x103Fu;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r1)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 1)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint8_t)r2;
L0829f1e8:
    r0 = *(volatile uint32_t *)((_frame + 964));
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    s16 = *(uint32_t *)(_frame + 980);
    s17 = *(uint32_t *)(_frame + 984);
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0829f1fa:
    r3 = 0x00000027u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = 0x142464C5u;
    r5 = r3;
    goto L0829efee;
L0829f202:
    r3 = 0x00000027u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829eff2;
L0829f206:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = 0x00000020u;
    }
    if (!fZ) {
        r3 = 0x00000008u;
    }
    goto L0829f0b8;
L0829f210:
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829f0b8;
L0829f214:
    r3 = *(volatile uint32_t *)((_frame + 956));
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = r3 + sh_lsl(r11, 10u);
L0829f21c:
    r1 = 0x000F4240u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    r3 = r7;
    { uint64_t _p = (uint64_t)r0 * (uint64_t)r1; r0 = (uint32_t)_p; r1 = (uint32_t)(_p >> 32); }
    r0 = ext_081cae38(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 968));
    r1 = r0;
    r2 = r4;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    goto L0829f190;
L0829f234:
    r4 = 0x142460A8u;
    r1 = 0x0000001Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r1 * r5 + r4;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r5 = *(volatile uint32_t *)((_frame + 960));
    r1 = r1 * r5 + r4;
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    { int64_t _d = (int64_t)(r0) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r1)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r1 = *(volatile uint32_t *)((_frame + 956));
    r0 = r12 ? (r0 / r12) : 0;
    r0 = r11 * r0 + r1;
    goto L0829f17e;
L0829f254:
    r3 = 0x1024u;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + r3));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829f1a0;
L0829f25e:
    r3 = 0x142460A8u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r12 = 0x0000001Bu;
    r5 = r12 * r5 + r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r5 = *(volatile uint32_t *)((_frame + 960));
    r3 = r12 * r5 + r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r0) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r3)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r3 = *(volatile uint32_t *)((_frame + 956));
    r0 = r1 ? (r0 / r1) : 0;
    r0 = r11 * r0 + r3;
    goto L0829f21c;
L0829f282:
    r1 = 0x060C3E79u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L0829f1a0;
    return r0;
}
