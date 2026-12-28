/*
 * func_08289b0c — S865 CM4 image, flash 0x08289B0C, 614 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08289b0c  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x08289b10  sub sp, #0x84
 *   0x08289b12  mov r4, r3
 *   0x08289b14  movs r5, #0
 *   0x08289b16  mov sl, r0
 *   0x08289b18  mov r6, r1
 *   0x08289b1a  mov r7, r2
 *   0x08289b1c  movs r1, #0
 *   0x08289b1e  movs r2, #0x54
 *   0x08289b20  add r0, sp, #0x2c
 *   0x08289b22  bl #0x82665c0
 *   0x08289b26  movs r2, #0xa4
 *   0x08289b28  mov r1, r5
 *   0x08289b2a  mov r0, r4
 *   0x08289b2c  strd r5, r5, [sp, #0x1c]
 *   0x08289b30  strd r5, r5, [sp, #0x24]
 *   0x08289b34  bl #0x828380c
 *   0x08289b38  ldrb.w r3, [sl, #0x1c]
 *   0x08289b3c  cmp r3, #1
 *   0x08289b3e  bne #0x8289ba8
 *   0x08289b40  ldr r1, [pc, #0x230]
 *   0x08289b42  mov r0, r6
 *   0x08289b44  bl #0x83064a6
 *   0x08289b48  cmp r0, #0
 *   0x08289b4a  beq.w #0x8289d6e
 *   0x08289b4e  add.w r8, r0, #2
 *   0x08289b52  movs r5, #0
 *   0x08289b54  ldr r3, [pc, #0x220]
 *   0x08289b56  mov sb, r5
 *   0x08289b58  cmp r5, #0x17
 *   0x08289b5a  beq #0x8289b8a
 *   0x08289b5c  ldr r1, [r3, #4]
 *   0x08289b5e  str r1, [sp, #0x14]
 *   0x08289b60  mov r0, r1
 *   0x08289b62  mov sb, r3
 *   0x08289b64  bl #0x81cb184
 *   0x08289b68  ldr r1, [sp, #0x14]
 *   0x08289b6a  mov r2, r0
 *   0x08289b6c  mov r0, r8
 *   0x08289b6e  bl #0x8283808
 *   0x08289b72  mov fp, r5
 *   0x08289b74  add.w r3, sb, #0xc
 *   0x08289b78  adds r5, #1
 *   0x08289b7a  cmp r0, #0
 *   0x08289b7c  bne #0x8289b58
 *   0x08289b7e  movs r3, #0xc
 *   0x08289b80  ldr r2, [pc, #0x1f4]
 *   0x08289b82  mul r3, r3, fp
 *   0x08289b86  ldrb r3, [r2, r3]
 *   0x08289b88  strb r3, [r4]
 *   0x08289b8a  ldr r0, [pc, #0x1f0]
 *   0x08289b8c  ldrb r3, [r4]
 *   0x08289b8e  ldr r1, [pc, #0x1f0]
 *   0x08289b90  movs r2, #1
 *   0x08289b92  bl #0x81fc2e4
 *   0x08289b96  ldrb r0, [r4]
 *   0x08289b98  cbnz r0, #0x8289bac
 *   0x08289b9a  movs r3, #1
 *   0x08289b9c  strh r3, [r4, #2]
 *   0x08289b9e  str r6, [r4, #0x10]
 *   0x08289ba0  strh r7, [r4, #0xc]
 *   0x08289ba2  add sp, #0x84
 *   0x08289ba4  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08289ba8  mov r8, r5
 *   0x08289baa  b #0x8289b52
 *   0x08289bac  ldrb.w r3, [sl, #0x1c]
 *   0x08289bb0  cbnz r3, #0x8289bdc
 *   0x08289bb2  movs r1, #0x3a
 *   0x08289bb4  mov r0, r8
 *   0x08289bb6  bl #0x83063e4
 *   0x08289bba  mov r5, r0
 *   0x08289bbc  cbz r0, #0x8289be0
 *   0x08289bbe  adds r5, #1
 *   0x08289bc0  subs r5, r5, r6
 *   0x08289bc2  uxth r5, r5
 *   0x08289bc4  mov.w sb, #2
 *   0x08289bc8  uxth r2, r5
 *   0x08289bca  cmp r7, r2
 *   0x08289bcc  ldrh r3, [r4, #2]
 *   0x08289bce  bhi #0x8289c20
 *   0x08289bd0  ldr.w r8, [pc, #0x1b4]
 *   0x08289bd4  ldr.w sb, [pc, #0x1a4]
 *   0x08289bd8  movs r5, #0
 *   0x08289bda  b #0x8289d5c
 *   0x08289bdc  movs r1, #0x3d
 *   0x08289bde  b #0x8289bb4
 *   0x08289be0  movs r1, #0x3b
 *   0x08289be2  mov r0, r6
 *   0x08289be4  bl #0x83063e4
 *   0x08289be8  ldr.w r1, [sb, #4]
 *   0x08289bec  mov r7, r0
 *   0x08289bee  mov r0, r6
 *   0x08289bf0  bl #0x83064a6
 *   0x08289bf4  mov r6, r0
 *   0x08289bf6  cbnz r0, #0x8289bfc
 *   0x08289bf8  movs r0, #0
 *   0x08289bfa  b #0x8289ba2
 *   0x08289bfc  cmp r7, #0
 *   0x08289bfe  beq #0x8289bf8
 *   0x08289c00  movs r3, #1
 *   0x08289c02  strh r3, [r4, #2]
 *   0x08289c04  ldr.w r0, [sb, #4]
 *   0x08289c08  bl #0x81cb184
 *   0x08289c0c  add r0, r6
 *   0x08289c0e  str r0, [r4, #0x10]
 *   0x08289c10  ldr.w r0, [sb, #4]
 *   0x08289c14  bl #0x81cb184
 *   0x08289c18  subs r3, r7, r6
 *   0x08289c1a  subs r0, r3, r0
 *   0x08289c1c  strh r0, [r4, #0xc]
 *   0x08289c1e  b #0x8289bf8
 *   0x08289c20  cmp r3, #0xa
 *   0x08289c22  beq #0x8289bd0
 *   0x08289c24  ldrb r2, [r6, r5]
 *   0x08289c26  cmp r2, #0x29
 *   0x08289c28  add.w r8, r6, r5
 *   0x08289c2c  bhi #0x8289c48
 *   0x08289c2e  cmp r2, #0x27
 *   0x08289c30  bhi #0x8289c78
 *   0x08289c32  cmp r2, #0xd
 *   0x08289c34  beq #0x8289d04
 *   0x08289c36  cmp r2, #0x20
 *   0x08289c38  beq #0x8289c78
 *   0x08289c3a  ldrh.w r1, [sp, #0x2c]
 *   0x08289c3e  cmp r1, #0
 *   0x08289c40  bne #0x8289d0e
 *   0x08289c42  strb.w sb, [sp, #0x24]
 *   0x08289c46  b #0x8289c64
 *   0x08289c48  cmp r2, #0x2c
 *   0x08289c4a  bne #0x8289c3a
 *   0x08289c4c  ldrh.w r1, [sp, #0x2c]
 *   0x08289c50  movs r2, #4
 *   0x08289c52  strb.w r2, [sp, #0x24]
 *   0x08289c56  cbnz r1, #0x8289c7c
 *   0x08289c58  add.w r2, r4, r3, lsl #4
 *   0x08289c5c  adds r3, #1
 *   0x08289c5e  str r1, [r2, #0x10]
 *   0x08289c60  strh r1, [r2, #0xc]
 *   0x08289c62  strh r3, [r4, #2]
 *   0x08289c64  ldrh.w r3, [sp, #0x2c]
 *   0x08289c68  str.w r8, [sp, #0x28]
 *   0x08289c6c  cmp r3, #9
 *   0x08289c6e  bhi #0x8289c78
 *   0x08289c70  add r1, sp, #0x24
 *   0x08289c72  add r0, sp, #0x2c
 *   0x08289c74  bl #0x8288ee0
 *   0x08289c78  adds r5, #1
 *   0x08289c7a  b #0x8289bc8
 *   0x08289c7c  add r3, sp, #0x2c
 *   0x08289c7e  add.w r1, r3, r1, lsl #3
 *   0x08289c82  movs r2, #8
 *   0x08289c84  subs r1, #4
 *   0x08289c86  add r0, sp, #0x1c
 *   0x08289c88  bl #0x8283798
 *   0x08289c8c  ldrb.w r3, [sp, #0x1c]
 *   0x08289c90  cmp r3, #1
 *   0x08289c92  bne #0x8289cb4
 *   0x08289c94  movs r3, #3
 *   0x08289c96  strb.w r3, [sp, #0x24]
 *   0x08289c9a  ldrh r3, [r4, #2]
 *   0x08289c9c  ldr r2, [sp, #0x20]
 *   0x08289c9e  add.w r3, r4, r3, lsl #4
 *   0x08289ca2  str r2, [r3, #8]
 *   0x08289ca4  sub.w r2, r8, r2
 *   0x08289ca8  strh r2, [r3, #4]
 *   0x08289caa  add r1, sp, #0x1c
 *   0x08289cac  add r0, sp, #0x2c
 *   0x08289cae  bl #0x8288e00
 *   0x08289cb2  b #0x8289c64
 *   0x08289cb4  cmp r3, #2
 *   0x08289cb6  bne #0x8289cce
 *   0x08289cb8  ldrh r3, [r4, #2]
 *   0x08289cba  ldr r2, [sp, #0x20]
 *   0x08289cbc  add.w r1, r4, r3, lsl #4
 *   0x08289cc0  str r2, [r1, #0x10]
 *   0x08289cc2  sub.w r2, r8, r2
 *   0x08289cc6  strh r2, [r1, #0xc]
 *   0x08289cc8  adds r3, #1
 *   0x08289cca  strh r3, [r4, #2]
 *   0x08289ccc  b #0x8289caa
 *   0x08289cce  cmp r3, #4
 *   0x08289cd0  bne #0x8289c64
 *   0x08289cd2  ldrh r3, [r4, #2]
 *   0x08289cd4  add.w r2, r4, r3, lsl #4
 *   0x08289cd8  movs r1, #0
 *   0x08289cda  str r1, [r2, #0x10]
 *   0x08289cdc  strh r1, [r2, #0xc]
 *   0x08289cde  b #0x8289cc8
 *   0x08289ce0  add r1, sp, #0x1c
 *   0x08289ce2  add r0, sp, #0x2c
 *   0x08289ce4  bl #0x8288e00
 *   0x08289ce8  ldrb.w r3, [sp, #0x1c]
 *   0x08289cec  cmp r3, #2
 *   0x08289cee  bne #0x8289d04
 *   0x08289cf0  ldrh r3, [r4, #2]
 *   0x08289cf2  ldr r2, [sp, #0x20]
 *   0x08289cf4  add.w r1, r4, r3, lsl #4
 *   0x08289cf8  adds r3, #1
 *   0x08289cfa  str r2, [r1, #0x10]
 *   0x08289cfc  sub.w r2, r8, r2
 *   0x08289d00  strh r2, [r1, #0xc]
 *   0x08289d02  strh r3, [r4, #2]
 *   0x08289d04  ldrh.w r3, [sp, #0x2c]
 *   0x08289d08  cmp r3, #0
 *   0x08289d0a  bne #0x8289ce0
 *   0x08289d0c  b #0x8289c78
 *   0x08289d0e  add r3, sp, #0x2c
 *   0x08289d10  add.w r1, r3, r1, lsl #3
 *   0x08289d14  movs r2, #8
 *   0x08289d16  subs r1, #4
 *   0x08289d18  add r0, sp, #0x1c
 *   0x08289d1a  bl #0x8283798
 *   0x08289d1e  ldrb.w r3, [sp, #0x1c]
 *   0x08289d22  cmp r3, #2
 *   0x08289d24  beq #0x8289c78
 *   0x08289d26  cmp r3, #4
 *   0x08289d28  bne #0x8289c64
 *   0x08289d2a  strb.w sb, [sp, #0x24]
 *   0x08289d2e  b #0x8289caa
 *   0x08289d30  uxth r2, r5
 *   0x08289d32  lsls r6, r2, #4
 *   0x08289d34  add.w r2, r4, r2, lsl #4
 *   0x08289d38  ldrh r3, [r2, #4]
 *   0x08289d3a  ldr r2, [r2, #8]
 *   0x08289d3c  cbz r2, #0x8289d66
 *   0x08289d3e  ldrb r7, [r2]
 *   0x08289d40  adds r2, r4, r6
 *   0x08289d42  ldrh r1, [r2, #0xc]
 *   0x08289d44  ldr r2, [r2, #0x10]
 *   0x08289d46  cbz r2, #0x8289d6a
 *   0x08289d48  ldrb r2, [r2]
 *   0x08289d4a  str r7, [sp]
 *   0x08289d4c  strd r1, r2, [sp, #4]
 *   0x08289d50  mov r0, sb
 *   0x08289d52  movs r2, #4
 *   0x08289d54  mov r1, r8
 *   0x08289d56  bl #0x81fc2e4
 *   0x08289d5a  adds r5, #1
 *   0x08289d5c  ldrh r2, [r4, #2]
 *   0x08289d5e  uxth r3, r5
 *   0x08289d60  cmp r2, r3
 *   0x08289d62  bhi #0x8289d30
 *   0x08289d64  b #0x8289bf8
 *   0x08289d66  movs r7, #0x20
 *   0x08289d68  b #0x8289d40
 *   0x08289d6a  movs r2, #0x20
 *   0x08289d6c  b #0x8289d4a
 *   0x08289d6e  ldr r0, [pc, #0x14]
 *   0x08289d70  b #0x8289ba2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288e00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08288ee0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083063e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083064a6(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_08289b0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08289b0c;
L08289b0c:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r3;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = r0;
    r6 = r1;
    r7 = r2;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000054u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000002Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x000000A4u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r4;
    *(volatile uint32_t *)((_frame + 884)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 884)) + 4) = r5;
    *(volatile uint32_t *)((_frame + 892)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 892)) + 4) = r5;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 28));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289ba8;
L08289b40:
    r1 = 0x08313125u;
    r0 = r6;
    r0 = ext_083064a6(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289d6e;
L08289b4e:
    r8 = r0 + 0x00000002u;
L08289b52:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0832D5FCu;
    r9 = r5;
L08289b58:
    { int64_t _d = (int64_t)(r5) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000017u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289b8a;
L08289b5c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint32_t *)((_frame + 876)) = (uint32_t)r1;
    r0 = r1;
    r9 = r3;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 876));
    r2 = r0;
    r0 = r8;
    r0 = ext_08283808(r0, r1, r2, r3);
    r11 = r5;
    r3 = r9 + 0x0000000Cu;
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289b58;
L08289b7e:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0832D5FCu;
    r3 = r3 * r11;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + r3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L08289b8a:
    r0 = 0x0832D44Fu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x0602FC09u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    if (r0 != 0) goto L08289bac;
L08289b9a:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint16_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r6;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint16_t)r7;
L08289ba2:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08289ba8:
    r8 = r5;
    goto L08289b52;
L08289bac:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r10 + 28));
    if (r3 != 0) goto L08289bdc;
L08289bb2:
    r1 = 0x0000003Au;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08289bb4:
    r0 = r8;
    r0 = ext_083063e4(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08289be0;
L08289bbe:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    { int64_t _d = (int64_t)(r5) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r6)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    r5 = r5 & 0xFFFFu;
    r9 = 0x00000002u;
L08289bc8:
    r2 = r5 & 0xFFFFu;
    { int64_t _d = (int64_t)(r7) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r2)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    if ((fC && !fZ)) goto L08289c20;
L08289bd0:
    r8 = 0x0602FBB8u;
    r9 = 0x0832D44Fu;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08289d5c;
L08289bdc:
    r1 = 0x0000003Du;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08289bb4;
L08289be0:
    r1 = 0x0000003Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6;
    r0 = ext_083063e4(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 4));
    r7 = r0;
    r0 = r6;
    r0 = ext_083064a6(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L08289bfc;
L08289bf8:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08289ba2;
L08289bfc:
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289bf8;
L08289c00:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint16_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 4));
    r0 = ext_081cb184(r0, r1, r2, r3);
    r0 = r0 + r6;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r0;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r9 + 4));
    r0 = ext_081cb184(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r7) - (r6);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (r6)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (r0);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r0)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint16_t)r0;
    goto L08289bf8;
L08289c20:
    { int64_t _d = (int64_t)(r3) - (0x0000000Au);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Au)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289bd0;
L08289c24:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + r5));
    { int64_t _d = (int64_t)(r2) - (0x00000029u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000029u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r6 + r5;
    if ((fC && !fZ)) goto L08289c48;
L08289c2e:
    { int64_t _d = (int64_t)(r2) - (0x00000027u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000027u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08289c78;
L08289c32:
    { int64_t _d = (int64_t)(r2) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Du)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289d04;
L08289c36:
    { int64_t _d = (int64_t)(r2) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000020u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289c78;
L08289c3a:
    r1 = *(volatile uint16_t *)((_frame + 900));
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289d0e;
L08289c42:
    *(volatile uint8_t *)((_frame + 892)) = (uint8_t)r9;
    goto L08289c64;
L08289c48:
    { int64_t _d = (int64_t)(r2) - (0x0000002Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000002Cu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289c3a;
L08289c4c:
    r1 = *(volatile uint16_t *)((_frame + 900));
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 892)) = (uint8_t)r2;
    if (r1 != 0) goto L08289c7c;
L08289c58:
    r2 = r4 + sh_lsl(r3, 4u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint32_t)r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint16_t)r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint16_t)r3;
L08289c64:
    r3 = *(volatile uint16_t *)((_frame + 900));
    *(volatile uint32_t *)((_frame + 896)) = (uint32_t)r8;
    { int64_t _d = (int64_t)(r3) - (0x00000009u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000009u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08289c78;
L08289c70:
    r1 = (uint32_t)(uintptr_t)(_frame + 856) + 0x00000024u;
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000002Cu;
    r0 = ext_08288ee0(r0, r1, r2, r3);
L08289c78:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L08289bc8;
L08289c7c:
    r3 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000002Cu;
    r1 = r3 + sh_lsl(r1, 3u);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000001Cu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 884));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289cb4;
L08289c94:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 892)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r2 = *(volatile uint32_t *)((_frame + 888));
    r3 = r4 + sh_lsl(r3, 4u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 8)) = (uint32_t)r2;
    r2 = r8 - r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 4)) = (uint16_t)r2;
L08289caa:
    r1 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000001Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000002Cu;
    r0 = ext_08288e00(r0, r1, r2, r3);
    goto L08289c64;
L08289cb4:
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289cce;
L08289cb8:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r2 = *(volatile uint32_t *)((_frame + 888));
    r1 = r4 + sh_lsl(r3, 4u);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16)) = (uint32_t)r2;
    r2 = r8 - r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 12)) = (uint16_t)r2;
L08289cc8:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint16_t)r3;
    goto L08289caa;
L08289cce:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289c64;
L08289cd2:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r2 = r4 + sh_lsl(r3, 4u);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16)) = (uint32_t)r1;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint16_t)r1;
    goto L08289cc8;
L08289ce0:
    r1 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000001Cu;
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000002Cu;
    r0 = ext_08288e00(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 884));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289d04;
L08289cf0:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r2 = *(volatile uint32_t *)((_frame + 888));
    r1 = r4 + sh_lsl(r3, 4u);
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 16)) = (uint32_t)r2;
    r2 = r8 - r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1 + 12)) = (uint16_t)r2;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint16_t)r3;
L08289d04:
    r3 = *(volatile uint16_t *)((_frame + 900));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289ce0;
L08289d0c:
    goto L08289c78;
L08289d0e:
    r3 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000002Cu;
    r1 = r3 + sh_lsl(r1, 3u);
    r2 = 0x00000008u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000004u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 856) + 0x0000001Cu;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)((_frame + 884));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08289c78;
L08289d26:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08289c64;
L08289d2a:
    *(volatile uint8_t *)((_frame + 892)) = (uint8_t)r9;
    goto L08289caa;
L08289d30:
    r2 = r5 & 0xFFFFu;
    r6 = sh_lsl(r2, 0x00000004u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = r4 + sh_lsl(r2, 4u);
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 4));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    if (r2 == 0) goto L08289d66;
L08289d3e:
    r7 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
L08289d40:
    { uint64_t _s = (uint64_t)(r4) + (r6);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 12));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 16));
    if (r2 == 0) goto L08289d6a;
L08289d48:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
L08289d4a:
    *(volatile uint32_t *)((_frame + 856)) = (uint32_t)r7;
    *(volatile uint32_t *)((_frame + 860)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 860)) + 4) = r2;
    r0 = r9;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
L08289d5c:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    r3 = r5 & 0xFFFFu;
    { int64_t _d = (int64_t)(r2) - (r3);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r3)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L08289d30;
L08289d64:
    goto L08289bf8;
L08289d66:
    r7 = 0x00000020u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08289d40;
L08289d6a:
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08289d4a;
L08289d6e:
    r0 = 0x03FFFFF1u;
    goto L08289ba2;
    return r0;
}
