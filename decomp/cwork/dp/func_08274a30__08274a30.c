/*
 * func_08274a30 — S865 CM4 image, flash 0x08274A30, 392 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08274a30  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08274a34  vpush {d8}
 *   0x08274a38  sub sp, #0x44
 *   0x08274a3a  movs r7, #0
 *   0x08274a3c  mov r8, r0
 *   0x08274a3e  mov sb, r1
 *   0x08274a40  mov r6, r2
 *   0x08274a42  movs r1, #0
 *   0x08274a44  movs r2, #0x18
 *   0x08274a46  add r0, sp, #0x28
 *   0x08274a48  vmov s16, r3
 *   0x08274a4c  add r5, sp, #0x10
 *   0x08274a4e  add.w fp, sp, #0x1c
 *   0x08274a52  ldr r4, [sp, #0x70]
 *   0x08274a54  ldrb.w sl, [sp, #0x7c]
 *   0x08274a58  bl #0x82665c0
 *   0x08274a5c  movs r2, #0x18
 *   0x08274a5e  mov r1, r7
 *   0x08274a60  add r0, sp, #0x28
 *   0x08274a62  strd r7, r7, [r5, #4]
 *   0x08274a66  strd r7, r7, [fp, #4]
 *   0x08274a6a  str r7, [sp, #0x10]
 *   0x08274a6c  str r7, [sp, #0x1c]
 *   0x08274a6e  bl #0x828380c
 *   0x08274a72  movs r2, #0xc
 *   0x08274a74  mov r1, r7
 *   0x08274a76  mov r0, r5
 *   0x08274a78  bl #0x828380c
 *   0x08274a7c  movs r2, #0xc
 *   0x08274a7e  mov r1, r7
 *   0x08274a80  mov r0, fp
 *   0x08274a82  bl #0x828380c
 *   0x08274a86  ldr r3, [sp, #0x74]
 *   0x08274a88  cbz r3, #0x8274af6
 *   0x08274a8a  mov r7, r3
 *   0x08274a8c  ldrb r2, [r7], #1
 *   0x08274a90  strh.w r2, [sp, #0x10]
 *   0x08274a94  str r7, [sp, #0x14]
 *   0x08274a96  ldr r3, [sp, #0x78]
 *   0x08274a98  cbz r3, #0x8274b00
 *   0x08274a9a  mov r2, r3
 *   0x08274a9c  mov r7, fp
 *   0x08274a9e  ldrb r1, [r2], #1
 *   0x08274aa2  strh.w r1, [sp, #0x1c]
 *   0x08274aa6  str r2, [sp, #0x20]
 *   0x08274aa8  cbz r4, #0x8274b0c
 *   0x08274aaa  cmp.w r8, #0
 *   0x08274aae  ldrh.w r1, [sp, #0x28]
 *   0x08274ab2  mov.w r2, #1
 *   0x08274ab6  itet eq
 *   0x08274ab8  mov.w sb, #0x7f
 *   0x08274abc  movs r3, #0x40
 *   0x08274abe  movs r3, #0
 *   0x08274ac0  strb.w r2, [sp, #0x3b]
 *   0x08274ac4  strb.w sb, [sp, #0x3a]
 *   0x08274ac8  orrs r3, r1
 *   0x08274aca  strb.w r2, [sp, #0x3d]
 *   0x08274ace  cbnz r4, #0x8274b3c
 *   0x08274ad0  orr r3, r3, #0x13
 *   0x08274ad4  strh.w r3, [sp, #0x28]
 *   0x08274ad8  mov.w r3, #0x800
 *   0x08274adc  strh.w r3, [sp, #0x2a]
 *   0x08274ae0  movs r3, #8
 *   0x08274ae2  strh.w r3, [sp, #0x2e]
 *   0x08274ae6  movs r3, #7
 *   0x08274ae8  strb.w r4, [sp, #0x2c]
 *   0x08274aec  strb.w r4, [sp, #0x2d]
 *   0x08274af0  strb.w r3, [sp, #0x30]
 *   0x08274af4  b #0x8274b88
 *   0x08274af6  cmp.w sl, #1
 *   0x08274afa  it ne
 *   0x08274afc  movs r5, #0
 *   0x08274afe  b #0x8274a96
 *   0x08274b00  cmp.w sl, #1
 *   0x08274b04  ite eq
 *   0x08274b06  mov r7, fp
 *   0x08274b08  movs r7, #0
 *   0x08274b0a  b #0x8274aa8
 *   0x08274b0c  ldr r3, [pc, #0xa8]
 *   0x08274b0e  ldr r1, [pc, #0xac]
 *   0x08274b10  ldr.w r0, [r3, #0x138]
 *   0x08274b14  mov r2, r8
 *   0x08274b16  bl #0x8281ef2
 *   0x08274b1a  cmp r0, #0
 *   0x08274b1c  beq #0x8274aaa
 *   0x08274b1e  strd r5, r7, [sp, #4]
 *   0x08274b22  vmov r2, s16
 *   0x08274b26  str r4, [sp]
 *   0x08274b28  mov r3, r6
 *   0x08274b2a  mov r1, sl
 *   0x08274b2c  mov r0, r8
 *   0x08274b2e  bl #0x8274788
 *   0x08274b32  add sp, #0x44
 *   0x08274b34  vpop {d8}
 *   0x08274b38  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08274b3c  ldrb r2, [r4, #4]
 *   0x08274b3e  cbnz r2, #0x8274b8c
 *   0x08274b40  orr r3, r3, #0x13
 *   0x08274b44  strh.w r3, [sp, #0x28]
 *   0x08274b48  ldrh r3, [r4]
 *   0x08274b4a  strh.w r3, [sp, #0x2a]
 *   0x08274b4e  strb.w r3, [sp, #0x2d]
 *   0x08274b52  movs r2, #0
 *   0x08274b54  lsrs r3, r3, #8
 *   0x08274b56  strb.w r2, [sp, #0x2c]
 *   0x08274b5a  strh.w r3, [sp, #0x2e]
 *   0x08274b5e  ldrb r3, [r4, #0xd]
 *   0x08274b60  strb.w r3, [sp, #0x30]
 *   0x08274b64  movs r2, #7
 *   0x08274b66  ldrb r3, [r4, #5]
 *   0x08274b68  strb.w r3, [sp, #0x31]
 *   0x08274b6c  adds r1, r4, #6
 *   0x08274b6e  add.w r0, sp, #0x32
 *   0x08274b72  bl #0x8283798
 *   0x08274b76  ldrb r3, [r4, #0xe]
 *   0x08274b78  strb.w r3, [sp, #0x39]
 *   0x08274b7c  cbnz r6, #0x8274b88
 *   0x08274b7e  ldrb r2, [r4, #5]
 *   0x08274b80  ldr r3, [pc, #0x3c]
 *   0x08274b82  cmp r2, #0
 *   0x08274b84  it ne
 *   0x08274b86  mov r6, r3
 *   0x08274b88  add r4, sp, #0x28
 *   0x08274b8a  b #0x8274b1e
 *   0x08274b8c  cmp r2, #1
 *   0x08274b8e  bne #0x8274b96
 *   0x08274b90  orr r3, r3, #0x1d
 *   0x08274b94  b #0x8274b44
 *   0x08274b96  cmp r2, #2
 *   0x08274b98  bne #0x8274ba0
 *   0x08274b9a  orr r3, r3, #0x12
 *   0x08274b9e  b #0x8274b44
 *   0x08274ba0  cmp r2, #3
 *   0x08274ba2  bne #0x8274baa
 *   0x08274ba4  orr r3, r3, #0x10
 *   0x08274ba8  b #0x8274b44
 *   0x08274baa  cmp r2, #4
 *   0x08274bac  bne #0x8274bb4
 *   0x08274bae  orr r3, r3, #0x15
 *   0x08274bb2  b #0x8274b44
 *   0x08274bb4  ldr r0, [pc, #0xc]
 *   0x08274bb6  b #0x8274b32
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274788(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ef2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08274a30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08274a30;
L08274a30:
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
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r0;
    r9 = r1;
    r6 = r2;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    s16 = r3;
    r5 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000010u;
    r11 = (uint32_t)(uintptr_t)(_frame + 912) + 0x0000001Cu;
    r4 = *(volatile uint32_t *)((_frame + 1024));
    r10 = *(volatile uint8_t *)((_frame + 1036));
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4)) = r7;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4)) + 4) = r7;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r11 + 4)) = r7;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r11 + 4)) + 4) = r7;
    *(volatile uint32_t *)((_frame + 928)) = (uint32_t)r7;
    *(volatile uint32_t *)((_frame + 940)) = (uint32_t)r7;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r5;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r2 = 0x0000000Cu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r11;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1028));
    if (r3 == 0) goto L08274af6;
L08274a8a:
    r7 = r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    r7 += 1;
    *(volatile uint16_t *)((_frame + 928)) = (uint16_t)r2;
    *(volatile uint32_t *)((_frame + 932)) = (uint32_t)r7;
L08274a96:
    r3 = *(volatile uint32_t *)((_frame + 1032));
    if (r3 == 0) goto L08274b00;
L08274a9a:
    r2 = r3;
    r7 = r11;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    r2 += 1;
    *(volatile uint16_t *)((_frame + 940)) = (uint16_t)r1;
    *(volatile uint32_t *)((_frame + 944)) = (uint32_t)r2;
L08274aa8:
    if (r4 == 0) goto L08274b0c;
L08274aaa:
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)((_frame + 952));
    r2 = 0x00000001u;
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r9 = 0x0000007Fu;
    }
    if (!fZ) {
        r3 = 0x00000040u;
    }
    if (fZ) {
        r3 = 0x00000000u;
    }
    *(volatile uint8_t *)((_frame + 971)) = (uint8_t)r2;
    *(volatile uint8_t *)((_frame + 970)) = (uint8_t)r9;
    r3 = (r3 | r1);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 973)) = (uint8_t)r2;
    if (r4 != 0) goto L08274b3c;
L08274ad0:
    r3 = (r3 | 0x00000013u);
    *(volatile uint16_t *)((_frame + 952)) = (uint16_t)r3;
    r3 = 0x00000800u;
    *(volatile uint16_t *)((_frame + 954)) = (uint16_t)r3;
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)((_frame + 958)) = (uint16_t)r3;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 957)) = (uint8_t)r4;
    *(volatile uint8_t *)((_frame + 960)) = (uint8_t)r3;
    goto L08274b88;
L08274af6:
    { int64_t _d = (int64_t)(r10) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000001u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r5 = 0x00000000u;
    }
    goto L08274a96;
L08274b00:
    { int64_t _d = (int64_t)(r10) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r10) ^ (0x00000001u)) & ((r10) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r7 = r11;
    }
    if (!fZ) {
        r7 = 0x00000000u;
    }
    goto L08274aa8;
L08274b0c:
    r3 = 0x14241518u;
    r1 = 0x08273871u;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 312));
    r2 = r8;
    r0 = ext_08281ef2(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08274aaa;
L08274b1e:
    *(volatile uint32_t *)((_frame + 916)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 916)) + 4) = r7;
    r2 = s16;
    *(volatile uint32_t *)((_frame + 912)) = (uint32_t)r4;
    r3 = r6;
    r1 = r10;
    r0 = r8;
    r0 = ext_08274788(r0, r1, r2, r3);
L08274b32:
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
L08274b3c:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r2 != 0) goto L08274b8c;
L08274b40:
    r3 = (r3 | 0x00000013u);
L08274b44:
    *(volatile uint16_t *)((_frame + 952)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint16_t *)((_frame + 954)) = (uint16_t)r3;
    *(volatile uint8_t *)((_frame + 957)) = (uint8_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = sh_lsr(r3, 0x00000008u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r2;
    *(volatile uint16_t *)((_frame + 958)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint8_t *)((_frame + 960)) = (uint8_t)r3;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint8_t *)((_frame + 961)) = (uint8_t)r3;
    { uint64_t _s = (uint64_t)(r4) + (0x00000006u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000006u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000032u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    *(volatile uint8_t *)((_frame + 969)) = (uint8_t)r3;
    if (r6 != 0) goto L08274b88;
L08274b7e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = 0x14241532u;
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* it: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r6 = r3;
    }
L08274b88:
    r4 = (uint32_t)(uintptr_t)(_frame + 912) + 0x00000028u;
    goto L08274b1e;
L08274b8c:
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274b96;
L08274b90:
    r3 = (r3 | 0x0000001Du);
    goto L08274b44;
L08274b96:
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274ba0;
L08274b9a:
    r3 = (r3 | 0x00000012u);
    goto L08274b44;
L08274ba0:
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274baa;
L08274ba4:
    r3 = (r3 | 0x00000010u);
    goto L08274b44;
L08274baa:
    { int64_t _d = (int64_t)(r2) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000004u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08274bb4;
L08274bae:
    r3 = (r3 | 0x00000015u);
    goto L08274b44;
L08274bb4:
    r0 = 0x03FFFFF1u;
    goto L08274b32;
    return r0;
}
