/*
 * func_08272a9c — S865 CM4 image, flash 0x08272A9C, 270 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08272a9c  push.w {r4, r5, r6, r7, r8, sb, lr}
 *   0x08272aa0  mov sb, r0
 *   0x08272aa2  sub sp, #0x1c
 *   0x08272aa4  mov r5, r1
 *   0x08272aa6  mov r6, r2
 *   0x08272aa8  mov r0, r3
 *   0x08272aaa  cbz r3, #0x8272ab8
 *   0x08272aac  mvn r3, #0xef000000
 *   0x08272ab0  cmp r1, r3
 *   0x08272ab2  beq #0x8272b12
 *   0x08272ab4  bl #0x8281a7a
 *   0x08272ab8  mov r4, r0
 *   0x08272aba  ldr.w r8, [pc, #0x11c]
 *   0x08272abe  ldr r1, [pc, #0xec]
 *   0x08272ac0  ldr.w r3, [r8, #0x128]
 *   0x08272ac4  ldr r0, [pc, #0xe8]
 *   0x08272ac6  str r6, [sp]
 *   0x08272ac8  strd r4, r3, [sp, #4]
 *   0x08272acc  movs r2, #4
 *   0x08272ace  mov r3, r5
 *   0x08272ad0  bl #0x81fc2e4
 *   0x08272ad4  mov r7, r8
 *   0x08272ad6  cmp.w sb, #0
 *   0x08272ada  beq #0x8272b16
 *   0x08272adc  bl #0x8283290
 *   0x08272ae0  ldr r2, [pc, #0xd0]
 *   0x08272ae2  movw r3, #0xa46
 *   0x08272ae6  add.w r1, r2, #0x49
 *   0x08272aea  movs r0, #0
 *   0x08272aec  bl #0x81fc7fc
 *   0x08272af0  movs r3, #1
 *   0x08272af2  add.w r0, r8, #0x128
 *   0x08272af6  strb.w r3, [sp, #0x14]
 *   0x08272afa  bl #0x8274398
 *   0x08272afe  ldr r1, [pc, #0xb8]
 *   0x08272b00  ldr r0, [pc, #0xb8]
 *   0x08272b02  add r2, sp, #0x14
 *   0x08272b04  bl #0x8272104
 *   0x08272b08  mov r4, r0
 *   0x08272b0a  mov r0, r4
 *   0x08272b0c  add sp, #0x1c
 *   0x08272b0e  pop.w {r4, r5, r6, r7, r8, sb, pc}
 *   0x08272b12  movs r4, #0
 *   0x08272b14  b #0x8272aba
 *   0x08272b16  cbnz r4, #0x8272b70
 *   0x08272b18  ldr r3, [pc, #0xa4]
 *   0x08272b1a  cmp r5, r3
 *   0x08272b1c  bne #0x8272b28
 *   0x08272b1e  lsrs r3, r6, #8
 *   0x08272b20  cmp r3, #1
 *   0x08272b22  bne #0x8272b84
 *   0x08272b24  strb.w r6, [r8, #0x15d]
 *   0x08272b28  ldr.w r5, [r7, #0x128]
 *   0x08272b2c  cbz r5, #0x8272b70
 *   0x08272b2e  mov r4, r5
 *   0x08272b30  ldr r3, [r4], #0x13
 *   0x08272b34  str.w r3, [r7, #0x128]
 *   0x08272b38  ldrh r2, [r5, #0x14]
 *   0x08272b3a  movw r3, #0x2042
 *   0x08272b3e  cmp r2, r3
 *   0x08272b40  bne #0x8272b4c
 *   0x08272b42  lsrs r0, r6, #8
 *   0x08272b44  cmp r0, #1
 *   0x08272b46  bne #0x8272b4c
 *   0x08272b48  bl #0x8271234
 *   0x08272b4c  mov r1, r4
 *   0x08272b4e  ldr r3, [pc, #0x74]
 *   0x08272b50  ldrh r0, [r5, #0x14]
 *   0x08272b52  mov r2, r6
 *   0x08272b54  bl #0x826c668
 *   0x08272b58  mov r4, r0
 *   0x08272b5a  cmp r0, #0
 *   0x08272b5c  beq #0x8272b0a
 *   0x08272b5e  ldr r0, [pc, #0x68]
 *   0x08272b60  mov r1, r5
 *   0x08272b62  movs r2, #0
 *   0x08272b64  bl #0x8281ea4
 *   0x08272b68  movs r1, #1
 *   0x08272b6a  movs r0, #0
 *   0x08272b6c  bl #0x827117c
 *   0x08272b70  ldr r0, [pc, #0x54]
 *   0x08272b72  bl #0x8274398
 *   0x08272b76  uxtb r3, r6
 *   0x08272b78  cmp r3, #1
 *   0x08272b7a  bne #0x8272b92
 *   0x08272b7c  ldr r0, [pc, #0x4c]
 *   0x08272b7e  movs r2, #0
 *   0x08272b80  mov r1, r4
 *   0x08272b82  b #0x8272b04
 *   0x08272b84  movs r1, #1
 *   0x08272b86  mov r0, r4
 *   0x08272b88  strb.w r4, [r8, #0x15d]
 *   0x08272b8c  bl #0x827117c
 *   0x08272b90  b #0x8272b28
 *   0x08272b92  cmp r3, #3
 *   0x08272b94  bne #0x8272b9e
 *   0x08272b96  ldr r0, [pc, #0x38]
 *   0x08272b98  movs r2, #0
 *   0x08272b9a  mov r1, r4
 *   0x08272b9c  b #0x8272b04
 *   0x08272b9e  ldr r1, [pc, #0x34]
 *   0x08272ba0  ldr r0, [pc, #0xc]
 *   0x08272ba2  movs r2, #1
 *   0x08272ba4  bl #0x81fc310
 *   0x08272ba8  b #0x8272b0a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826c668(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827117c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271234(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272104(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08274398(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a7a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283290(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08272a9c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08272a9c;
L08272a9c:
    *(uint32_t *)(_frame + 996) = r4;
    *(uint32_t *)(_frame + 1000) = r5;
    *(uint32_t *)(_frame + 1004) = r6;
    *(uint32_t *)(_frame + 1008) = r7;
    *(uint32_t *)(_frame + 1012) = r8;
    *(uint32_t *)(_frame + 1016) = r9;
    *(uint32_t *)(_frame + 1020) = lr_;
    r9 = r0;
    r5 = r1;
    r6 = r2;
    r0 = r3;
    if (r3 == 0) goto L08272ab8;
L08272aac:
    r3 = ~0xEF000000u;
    { int64_t _d = (int64_t)(r1) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r3)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272b12;
L08272ab4:
    r0 = ext_08281a7a(r0, r1, r2, r3);
L08272ab8:
    r4 = r0;
L08272aba:
    r8 = 0x14241518u;
    r1 = 0x060494EDu;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 296));
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r6;
    *(volatile uint32_t *)((_frame + 972)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 972)) + 4) = r3;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = r5;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r7 = r8;
    { int64_t _d = (int64_t)(r9) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r9) ^ (0x00000000u)) & ((r9) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272b16;
L08272adc:
    r0 = ext_08283290(r0, r1, r2, r3);
    r2 = 0x060D69F3u;
    r3 = 0x0A46u;
    r1 = r2 + 0x00000049u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r8 + 0x00000128u;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r3;
    r0 = ext_08274398(r0, r1, r2, r3);
    r1 = 0x03FFFFF1u;
    r0 = 0x24000003u;
    r2 = (uint32_t)(uintptr_t)(_frame + 968) + 0x00000014u;
L08272b04:
    r0 = ext_08272104(r0, r1, r2, r3);
    r4 = r0;
L08272b0a:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 996);
    r5 = *(uint32_t *)(_frame + 1000);
    r6 = *(uint32_t *)(_frame + 1004);
    r7 = *(uint32_t *)(_frame + 1008);
    r8 = *(uint32_t *)(_frame + 1012);
    r9 = *(uint32_t *)(_frame + 1016);
    return r0;
L08272b12:
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08272aba;
L08272b16:
    if (r4 != 0) goto L08272b70;
L08272b18:
    r3 = 0x0C002042u;
    { int64_t _d = (int64_t)(r5) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r3)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08272b28;
L08272b1e:
    r3 = sh_lsr(r6, 0x00000008u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08272b84;
L08272b24:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 349)) = (uint8_t)r6;
L08272b28:
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 296));
    if (r5 == 0) goto L08272b70;
L08272b2e:
    r4 = r5;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r4 += 19;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 296)) = (uint32_t)r3;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r3 = 0x2042u;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08272b4c;
L08272b42:
    r0 = sh_lsr(r6, 0x00000008u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08272b4c;
L08272b48:
    r0 = ext_08271234(r0, r1, r2, r3);
L08272b4c:
    r1 = r4;
    r3 = 0x08272A9Du;
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 20));
    r2 = r6;
    r0 = ext_0826c668(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08272b0a;
L08272b5e:
    r0 = 0x14241640u;
    r1 = r5;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0827117c(r0, r1, r2, r3);
L08272b70:
    r0 = 0x14241640u;
    r0 = ext_08274398(r0, r1, r2, r3);
    r3 = r6 & 0xFFu;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08272b92;
L08272b7c:
    r0 = 0x10000007u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    goto L08272b04;
L08272b84:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 349)) = (uint8_t)r4;
    r0 = ext_0827117c(r0, r1, r2, r3);
    goto L08272b28;
L08272b92:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08272b9e;
L08272b96:
    r0 = 0x10000032u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r4;
    goto L08272b04;
L08272b9e:
    r1 = 0x06049454u;
    r0 = 0x0830F803u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    goto L08272b0a;
    return r0;
}
