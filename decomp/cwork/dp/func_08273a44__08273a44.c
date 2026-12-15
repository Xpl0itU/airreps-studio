/*
 * func_08273a44 — S865 CM4 image, flash 0x08273A44, 232 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08273a44  push {r4, r5, r6, r7, lr}
 *   0x08273a46  sub sp, #0x24
 *   0x08273a48  mov r4, r2
 *   0x08273a4a  mov r5, r0
 *   0x08273a4c  mov r7, r1
 *   0x08273a4e  str r2, [sp]
 *   0x08273a50  mov r3, r0
 *   0x08273a52  ldr r1, [pc, #0xd8]
 *   0x08273a54  ldr r0, [pc, #0xd8]
 *   0x08273a56  movs r2, #2
 *   0x08273a58  bl #0x81fc2e4
 *   0x08273a5c  cbnz r4, #0x8273a70
 *   0x08273a5e  ldr r1, [pc, #0xd4]
 *   0x08273a60  ldr r0, [pc, #0xcc]
 *   0x08273a62  mov r2, r4
 *   0x08273a64  bl #0x81fc310
 *   0x08273a68  ldr r5, [pc, #0xcc]
 *   0x08273a6a  mov r0, r5
 *   0x08273a6c  add sp, #0x24
 *   0x08273a6e  pop {r4, r5, r6, r7, pc}
 *   0x08273a70  bl #0x82832d0
 *   0x08273a74  ldr r3, [pc, #0xc4]
 *   0x08273a76  ldr r1, [pc, #0xc8]
 *   0x08273a78  ldr.w r0, [r3, #0x138]
 *   0x08273a7c  mov r2, r5
 *   0x08273a7e  bl #0x8281ef2
 *   0x08273a82  mov r6, r0
 *   0x08273a84  cbnz r0, #0x8273a98
 *   0x08273a86  ldr r1, [pc, #0xbc]
 *   0x08273a88  ldr r0, [pc, #0xa4]
 *   0x08273a8a  mov r3, r5
 *   0x08273a8c  movs r2, #1
 *   0x08273a8e  bl #0x81fc310
 *   0x08273a92  bl #0x82832ec
 *   0x08273a96  b #0x8273a68
 *   0x08273a98  ldrb r2, [r0, #0xc]
 *   0x08273a9a  subs r3, r2, #2
 *   0x08273a9c  cmp r3, #1
 *   0x08273a9e  bhi #0x8273aac
 *   0x08273aa0  ldr r1, [pc, #0xa4]
 *   0x08273aa2  ldr r0, [pc, #0x8c]
 *   0x08273aa4  movs r2, #0
 *   0x08273aa6  bl #0x81fc310
 *   0x08273aaa  b #0x8273a92
 *   0x08273aac  movs r3, #1
 *   0x08273aae  strb.w r3, [sp, #0x11]
 *   0x08273ab2  ldrh.w r3, [r4, #1]
 *   0x08273ab6  strh.w r3, [sp, #0x13]
 *   0x08273aba  ldrb r3, [r4, #3]
 *   0x08273abc  strb.w r3, [sp, #0x15]
 *   0x08273ac0  movw r3, #0x2039
 *   0x08273ac4  ldrb r0, [r4]
 *   0x08273ac6  strh.w r3, [sp, #0x18]
 *   0x08273aca  movs r3, #6
 *   0x08273acc  strb.w r3, [sp, #0x1a]
 *   0x08273ad0  add r3, sp, #0x10
 *   0x08273ad2  str.w r3, [sp, #0x1b]
 *   0x08273ad6  lsls r3, r0, #8
 *   0x08273ad8  orr.w r1, r3, r7, lsl #16
 *   0x08273adc  strb.w r0, [sp, #0x10]
 *   0x08273ae0  strb.w r5, [sp, #0x12]
 *   0x08273ae4  orrs r1, r5
 *   0x08273ae6  cbnz r2, #0x8273af4
 *   0x08273ae8  cmp r0, #1
 *   0x08273aea  bne #0x8273af4
 *   0x08273aec  str r1, [sp, #0xc]
 *   0x08273aee  bl #0x8271234
 *   0x08273af2  ldr r1, [sp, #0xc]
 *   0x08273af4  ldr r2, [pc, #0x54]
 *   0x08273af6  add r0, sp, #0x18
 *   0x08273af8  bl #0x826bfb0
 *   0x08273afc  mov r5, r0
 *   0x08273afe  cbz r0, #0x8273b0e
 *   0x08273b00  movs r1, #1
 *   0x08273b02  movs r0, #0
 *   0x08273b04  bl #0x827117c
 *   0x08273b08  bl #0x82832ec
 *   0x08273b0c  b #0x8273a6a
 *   0x08273b0e  ldrb r3, [r6, #0xc]
 *   0x08273b10  cbnz r3, #0x8273b1e
 *   0x08273b12  ldrb r3, [r4]
 *   0x08273b14  cmp r3, #1
 *   0x08273b16  bne #0x8273b08
 *   0x08273b18  movs r3, #2
 *   0x08273b1a  strb r3, [r6, #0xc]
 *   0x08273b1c  b #0x8273b08
 *   0x08273b1e  cmp r3, #1
 *   0x08273b20  bne #0x8273b08
 *   0x08273b22  ldrb r3, [r4]
 *   0x08273b24  cmp r3, #0
 *   0x08273b26  bne #0x8273b08
 *   0x08273b28  movs r3, #3
 *   0x08273b2a  b #0x8273b1a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827117c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271234(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08273a44(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08273a44;
L08273a44:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r2;
    r5 = r0;
    r7 = r1;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r3 = r0;
    r1 = 0x060484B2u;
    r0 = 0x0830F803u;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r4 != 0) goto L08273a70;
L08273a5e:
    r1 = 0x06048444u;
    r0 = 0x0830F803u;
    r2 = r4;
    r0 = ext_081fc310(r0, r1, r2, r3);
L08273a68:
    r5 = 0x03FFFFF1u;
L08273a6a:
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08273a70:
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = 0x14241518u;
    r1 = 0x08273871u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 312));
    r2 = r5;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L08273a98;
L08273a86:
    r1 = 0x060483DAu;
    r0 = 0x0830F803u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
L08273a92:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08273a68;
L08273a98:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 12));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08273aac;
L08273aa0:
    r1 = 0x06048384u;
    r0 = 0x0830F803u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    goto L08273a92;
L08273aac:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 985)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint16_t *)((_frame + 987)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    *(volatile uint8_t *)((_frame + 989)) = (uint8_t)r3;
    r3 = 0x2039u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r3;
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r3;
    r3 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000010u;
    *(volatile uint32_t *)((_frame + 995)) = (uint32_t)r3;
    r3 = sh_lsl(r0, 0x00000008u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = (r3 | sh_lsl(r7, 16u));
    *(volatile uint8_t *)((_frame + 984)) = (uint8_t)r0;
    *(volatile uint8_t *)((_frame + 986)) = (uint8_t)r5;
    r1 = (r1 | r5);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (r2 != 0) goto L08273af4;
L08273ae8:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273af4;
L08273aec:
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r1;
    r0 = ext_08271234(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 980));
L08273af4:
    r2 = 0x08273E95u;
    r0 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000018u;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08273b0e;
L08273b00:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827117c(r0, r1, r2, r3);
L08273b08:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08273a6a;
L08273b0e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12));
    if (r3 != 0) goto L08273b1e;
L08273b12:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273b08;
L08273b18:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08273b1a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 12)) = (uint8_t)r3;
    goto L08273b08;
L08273b1e:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273b08;
L08273b22:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08273b08;
L08273b28:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08273b1a;
    return r0;
}
