/*
 * boot_0800c140 — boot region, flash 0x0800C140, entry of shared-body
 * unit span [0x0800C140, 0x0800C398).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x0800c140  push {r4, r5, r6, r7, lr}
 *   0x0800c142  mov r6, r0
 *   0x0800c144  sub sp, #0x2c
 *   0x0800c146  cbnz r0, #0x800c150
 *   0x0800c148  mov.w r0, #-1
 *   0x0800c14c  add sp, #0x2c
 *   0x0800c14e  pop {r4, r5, r6, r7, pc}
 *   0x0800c150  ldr r4, [pc, #0x244]
 *   0x0800c152  ldrb.w r7, [r4, #0x5e8]
 *   0x0800c156  and r7, r7, #3
 *   0x0800c15a  cmp r7, #1
 *   0x0800c15c  bne.w #0x800c2c4
 *   0x0800c160  add r5, sp, #4
 *   0x0800c162  movs r2, #0x24
 *   0x0800c164  movs r1, #0
 *   0x0800c166  mov r0, r5
 *   0x0800c168  bl #0x8008b38
 *   0x0800c16c  ldrb r3, [r6]
 *   0x0800c16e  strb.w r3, [sp, #4]
 *   0x0800c172  mov.w r3, #0xb00
 *   0x0800c176  strh.w r3, [sp, #6]
 *   0x0800c17a  ldr r3, [r6, #4]
 *   0x0800c17c  str r3, [sp, #8]
 *   0x0800c17e  ldr r3, [r6, #0xc]
 *   0x0800c180  ldr r2, [r6, #8]
 *   0x0800c182  str r3, [sp, #0xc]
 *   0x0800c184  ldr r3, [r6, #0x10]
 *   0x0800c186  str r2, [sp, #0x10]
 *   0x0800c188  mov.w r1, #0x10001
 *   0x0800c18c  str r1, [sp, #0x18]
 *   0x0800c18e  orrs.w r1, r2, r3
 *   0x0800c192  str r3, [sp, #0x14]
 *   0x0800c194  beq #0x800c148
 *   0x0800c196  cbz r3, #0x800c19c
 *   0x0800c198  cbz r2, #0x800c1c2
 *   0x0800c19a  movs r3, #2
 *   0x0800c19c  strb.w r3, [sp, #5]
 *   0x0800c1a0  ldr r6, [pc, #0x1f8]
 *   0x0800c1a2  movs r0, #2
 *   0x0800c1a4  bl #0x8005170
 *   0x0800c1a8  cmp r0, #0
 *   0x0800c1aa  blt.w #0x800c38e
 *   0x0800c1ae  mov r0, sp
 *   0x0800c1b0  bl #0x800b818
 *   0x0800c1b4  ldr r3, [r6, #0x38]
 *   0x0800c1b6  lsls r7, r3, #0x1f
 *   0x0800c1b8  bpl #0x800c1c8
 *   0x0800c1ba  ldr r0, [sp]
 *   0x0800c1bc  bl #0x800b808
 *   0x0800c1c0  b #0x800c1a2
 *   0x0800c1c2  strb.w r7, [sp, #5]
 *   0x0800c1c6  b #0x800c1a0
 *   0x0800c1c8  ldrb.w r3, [r4, #0x5ea]
 *   0x0800c1cc  ldrb.w r2, [r4, #0x5eb]
 *   0x0800c1d0  cmp r2, r3
 *   0x0800c1d2  beq #0x800c204
 *   0x0800c1d4  add.w r2, r4, r3, lsl #2
 *   0x0800c1d8  adds r3, #1
 *   0x0800c1da  ldr.w r6, [r2, #0x5ee]
 *   0x0800c1de  rsbs r2, r3, #0
 *   0x0800c1e0  and r2, r2, #0x1f
 *   0x0800c1e4  and r3, r3, #0x1f
 *   0x0800c1e8  it pl
 *   0x0800c1ea  rsbs r3, r2, #0
 *   0x0800c1ec  strb.w r3, [r4, #0x5ea]
 *   0x0800c1f0  cbz r6, #0x800c204
 *   0x0800c1f2  ldrb r3, [r6, #1]
 *   0x0800c1f4  subs r3, #1
 *   0x0800c1f6  cmp r3, #1
 *   0x0800c1f8  bls #0x800c2ca
 *   0x0800c1fa  movs r0, #2
 *   0x0800c1fc  bl #0x8003f3e
 *   0x0800c200  subs r0, #1
 *   0x0800c202  str r0, [r6, #0x18]
 *   0x0800c204  ldrb.w r2, [r4, #0x5eb]
 *   0x0800c208  adds r3, r2, #1
 *   0x0800c20a  rsbs r1, r3, #0
 *   0x0800c20c  and r1, r1, #0x1f
 *   0x0800c210  and r3, r3, #0x1f
 *   0x0800c214  it pl
 *   0x0800c216  rsbs r3, r1, #0
 *   0x0800c218  ldrb.w r1, [r4, #0x5ea]
 *   0x0800c21c  uxtb r3, r3
 *   0x0800c21e  cmp r1, r3
 *   0x0800c220  it ne
 *   0x0800c222  add.w r2, r4, r2, lsl #2
 *   0x0800c226  ldr r1, [pc, #0x178]
 *   0x0800c228  itt ne
 *   0x0800c22a  str.w r5, [r2, #0x5ee]
 *   0x0800c22e  strb.w r3, [r4, #0x5eb]
 *   0x0800c232  ldr r3, [pc, #0x168]
 *   0x0800c234  movs r2, #0
 *   0x0800c236  str r2, [r3, #8]
 *   0x0800c238  str r1, [r3, #0xc]
 *   0x0800c23a  movs r1, #1
 *   0x0800c23c  str r1, [r3, #0x48]
 *   0x0800c23e  ldrb.w r0, [r4, #0x5e8]
 *   0x0800c242  lsls r0, r0, #0x1d
 *   0x0800c244  ittet pl
 *   0x0800c246  movs r2, #3
 *   0x0800c248  str r2, [r3, #0x50]
 *   0x0800c24a  str r2, [r3, #0x50]
 *   0x0800c24c  strb r1, [r3, #0x16]
 *   0x0800c24e  it mi
 *   0x0800c250  strb r2, [r3, #0x16]
 *   0x0800c252  ldrb.w r3, [sp, #5]
 *   0x0800c256  tst.w r3, #0xfd
 *   0x0800c25a  beq #0x800c2e6
 *   0x0800c25c  ldr r2, [pc, #0x13c]
 *   0x0800c25e  movs r3, #1
 *   0x0800c260  strb r3, [r2, #0x15]
 *   0x0800c262  ldrb.w r3, [sp, #5]
 *   0x0800c266  cmp r3, #1
 *   0x0800c268  beq #0x800c31a
 *   0x0800c26a  cmp r3, #2
 *   0x0800c26c  beq #0x800c336
 *   0x0800c26e  cmp r3, #0
 *   0x0800c270  beq #0x800c302
 *   0x0800c272  movs r3, #0
 *   0x0800c274  ldrb.w r2, [sp, #6]
 *   0x0800c278  ldr r5, [pc, #0x120]
 *   0x0800c27a  cmp r2, #1
 *   0x0800c27c  it eq
 *   0x0800c27e  orr r3, r3, #0x100
 *   0x0800c282  str r3, [r5, #0x10]
 *   0x0800c284  movs r3, #1
 *   0x0800c286  str r3, [r5, #0x38]
 *   0x0800c288  ldr r0, [sp]
 *   0x0800c28a  bl #0x800b808
 *   0x0800c28e  movs r0, #2
 *   0x0800c290  bl #0x8005170
 *   0x0800c294  mov r0, sp
 *   0x0800c296  bl #0x800b818
 *   0x0800c29a  ldr r3, [r5, #0xc]
 *   0x0800c29c  ldr r3, [sp, #0x1c]
 *   0x0800c29e  cmp r3, #0
 *   0x0800c2a0  bne #0x800c388
 *   0x0800c2a2  movs r0, #2
 *   0x0800c2a4  bl #0x8003f3e
 *   0x0800c2a8  mov r3, r0
 *   0x0800c2aa  cmp r0, #0
 *   0x0800c2ac  beq #0x800c34e
 *   0x0800c2ae  ldrb.w r2, [r4, #0x5ea]
 *   0x0800c2b2  ldrb.w r1, [r4, #0x5eb]
 *   0x0800c2b6  cmp r1, r2
 *   0x0800c2b8  bne #0x800c372
 *   0x0800c2ba  ldr r0, [sp]
 *   0x0800c2bc  bl #0x800b808
 *   0x0800c2c0  cmp r3, #0
 *   0x0800c2c2  beq #0x800c394
 *   0x0800c2c4  mvn r0, #3
 *   0x0800c2c8  b #0x800c14c
 *   0x0800c2ca  ldr r3, [r6, #8]
 *   0x0800c2cc  cmp r3, #0
 *   0x0800c2ce  beq #0x800c1fa
 *   0x0800c2d0  ldr r2, [r6, #0x10]
 *   0x0800c2d2  cmp r2, #0
 *   0x0800c2d4  beq #0x800c1fa
 *   0x0800c2d6  ldr r1, [pc, #0xc4]
 *   0x0800c2d8  add r2, r3
 *   0x0800c2da  cmp r3, r2
 *   0x0800c2dc  beq #0x800c1fa
 *   0x0800c2de  ldr r0, [r1]
 *   0x0800c2e0  strb r0, [r3], #1
 *   0x0800c2e4  b #0x800c2da
 *   0x0800c2e6  ldr r3, [sp, #8]
 *   0x0800c2e8  cmp r3, #0
 *   0x0800c2ea  beq #0x800c25c
 *   0x0800c2ec  ldr r2, [sp, #0x10]
 *   0x0800c2ee  cmp r2, #0
 *   0x0800c2f0  beq #0x800c25c
 *   0x0800c2f2  ldr r1, [pc, #0xa8]
 *   0x0800c2f4  add r2, r3
 *   0x0800c2f6  cmp r2, r3
 *   0x0800c2f8  beq #0x800c25c
 *   0x0800c2fa  ldrb r0, [r3], #1
 *   0x0800c2fe  str r0, [r1]
 *   0x0800c300  b #0x800c2f6
 *   0x0800c302  ldrh.w r1, [sp, #0x18]
 *   0x0800c306  str r1, [r2, #0x28]
 *   0x0800c308  ldr r1, [sp, #0x10]
 *   0x0800c30a  str r1, [r2, #0x20]
 *   0x0800c30c  str r3, [r2, #0x24]
 *   0x0800c30e  ldrb.w r1, [sp, #4]
 *   0x0800c312  lsls r1, r1, #1
 *   0x0800c314  uxtb r1, r1
 *   0x0800c316  str r1, [r2, #4]
 *   0x0800c318  b #0x800c274
 *   0x0800c31a  ldrh.w r3, [sp, #0x1a]
 *   0x0800c31e  str r3, [r2, #0x28]
 *   0x0800c320  ldr r3, [sp, #0x14]
 *   0x0800c322  str r3, [r2, #0x20]
 *   0x0800c324  movs r3, #0
 *   0x0800c326  str r3, [r2, #0x24]
 *   0x0800c328  ldrb.w r1, [sp, #4]
 *   0x0800c32c  lsls r1, r1, #1
 *   0x0800c32e  uxtb r1, r1
 *   0x0800c330  orr r1, r1, #1
 *   0x0800c334  b #0x800c316
 *   0x0800c336  str r3, [r2, #0x28]
 *   0x0800c338  ldr r3, [sp, #0x10]
 *   0x0800c33a  str r3, [r2, #0x20]
 *   0x0800c33c  ldr r3, [sp, #0x14]
 *   0x0800c33e  str r3, [r2, #0x24]
 *   0x0800c340  ldrb.w r3, [sp, #4]
 *   0x0800c344  lsls r3, r3, #1
 *   0x0800c346  uxtb r3, r3
 *   0x0800c348  str r3, [r2, #4]
 *   0x0800c34a  ldr r3, [pc, #0x58]
 *   0x0800c34c  b #0x800c274
 *   0x0800c34e  ldrb.w r2, [sp, #5]
 *   0x0800c352  subs r2, #1
 *   0x0800c354  cmp r2, #1
 *   0x0800c356  bhi #0x800c2ae
 *   0x0800c358  ldr r2, [sp, #0xc]
 *   0x0800c35a  cmp r2, #0
 *   0x0800c35c  beq #0x800c2ae
 *   0x0800c35e  ldr r1, [sp, #0x14]
 *   0x0800c360  cmp r1, #0
 *   0x0800c362  beq #0x800c2ae
 *   0x0800c364  add r1, r2
 *   0x0800c366  cmp r2, r1
 *   0x0800c368  beq #0x800c2ae
 *   0x0800c36a  ldr r0, [r5]
 *   0x0800c36c  strb r0, [r2], #1
 *   0x0800c370  b #0x800c366
 *   0x0800c372  adds r2, #1
 *   0x0800c374  rsbs r1, r2, #0
 *   0x0800c376  and r1, r1, #0x1f
 *   0x0800c37a  and r2, r2, #0x1f
 *   0x0800c37e  it pl
 *   0x0800c380  rsbs r2, r1, #0
 *   0x0800c382  strb.w r2, [r4, #0x5ea]
 *   0x0800c386  b #0x800c2ba
 *   0x0800c388  adds r3, #1
 *   0x0800c38a  sxtb r3, r3
 *   0x0800c38c  b #0x800c2ba
 *   0x0800c38e  mvn r0, #2
 *   0x0800c392  b #0x800c14c
 *   0x0800c394  mov r0, r3
 *   0x0800c396  b #0x800c14c
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08003f3e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08005170(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b818(uint32_t, uint32_t, uint32_t, uint32_t);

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
__attribute__((section(".text.func_0800c140"), used))
uint32_t boot_0800c140(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0800c140;
L0800c140:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    if (r0 != 0) goto L0800c150;
L0800c148:
    r0 = 0xFFFFFFFFu;
L0800c14c:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800c150:
    r4 = 0x04015000u;
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1512));
    r7 = (r7 & 0x00000003u);
    { int64_t _d = (int64_t)(r7) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000001u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800c2c4;
L0800c160:
    r5 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000004u;
    r2 = 0x00000024u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    r3 = 0x00000B00u;
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r1 = 0x00010001u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r1;
    r1 = (r2 | r3);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    if (fZ) goto L0800c148;
L0800c196:
    if (r3 == 0) goto L0800c19c;
L0800c198:
    if (r2 == 0) goto L0800c1c2;
L0800c19a:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800c19c:
    *(volatile uint8_t *)((_frame + 965)) = (uint8_t)r3;
L0800c1a0:
    r6 = 0xA21E0000u;
L0800c1a2:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005170(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN != fV)) goto L0800c38e;
L0800c1ae:
    r0 = (uint32_t)(uintptr_t)(_frame + 960);
    r0 = ext_0800b818(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 56));
    r7 = sh_lsl(r3, 0x0000001Fu);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0800c1c8;
L0800c1ba:
    r0 = *(volatile uint32_t *)((_frame + 960));
    r0 = ext_0800b808(r0, r1, r2, r3);
    goto L0800c1a2;
L0800c1c2:
    *(volatile uint8_t *)((_frame + 965)) = (uint8_t)r7;
    goto L0800c1a0;
L0800c1c8:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1514));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1515));
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c204;
L0800c1d4:
    r2 = r4 + sh_lsl(r3, 2u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1518));
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r2 = (r2 & 0x0000001Fu);
    r3 = (r3 & 0x0000001Fu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r3 = 0x00000000u - r2;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1514)) = (uint8_t)r3;
    if (r6 == 0) goto L0800c204;
L0800c1f2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L0800c2ca;
L0800c1fa:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08003f3e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 24)) = (uint32_t)r0;
L0800c204:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1515));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r3)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = (r1 & 0x0000001Fu);
    r3 = (r3 & 0x0000001Fu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r3 = 0x00000000u - r1;
    }
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1514));
    r3 = r3 & 0xFFu;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = r4 + sh_lsl(r2, 2u);
    }
    r1 = 0x00010101u;
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1518)) = (uint32_t)r5;
    }
    if (!fZ) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1515)) = (uint8_t)r3;
    }
    r3 = 0xA21E0000u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r2;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r1;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 72)) = (uint32_t)r1;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1512));
    r0 = sh_lsl(r0, 0x0000001Du);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* ittet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r2 = 0x00000003u;
    }
    if (!fN) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80)) = (uint32_t)r2;
    }
    if (fN) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 80)) = (uint32_t)r2;
    }
    if (!fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 22)) = (uint8_t)r1;
    }
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 22)) = (uint8_t)r2;
    }
    r3 = *(volatile uint8_t *)((_frame + 965));
    _res = (r3 & 0x000000FDu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c2e6;
L0800c25c:
    r2 = 0xA21E0000u;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 21)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 965));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c31a;
L0800c26a:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c336;
L0800c26e:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c302;
L0800c272:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800c274:
    r2 = *(volatile uint8_t *)((_frame + 966));
    r5 = 0xA21E0000u;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r3 = (r3 | 0x00000100u);
    }
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 16)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 56)) = (uint32_t)r3;
    r0 = *(volatile uint32_t *)((_frame + 960));
    r0 = ext_0800b808(r0, r1, r2, r3);
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08005170(r0, r1, r2, r3);
    r0 = (uint32_t)(uintptr_t)(_frame + 960);
    r0 = ext_0800b818(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 12));
    r3 = *(volatile uint32_t *)((_frame + 988));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800c388;
L0800c2a2:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08003f3e(r0, r1, r2, r3);
    r3 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c34e;
L0800c2ae:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1514));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1515));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800c372;
L0800c2ba:
    r0 = *(volatile uint32_t *)((_frame + 960));
    r0 = ext_0800b808(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c394;
L0800c2c4:
    r0 = ~0x00000003u;
    goto L0800c14c;
L0800c2ca:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c1fa;
L0800c2d0:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c1fa;
L0800c2d6:
    r1 = 0xA21E0000u;
    r2 = r2 + r3;
L0800c2da:
    { int64_t _d = (int64_t)(r3) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r2)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c1fa;
L0800c2de:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r0;
    r3 += 1;
    goto L0800c2da;
L0800c2e6:
    r3 = *(volatile uint32_t *)((_frame + 968));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c25c;
L0800c2ec:
    r2 = *(volatile uint32_t *)((_frame + 976));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c25c;
L0800c2f2:
    r1 = 0xA21E0000u;
    r2 = r2 + r3;
L0800c2f6:
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c25c;
L0800c2fa:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r3 += 1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1)) = (uint32_t)r0;
    goto L0800c2f6;
L0800c302:
    r1 = *(volatile uint16_t *)((_frame + 984));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 40)) = (uint32_t)r1;
    r1 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 32)) = (uint32_t)r1;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 36)) = (uint32_t)r3;
    r1 = *(volatile uint8_t *)((_frame + 964));
    r1 = sh_lsl(r1, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r1 & 0xFFu;
L0800c316:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r1;
    goto L0800c274;
L0800c31a:
    r3 = *(volatile uint16_t *)((_frame + 986));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 40)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 32)) = (uint32_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 36)) = (uint32_t)r3;
    r1 = *(volatile uint8_t *)((_frame + 964));
    r1 = sh_lsl(r1, 0x00000001u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = r1 & 0xFFu;
    r1 = (r1 | 0x00000001u);
    goto L0800c316;
L0800c336:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 40)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 976));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 32)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)((_frame + 980));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 36)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)((_frame + 964));
    r3 = sh_lsl(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 & 0xFFu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint32_t)r3;
    r3 = 0x01010001u;
    goto L0800c274;
L0800c34e:
    r2 = *(volatile uint8_t *)((_frame + 965));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0800c2ae;
L0800c358:
    r2 = *(volatile uint32_t *)((_frame + 972));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c2ae;
L0800c35e:
    r1 = *(volatile uint32_t *)((_frame + 980));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c2ae;
L0800c364:
    r1 = r1 + r2;
L0800c366:
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c2ae;
L0800c36a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r0;
    r2 += 1;
    goto L0800c366;
L0800c372:
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r1 = (r1 & 0x0000001Fu);
    r2 = (r2 & 0x0000001Fu);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fN) {
        r2 = 0x00000000u - r1;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1514)) = (uint8_t)r2;
    goto L0800c2ba;
L0800c388:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r3 = (uint32_t)((int32_t)(r3 << 24) >> 24);
    goto L0800c2ba;
L0800c38e:
    r0 = ~0x00000002u;
    goto L0800c14c;
L0800c394:
    r0 = r3;
    goto L0800c14c;
    return r0;
}
