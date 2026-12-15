/*
 * func_081fdd20 — S865 CM4 image, flash 0x081FDD20, 282 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x081fdd20  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x081fdd22  mov r4, r0
 *   0x081fdd24  bl #0x8221b84
 *   0x081fdd28  mov r5, r0
 *   0x081fdd2a  cmp r4, #0
 *   0x081fdd2c  beq.w #0x81fde36
 *   0x081fdd30  ldr r6, [pc, #0x108]
 *   0x081fdd32  ldrb r3, [r6]
 *   0x081fdd34  lsls r0, r3, #0x1f
 *   0x081fdd36  bmi #0x81fde36
 *   0x081fdd38  ldrb r3, [r4, #0xd]
 *   0x081fdd3a  str r3, [sp, #8]
 *   0x081fdd3c  ldrb r3, [r4, #0xc]
 *   0x081fdd3e  ldr r1, [pc, #0x100]
 *   0x081fdd40  ldr r0, [pc, #0x100]
 *   0x081fdd42  strd r5, r3, [sp]
 *   0x081fdd46  movs r2, #4
 *   0x081fdd48  ldr r3, [r4]
 *   0x081fdd4a  bl #0x8309260
 *   0x081fdd4e  cmp r5, #0x40
 *   0x081fdd50  bne #0x81fde22
 *   0x081fdd52  mov r0, r4
 *   0x081fdd54  bl #0x81ff37c
 *   0x081fdd58  mov r5, r0
 *   0x081fdd5a  cbnz r0, #0x81fdd6a
 *   0x081fdd5c  ldr r1, [pc, #0xe8]
 *   0x081fdd5e  movw r2, #0x145
 *   0x081fdd62  add.w r0, r1, #0x5b
 *   0x081fdd66  bl #0x8267e20
 *   0x081fdd6a  ldrb r3, [r5, #0xa]
 *   0x081fdd6c  str r3, [sp, #4]
 *   0x081fdd6e  ldrb r3, [r4, #0xc]
 *   0x081fdd70  ldr r1, [pc, #0xd8]
 *   0x081fdd72  ldr r0, [pc, #0xd0]
 *   0x081fdd74  str r3, [sp]
 *   0x081fdd76  movs r2, #3
 *   0x081fdd78  ldrb r3, [r4, #0xd]
 *   0x081fdd7a  bl #0x8309260
 *   0x081fdd7e  bl #0x82832d0
 *   0x081fdd82  ldrb r3, [r4, #0xd]
 *   0x081fdd84  cmp r3, #3
 *   0x081fdd86  bne #0x81fddb0
 *   0x081fdd88  ldrb r3, [r4, #0xc]
 *   0x081fdd8a  cbnz r3, #0x81fddb0
 *   0x081fdd8c  ldrb r3, [r5, #0xa]
 *   0x081fdd8e  cbz r3, #0x81fdd96
 *   0x081fdd90  subs r2, r3, #2
 *   0x081fdd92  cmp r2, #1
 *   0x081fdd94  bhi #0x81fddfa
 *   0x081fdd96  mov r1, r4
 *   0x081fdd98  add.w r0, r4, #8
 *   0x081fdd9c  bl #0x82955e0
 *   0x081fdda0  cbnz r0, #0x81fddb0
 *   0x081fdda2  movs r2, #2
 *   0x081fdda4  mov r3, r0
 *   0x081fdda6  strb r2, [r4, #0xc]
 *   0x081fdda8  mov r1, r4
 *   0x081fddaa  movs r0, #8
 *   0x081fddac  bl #0x81ffbf0
 *   0x081fddb0  ldrb r2, [r4, #0xd]
 *   0x081fddb2  ldrb r3, [r6]
 *   0x081fddb4  cbz r2, #0x81fddba
 *   0x081fddb6  lsls r1, r3, #0x1d
 *   0x081fddb8  bpl #0x81fddf0
 *   0x081fddba  lsls r2, r3, #0x1c
 *   0x081fddbc  itttt mi
 *   0x081fddbe  bic r3, r3, #8
 *   0x081fddc2  strb r3, [r6]
 *   0x081fddc4  movs r3, #0
 *   0x081fddc6  str r3, [r6, #4]
 *   0x081fddc8  ldrb r3, [r4, #0xc]
 *   0x081fddca  subs r2, r3, #2
 *   0x081fddcc  cmp r2, #1
 *   0x081fddce  bhi #0x81fde16
 *   0x081fddd0  ldrb r2, [r5, #0xa]
 *   0x081fddd2  cmp r2, #3
 *   0x081fddd4  bls #0x81fde16
 *   0x081fddd6  movs r1, #0
 *   0x081fddd8  mov r0, r4
 *   0x081fddda  bl #0x81fde74
 *   0x081fddde  mov r3, r0
 *   0x081fdde0  cbz r0, #0x81fde08
 *   0x081fdde2  ldrb r2, [r5, #0xa]
 *   0x081fdde4  str r2, [sp]
 *   0x081fdde6  ldr r1, [pc, #0x68]
 *   0x081fdde8  ldr r0, [pc, #0x58]
 *   0x081fddea  movs r2, #2
 *   0x081fddec  bl #0x8309260
 *   0x081fddf0  add sp, #0x10
 *   0x081fddf2  pop.w {r4, r5, r6, lr}
 *   0x081fddf6  b.w #0x82832ec
 *   0x081fddfa  cmp r3, #3
 *   0x081fddfc  bls #0x81fddb0
 *   0x081fddfe  movs r1, #1
 *   0x081fde00  mov r0, r4
 *   0x081fde02  bl #0x81fde74
 *   0x081fde06  b #0x81fdda0
 *   0x081fde08  movs r2, #1
 *   0x081fde0a  strb r2, [r4, #0xc]
 *   0x081fde0c  mov r1, r4
 *   0x081fde0e  movs r0, #8
 *   0x081fde10  bl #0x81ffbf0
 *   0x081fde14  b #0x81fddf0
 *   0x081fde16  cmp r3, #0
 *   0x081fde18  bne #0x81fddf0
 *   0x081fde1a  movs r2, #2
 *   0x081fde1c  strb r2, [r4, #0xf]
 *   0x081fde1e  mov r2, r3
 *   0x081fde20  b #0x81fde0c
 *   0x081fde22  cmp r5, #0x20
 *   0x081fde24  bne #0x81fde32
 *   0x081fde26  mov r0, r4
 *   0x081fde28  add sp, #0x10
 *   0x081fde2a  pop.w {r4, r5, r6, lr}
 *   0x081fde2e  b.w #0x81fdca4
 *   0x081fde32  cmp r5, #0x10
 *   0x081fde34  beq #0x81fde26
 *   0x081fde36  add sp, #0x10
 *   0x081fde38  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fde74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ff37c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081ffbf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08221b84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267e20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082955e0(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_081fdd20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081fdd20;
L081fdd20:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    r0 = ext_08221b84(r0, r1, r2, r3);
    r5 = r0;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fde36;
L081fdd30:
    r6 = 0x14231EE8u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    r0 = sh_lsl(r3, 0x0000001Fu);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L081fde36;
L081fdd38:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r1 = 0x0605DDE2u;
    r0 = 0x08338C50u;
    *(volatile uint32_t *)((_frame + 992)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_08309260(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000040u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fde22;
L081fdd52:
    r0 = r4;
    r0 = ext_081ff37c(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L081fdd6a;
L081fdd5c:
    r1 = 0x0605DE58u;
    r2 = 0x0145u;
    r0 = r1 + 0x0000005Bu;
    r0 = ext_08267e20(r0, r1, r2, r3);
L081fdd6a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r1 = 0x0605DEC5u;
    r0 = 0x08338C50u;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fddb0;
L081fdd88:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    if (r3 != 0) goto L081fddb0;
L081fdd8c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    if (r3 == 0) goto L081fdd96;
L081fdd90:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081fddfa;
L081fdd96:
    r1 = r4;
    r0 = r4 + 0x00000008u;
    r0 = ext_082955e0(r0, r1, r2, r3);
L081fdda0:
    if (r0 != 0) goto L081fddb0;
L081fdda2:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r2;
    r1 = r4;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ffbf0(r0, r1, r2, r3);
L081fddb0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    if (r2 == 0) goto L081fddba;
L081fddb6:
    r1 = sh_lsl(r3, 0x0000001Du);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L081fddf0;
L081fddba:
    r2 = sh_lsl(r3, 0x0000001Cu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    /* itttt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fN) {
        r3 = (r3 & ~0x00000008u);
    }
    if (fN) {
        *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
    }
    if (fN) {
        r3 = 0x00000000u;
    }
    if (fN) {
        *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 4)) = (uint32_t)r3;
    }
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L081fde16;
L081fddd0:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081fde16;
L081fddd6:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_081fde74(r0, r1, r2, r3);
    r3 = r0;
    if (r0 == 0) goto L081fde08;
L081fdde2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = 0x0605DF27u;
    r0 = 0x08338C50u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L081fddf0:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081fddfa:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L081fddb0;
L081fddfe:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_081fde74(r0, r1, r2, r3);
    goto L081fdda0;
L081fde08:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r2;
L081fde0c:
    r1 = r4;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081ffbf0(r0, r1, r2, r3);
    goto L081fddf0;
L081fde16:
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fddf0;
L081fde1a:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15)) = (uint8_t)r2;
    r2 = r3;
    goto L081fde0c;
L081fde22:
    { int64_t _d = (int64_t)(r5) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000020u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L081fde32;
L081fde26:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
L081fde32:
    { int64_t _d = (int64_t)(r5) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000010u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L081fde26;
L081fde36:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
