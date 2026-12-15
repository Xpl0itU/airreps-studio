/*
 * func_08271b04 — S865 CM4 image, flash 0x08271B04, 422 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08271b04  push.w {r4, r5, r6, r7, r8, lr}
 *   0x08271b08  ldr r5, [pc, #0x1a0]
 *   0x08271b0a  sub sp, #0x28
 *   0x08271b0c  mov r4, r0
 *   0x08271b0e  bl #0x82832d0
 *   0x08271b12  ldr r1, [pc, #0x19c]
 *   0x08271b14  ldr r0, [pc, #0x19c]
 *   0x08271b16  movs r2, #0
 *   0x08271b18  bl #0x81fc2e4
 *   0x08271b1c  ldrb.w r8, [r5, #0x15c]
 *   0x08271b20  adds r6, r4, #5
 *   0x08271b22  cmp.w r8, #0
 *   0x08271b26  beq #0x8271bc4
 *   0x08271b28  movs r2, #0x16
 *   0x08271b2a  movs r1, #0
 *   0x08271b2c  add r0, sp, #0x10
 *   0x08271b2e  bl #0x82665c0
 *   0x08271b32  ldrb r2, [r4, #1]
 *   0x08271b34  ldrb r3, [r4]
 *   0x08271b36  orr.w r3, r3, r2, lsl #8
 *   0x08271b3a  strh.w r3, [sp]
 *   0x08271b3e  ldrb r2, [r4, #3]
 *   0x08271b40  ldrb r3, [r4, #2]
 *   0x08271b42  orr.w r3, r3, r2, lsl #8
 *   0x08271b46  strh.w r3, [sp, #2]
 *   0x08271b4a  ldrb r2, [r4, #0xe]
 *   0x08271b4c  ldrb r3, [r4, #0xd]
 *   0x08271b4e  orr.w r3, r3, r2, lsl #8
 *   0x08271b52  strh.w r3, [sp, #4]
 *   0x08271b56  ldrb r2, [r4, #0x10]
 *   0x08271b58  ldrb r3, [r4, #0xf]
 *   0x08271b5a  orr.w r3, r3, r2, lsl #8
 *   0x08271b5e  strh.w r3, [sp, #6]
 *   0x08271b62  ldrb r2, [r4, #0x12]
 *   0x08271b64  ldrb r3, [r4, #0x11]
 *   0x08271b66  orr.w r3, r3, r2, lsl #8
 *   0x08271b6a  strh.w r3, [sp, #8]
 *   0x08271b6e  ldrb r2, [r4, #0x14]
 *   0x08271b70  ldrb r3, [r4, #0x13]
 *   0x08271b72  orr.w r3, r3, r2, lsl #8
 *   0x08271b76  strh.w r3, [sp, #0xa]
 *   0x08271b7a  ldrb r2, [r4, #0x16]
 *   0x08271b7c  ldrb r3, [r4, #0x15]
 *   0x08271b7e  orr.w r3, r3, r2, lsl #8
 *   0x08271b82  strh.w r3, [sp, #0xc]
 *   0x08271b86  ldrb r2, [r4, #0x18]
 *   0x08271b88  ldrb r3, [r4, #0x17]
 *   0x08271b8a  orr.w r3, r3, r2, lsl #8
 *   0x08271b8e  strh.w r3, [sp, #0xe]
 *   0x08271b92  ldrb r3, [r4, #4]
 *   0x08271b94  strb.w r3, [sp, #0x10]
 *   0x08271b98  movs r2, #7
 *   0x08271b9a  ldrb r3, [r4, #0xc]
 *   0x08271b9c  strb.w r3, [sp, #0x11]
 *   0x08271ba0  mov r1, r6
 *   0x08271ba2  add.w r0, sp, #0x12
 *   0x08271ba6  bl #0x8283798
 *   0x08271baa  movs r3, #1
 *   0x08271bac  strb.w r3, [sp, #0x19]
 *   0x08271bb0  add r0, sp, #0x10
 *   0x08271bb2  mov r3, sp
 *   0x08271bb4  str.w r3, [sp, #0x1a]
 *   0x08271bb8  bl #0x827127c
 *   0x08271bbc  mov r4, r0
 *   0x08271bbe  bl #0x82832ec
 *   0x08271bc2  b #0x8271c00
 *   0x08271bc4  mov r0, r6
 *   0x08271bc6  bl #0x8281a24
 *   0x08271bca  mov r7, r0
 *   0x08271bcc  cbz r0, #0x8271be0
 *   0x08271bce  ldr r1, [pc, #0xe8]
 *   0x08271bd0  mov r2, r8
 *   0x08271bd2  ldr r0, [pc, #0xe0]
 *   0x08271bd4  ldr r4, [pc, #0xe4]
 *   0x08271bd6  bl #0x81fc310
 *   0x08271bda  bl #0x82832ec
 *   0x08271bde  b #0x8271c00
 *   0x08271be0  ldr r1, [pc, #0xdc]
 *   0x08271be2  movw r2, #0x41b
 *   0x08271be6  movs r0, #1
 *   0x08271be8  bl #0x82828f4
 *   0x08271bec  mov r1, r0
 *   0x08271bee  cbnz r0, #0x8271c08
 *   0x08271bf0  mov r2, r0
 *   0x08271bf2  ldr r1, [pc, #0xd0]
 *   0x08271bf4  ldr r0, [pc, #0xbc]
 *   0x08271bf6  ldr r4, [pc, #0xd0]
 *   0x08271bf8  bl #0x81fc310
 *   0x08271bfc  bl #0x82832ec
 *   0x08271c00  mov r0, r4
 *   0x08271c02  add sp, #0x28
 *   0x08271c04  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x08271c08  ldr r2, [pc, #0xb4]
 *   0x08271c0a  movw r3, #0x421
 *   0x08271c0e  movs r0, #1
 *   0x08271c10  bl #0x828298c
 *   0x08271c14  ldr.w r6, [r5, #0x130]
 *   0x08271c18  cbz r6, #0x8271c20
 *   0x08271c1a  ldr r1, [pc, #0xb0]
 *   0x08271c1c  mov r2, r7
 *   0x08271c1e  b #0x8271bd2
 *   0x08271c20  ldr r2, [pc, #0x9c]
 *   0x08271c22  movw r3, #0x42a
 *   0x08271c26  movs r1, #0x1c
 *   0x08271c28  mov r0, r6
 *   0x08271c2a  bl #0x82822e4
 *   0x08271c2e  mov r2, r0
 *   0x08271c30  str.w r0, [r5, #0x130]
 *   0x08271c34  cbnz r0, #0x8271c46
 *   0x08271c36  ldr r1, [pc, #0x98]
 *   0x08271c38  ldr r0, [pc, #0x78]
 *   0x08271c3a  ldr r4, [pc, #0x98]
 *   0x08271c3c  bl #0x81fc310
 *   0x08271c40  bl #0x82832ec
 *   0x08271c44  b #0x8271c00
 *   0x08271c46  movw r8, #0x200d
 *   0x08271c4a  strh.w r8, [r0]
 *   0x08271c4e  ldr.w r3, [r5, #0x130]
 *   0x08271c52  movs r7, #0x19
 *   0x08271c54  strb r7, [r3, #2]
 *   0x08271c56  ldr.w r0, [r5, #0x130]
 *   0x08271c5a  mov r1, r4
 *   0x08271c5c  mov r2, r7
 *   0x08271c5e  adds r0, #3
 *   0x08271c60  bl #0x8283798
 *   0x08271c64  movs r0, #1
 *   0x08271c66  bl #0x8271234
 *   0x08271c6a  ldrb r3, [r4, #0xc]
 *   0x08271c6c  ldr r2, [pc, #0x68]
 *   0x08271c6e  str.w r4, [sp, #0x13]
 *   0x08271c72  mov r1, r6
 *   0x08271c74  add r0, sp, #0x10
 *   0x08271c76  strh.w r8, [sp, #0x10]
 *   0x08271c7a  strb.w r7, [sp, #0x12]
 *   0x08271c7e  strb.w r3, [r5, #0x28]
 *   0x08271c82  bl #0x826bfb0
 *   0x08271c86  mov r4, r0
 *   0x08271c88  cmp r0, #0
 *   0x08271c8a  beq #0x8271bbe
 *   0x08271c8c  ldr.w r1, [r5, #0x130]
 *   0x08271c90  ldr r2, [pc, #0x2c]
 *   0x08271c92  mov r0, r6
 *   0x08271c94  movw r3, #0x43e
 *   0x08271c98  bl #0x82824b0
 *   0x08271c9c  movs r1, #1
 *   0x08271c9e  mov r0, r6
 *   0x08271ca0  str.w r6, [r5, #0x130]
 *   0x08271ca4  bl #0x827117c
 *   0x08271ca8  b #0x8271bbe
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bfb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827117c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08271234(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827127c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a24(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08271b04(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08271b04;
L08271b04:
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = 0x14241518u;
    r4 = r0;
    r0 = ext_082832d0(r0, r1, r2, r3);
    r1 = 0x0604A625u;
    r0 = 0x0830F803u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r8 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 348));
    { uint64_t _s = (uint64_t)(r4) + (0x00000005u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000005u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08271bc4;
L08271b28:
    r2 = 0x00000016u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 960)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 962)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 964)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 15));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 966)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 968)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 970)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 972)) = (uint16_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 23));
    r3 = (r3 | sh_lsl(r2, 8u));
    *(volatile uint16_t *)((_frame + 974)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)((_frame + 976)) = (uint8_t)r3;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    *(volatile uint8_t *)((_frame + 977)) = (uint8_t)r3;
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000012u;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 985)) = (uint8_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    r3 = (uint32_t)(uintptr_t)(_frame + 960);
    *(volatile uint32_t *)((_frame + 986)) = (uint32_t)r3;
    r0 = ext_0827127c(r0, r1, r2, r3);
    r4 = r0;
L08271bbe:
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08271c00;
L08271bc4:
    r0 = r6;
    r0 = ext_08281a24(r0, r1, r2, r3);
    r7 = r0;
    if (r0 == 0) goto L08271be0;
L08271bce:
    r1 = 0x0604A5E5u;
    r2 = r8;
L08271bd2:
    r0 = 0x0830F803u;
    r4 = 0x03FFFFF1u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08271c00;
L08271be0:
    r1 = 0x0832C3A3u;
    r2 = 0x041Bu;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L08271c08;
L08271bf0:
    r2 = r0;
    r1 = 0x0604A5AAu;
    r0 = 0x0830F803u;
    r4 = 0x03FFFFF2u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
L08271c00:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L08271c08:
    r2 = 0x0832C3A3u;
    r3 = 0x0421u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828298c(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 304));
    if (r6 == 0) goto L08271c20;
L08271c1a:
    r1 = 0x0604A54Au;
    r2 = r7;
    goto L08271bd2;
L08271c20:
    r2 = 0x0832C3A3u;
    r3 = 0x042Au;
    r1 = 0x0000001Cu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_082822e4(r0, r1, r2, r3);
    r2 = r0;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 304)) = (uint32_t)r0;
    if (r0 != 0) goto L08271c46;
L08271c36:
    r1 = 0x0604A4FFu;
    r0 = 0x0830F803u;
    r4 = 0x03FFFFF4u;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = ext_082832ec(r0, r1, r2, r3);
    goto L08271c00;
L08271c46:
    r8 = 0x200Du;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r8;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 304));
    r7 = 0x00000019u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r7;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 304));
    r1 = r4;
    r2 = r7;
    { uint64_t _s = (uint64_t)(r0) + (0x00000003u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000003u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08271234(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = 0x08272405u;
    *(volatile uint32_t *)((_frame + 979)) = (uint32_t)r4;
    r1 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 960) + 0x00000010u;
    *(volatile uint16_t *)((_frame + 976)) = (uint16_t)r8;
    *(volatile uint8_t *)((_frame + 978)) = (uint8_t)r7;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 40)) = (uint8_t)r3;
    r0 = ext_0826bfb0(r0, r1, r2, r3);
    r4 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08271bbe;
L08271c8c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 304));
    r2 = 0x0832C3A3u;
    r0 = r6;
    r3 = 0x043Eu;
    r0 = ext_082824b0(r0, r1, r2, r3);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 304)) = (uint32_t)r6;
    r0 = ext_0827117c(r0, r1, r2, r3);
    goto L08271bbe;
    return r0;
}
