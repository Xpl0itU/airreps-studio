/*
 * fn_082e3028 — S865 CM4 image, flash 0x082E3028, 394 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082e3028  push.w {r4, r5, r6, r7, r8, lr}
 *   0x082e302c  ldrb.w r3, [r0, #0x144]
 *   0x082e3030  ldr r5, [pc, #0x180]
 *   0x082e3032  addw r3, r3, #0x56a
 *   0x082e3036  add.w r3, r5, r3, lsl #2
 *   0x082e303a  sub sp, #0x28
 *   0x082e303c  ldr r3, [r3, #4]
 *   0x082e303e  mov r4, r0
 *   0x082e3040  cbz r3, #0x82e3048
 *   0x082e3042  ldrh.w r2, [r0, #0x70]
 *   0x082e3046  str r2, [r3, #0x20]
 *   0x082e3048  ldrb.w r3, [r4, #0x145]
 *   0x082e304c  addw r3, r3, #0x56e
 *   0x082e3050  add.w r3, r5, r3, lsl #2
 *   0x082e3054  ldr r3, [r3, #4]
 *   0x082e3056  cbz r3, #0x82e305e
 *   0x082e3058  ldrh.w r2, [r4, #0x72]
 *   0x082e305c  str r2, [r3, #0x20]
 *   0x082e305e  ldrb.w r1, [r4, #0x6e]
 *   0x082e3062  ldrh.w r2, [r4, #0x58]
 *   0x082e3066  subs r3, r1, #1
 *   0x082e3068  mul r0, r2, r3
 *   0x082e306c  movw r3, #0x4e2
 *   0x082e3070  muls r3, r0, r3
 *   0x082e3072  ldrb r0, [r4]
 *   0x082e3074  cmp r0, #0xa
 *   0x082e3076  beq.w #0x82e319e
 *   0x082e307a  cmp r0, #5
 *   0x082e307c  ite eq
 *   0x082e307e  movs r6, #0x64
 *   0x082e3080  movs r6, #0
 *   0x082e3082  ldr r0, [r4, #0x78]
 *   0x082e3084  strb.w r1, [r4, #0x21c]
 *   0x082e3088  lsls r2, r2, #2
 *   0x082e308a  str.w r2, [r4, #0x20c]
 *   0x082e308e  add r3, r0
 *   0x082e3090  ldr.w r2, [r4, #0x80]
 *   0x082e3094  str.w r2, [r4, #0x210]
 *   0x082e3098  add r3, r6
 *   0x082e309a  ldrh.w r2, [r4, #0x84]
 *   0x082e309e  strh.w r2, [r4, #0x218]
 *   0x082e30a2  movw r6, #0x9c4
 *   0x082e30a6  movw r2, #0x4e2
 *   0x082e30aa  udiv r2, r3, r2
 *   0x082e30ae  lsls r3, r3, #1
 *   0x082e30b0  lsls r2, r2, #2
 *   0x082e30b2  str.w r2, [r4, #0x214]
 *   0x082e30b6  udiv r2, r3, r6
 *   0x082e30ba  mls r3, r6, r2, r3
 *   0x082e30be  strh.w r3, [r4, #0x21a]
 *   0x082e30c2  ldr.w r3, [r4, #0x234]
 *   0x082e30c6  ldr r3, [r3, #0x10]
 *   0x082e30c8  add.w r2, r4, #0x80
 *   0x082e30cc  add r1, sp, #0x20
 *   0x082e30ce  subs r0, r3, r0
 *   0x082e30d0  bl #0x83095d0
 *   0x082e30d4  ldrb.w ip, [r4, #0x68]
 *   0x082e30d8  ldr r6, [sp, #0x20]
 *   0x082e30da  ldrh.w r7, [sp, #0x24]
 *   0x082e30de  str.w r6, [r4, #0x224]
 *   0x082e30e2  strh.w r7, [r4, #0x228]
 *   0x082e30e6  cmp.w ip, #0
 *   0x082e30ea  beq #0x82e31a2
 *   0x082e30ec  ldr r3, [r4, #0x30]
 *   0x082e30ee  ldrd r0, r1, [r3]
 *   0x082e30f2  ldrb.w r3, [r4, #0x145]
 *   0x082e30f6  addw r3, r3, #0x56e
 *   0x082e30fa  add.w r3, r5, r3, lsl #2
 *   0x082e30fe  subs.w r0, r0, ip
 *   0x082e3102  ldr r2, [r3, #4]
 *   0x082e3104  ldrh.w r3, [r4, #0x148]
 *   0x082e3108  ldr r2, [r2, #0x14]
 *   0x082e310a  udiv r2, r2, r3
 *   0x082e310e  sbc r1, r1, #0
 *   0x082e3112  uxtb r2, r2
 *   0x082e3114  movs r3, #0
 *   0x082e3116  bl #0x81cae38
 *   0x082e311a  strb.w r2, [r4, #0x21d]
 *   0x082e311e  ldrb.w ip, [r4, #0x67]
 *   0x082e3122  ldr.w r8, [r4, #0x80]
 *   0x082e3126  ldrb.w r3, [r4, #0x6d]
 *   0x082e312a  str.w r8, [r4, #0x220]
 *   0x082e312e  strb.w r3, [r4, #0x21e]
 *   0x082e3132  cmp.w ip, #0
 *   0x082e3136  beq #0x82e31a8
 *   0x082e3138  ldr r3, [r4, #0x2c]
 *   0x082e313a  ldrd r0, r1, [r3]
 *   0x082e313e  ldrb.w r3, [r4, #0x144]
 *   0x082e3142  addw r3, r3, #0x56a
 *   0x082e3146  add.w r5, r5, r3, lsl #2
 *   0x082e314a  subs.w r0, r0, ip
 *   0x082e314e  ldr r2, [r5, #4]
 *   0x082e3150  ldrh.w r3, [r4, #0x146]
 *   0x082e3154  ldr r2, [r2, #0x14]
 *   0x082e3156  udiv r2, r2, r3
 *   0x082e315a  sbc r1, r1, #0
 *   0x082e315e  uxtb r2, r2
 *   0x082e3160  movs r3, #0
 *   0x082e3162  bl #0x81cae38
 *   0x082e3166  strb.w r2, [r4, #0x21f]
 *   0x082e316a  ldrh.w r3, [r4, #0x21a]
 *   0x082e316e  str r3, [sp, #0x18]
 *   0x082e3170  ldr.w r3, [r4, #0x214]
 *   0x082e3174  str r3, [sp, #0x14]
 *   0x082e3176  ldr r3, [r4, #0x78]
 *   0x082e3178  str r3, [sp, #0x10]
 *   0x082e317a  ldr.w r3, [r4, #0x234]
 *   0x082e317e  ldr r2, [r4, #8]
 *   0x082e3180  ldr r3, [r3, #0x10]
 *   0x082e3182  ldr r0, [pc, #0x34]
 *   0x082e3184  str r6, [sp, #4]
 *   0x082e3186  strd r7, r3, [sp, #8]
 *   0x082e318a  ldrh.w r3, [r4, #0x84]
 *   0x082e318e  str r3, [sp]
 *   0x082e3190  movs r1, #9
 *   0x082e3192  mov r3, r8
 *   0x082e3194  bl #0x8308f40
 *   0x082e3198  add sp, #0x28
 *   0x082e319a  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082e319e  movs r6, #0x64
 *   0x082e31a0  b #0x82e3082
 *   0x082e31a2  strh.w ip, [r4, #0x21c]
 *   0x082e31a6  b #0x82e311e
 *   0x082e31a8  strh.w ip, [r4, #0x21e]
 *   0x082e31ac  str.w ip, [r4, #0x220]
 *   0x082e31b0  b #0x82e316a
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cae38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308f40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083095d0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082e3028(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082e3028;
L082e3028:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 324));
    r5 = 0x04026C30u;
    r3 = r3 + 0x0000056Au;
    r3 = r5 + sh_lsl(r3, 2u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r4 = r0;
    if (r3 == 0) goto L082e3048;
L082e3042:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 112));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint32_t)r2;
L082e3048:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 325));
    r3 = r3 + 0x0000056Eu;
    r3 = r5 + sh_lsl(r3, 2u);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    if (r3 == 0) goto L082e305e;
L082e3058:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 114));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 32)) = (uint32_t)r2;
L082e305e:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 110));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 88));
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r0 = r2 * r3;
    r3 = 0x04E2u;
    r3 = r0 * r3;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r0) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Au)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e319e;
L082e307a:
    { int64_t _d = (int64_t)(r0) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000005u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r6 = 0x00000064u;
    }
    if (!fZ) {
        r6 = 0x00000000u;
    }
L082e3082:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 120));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 540)) = (uint8_t)r1;
    r2 = sh_lsl(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 524)) = (uint32_t)r2;
    r3 = r3 + r0;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 528)) = (uint32_t)r2;
    r3 = r3 + r6;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 132));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 536)) = (uint16_t)r2;
    r6 = 0x09C4u;
    r2 = 0x04E2u;
    r2 = r2 ? (r3 / r2) : 0;
    r3 = sh_lsl(r3, 0x00000001u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsl(r2, 0x00000002u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 532)) = (uint32_t)r2;
    r2 = r6 ? (r3 / r6) : 0;
    r3 = r3 - r6 * r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 538)) = (uint16_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r2 = r4 + 0x00000080u;
    r1 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000020u;
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_083095d0(r0, r1, r2, r3);
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 104));
    r6 = *(volatile uint32_t *)((_frame + 992));
    r7 = *(volatile uint16_t *)((_frame + 996));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 548)) = (uint32_t)r6;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 552)) = (uint16_t)r7;
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e31a2;
L082e30ec:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 48));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3)) + 4);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 325));
    r3 = r3 + 0x0000056Eu;
    r3 = r5 + sh_lsl(r3, 2u);
    { int64_t _d = (int64_t)(r0) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r12)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 328));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    r2 = r3 ? (r2 / r3) : 0;
    { int64_t _d = (int64_t)(r1) - (0x00000000u) - (1 - fC);
      _res = (uint32_t)_d; }
    r1 = _res;
    r2 = r2 & 0xFFu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081cae38(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 541)) = (uint8_t)r2;
L082e311e:
    r12 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 103));
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 128));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 109));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 544)) = (uint32_t)r8;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 542)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r12) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r12) ^ (0x00000000u)) & ((r12) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082e31a8;
L082e3138:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 44));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3));
    r1 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r3)) + 4);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 324));
    r3 = r3 + 0x0000056Au;
    r5 = r5 + sh_lsl(r3, 2u);
    { int64_t _d = (int64_t)(r0) - (r12);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r12)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 326));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 20));
    r2 = r3 ? (r2 / r3) : 0;
    { int64_t _d = (int64_t)(r1) - (0x00000000u) - (1 - fC);
      _res = (uint32_t)_d; }
    r1 = _res;
    r2 = r2 & 0xFFu;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081cae38(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 543)) = (uint8_t)r2;
L082e316a:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 538));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 532));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 120));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 564));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    r0 = 0x060D1CC2u;
    *(volatile uint32_t *)((_frame + 964)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 968)) = r7;
    *(volatile uint32_t *)((uint8_t *)((_frame + 968)) + 4) = r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 132));
    *(volatile uint32_t *)((_frame + 960)) = (uint32_t)r3;
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r8;
    r0 = ext_08308f40(r0, r1, r2, r3);
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082e319e:
    r6 = 0x00000064u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082e3082;
L082e31a2:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 540)) = (uint16_t)r12;
    goto L082e311e;
L082e31a8:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 542)) = (uint16_t)r12;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 544)) = (uint32_t)r12;
    goto L082e316a;
    return r0;
}
