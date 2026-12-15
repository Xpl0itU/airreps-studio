/*
 * func_082f4b30 — S865 CM4 image, flash 0x082F4B30, 696 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082f4b30  push {r4, r5, r6, lr}
 *   0x082f4b32  sub sp, #8
 *   0x082f4b34  mov r5, r0
 *   0x082f4b36  movs r3, #0
 *   0x082f4b38  str r3, [sp, #4]
 *   0x082f4b3a  add r0, sp, #8
 *   0x082f4b3c  str r1, [r0, #-0x8]!
 *   0x082f4b40  ldr r4, [r5, #8]
 *   0x082f4b42  mov r0, sp
 *   0x082f4b44  add r1, sp, #4
 *   0x082f4b46  mov r2, r5
 *   0x082f4b48  bl #0x82f490c
 *   0x082f4b4c  ldr r2, [sp, #4]
 *   0x082f4b4e  lsrs r1, r2, #0x14
 *   0x082f4b50  lsls r6, r1, #0x14
 *   0x082f4b52  cmn.w r6, #0x100000
 *   0x082f4b56  beq #0x82f4b66
 *   0x082f4b58  lsr.w ip, r2, #0x13
 *   0x082f4b5c  lsl.w r3, ip, #0x13
 *   0x082f4b60  cmn.w r3, #0x200000
 *   0x082f4b64  bne #0x82f4b82
 *   0x082f4b66  ubfx r0, r2, #0x11, #2
 *   0x082f4b6a  cmp r0, #3
 *   0x082f4b6c  beq #0x82f4b82
 *   0x082f4b6e  cbz r0, #0x82f4b82
 *   0x082f4b70  ubfx r1, r2, #0xc, #4
 *   0x082f4b74  cmp r1, #0xf
 *   0x082f4b76  beq #0x82f4b82
 *   0x082f4b78  cbz r1, #0x82f4b82
 *   0x082f4b7a  ubfx r2, r2, #0xa, #2
 *   0x082f4b7e  cmp r2, #3
 *   0x082f4b80  bne #0x82f4c0a
 *   0x082f4b82  subs r4, #2
 *   0x082f4b84  bmi #0x82f4c04
 *   0x082f4b86  and r6, r4, #3
 *   0x082f4b8a  mov r0, sp
 *   0x082f4b8c  add r1, sp, #4
 *   0x082f4b8e  mov r2, r5
 *   0x082f4b90  bl #0x82f490c
 *   0x082f4b94  ldr r0, [sp, #4]
 *   0x082f4b96  lsr.w ip, r0, #0x14
 *   0x082f4b9a  lsl.w r3, ip, #0x14
 *   0x082f4b9e  cmn.w r3, #0x100000
 *   0x082f4ba2  bne #0x82f4c36
 *   0x082f4ba4  b #0x82f4c18
 *   0x082f4ba6  mov r0, sp
 *   0x082f4ba8  add r1, sp, #4
 *   0x082f4baa  mov r2, r5
 *   0x082f4bac  bl #0x82f490c
 *   0x082f4bb0  ldr r6, [sp, #4]
 *   0x082f4bb2  lsr.w ip, r6, #0x14
 *   0x082f4bb6  lsl.w r3, ip, #0x14
 *   0x082f4bba  cmn.w r3, #0x100000
 *   0x082f4bbe  beq #0x82f4bca
 *   0x082f4bc0  lsrs r1, r6, #0x13
 *   0x082f4bc2  lsls r2, r1, #0x13
 *   0x082f4bc4  cmn.w r2, #0x200000
 *   0x082f4bc8  bne #0x82f4be6
 *   0x082f4bca  ubfx r0, r6, #0x11, #2
 *   0x082f4bce  cmp r0, #3
 *   0x082f4bd0  beq #0x82f4be6
 *   0x082f4bd2  cbz r0, #0x82f4be6
 *   0x082f4bd4  ubfx r3, r6, #0xc, #4
 *   0x082f4bd8  cmp r3, #0xf
 *   0x082f4bda  beq #0x82f4be6
 *   0x082f4bdc  cbz r3, #0x82f4be6
 *   0x082f4bde  ubfx r6, r6, #0xa, #2
 *   0x082f4be2  cmp r6, #3
 *   0x082f4be4  bne #0x82f4c04
 *   0x082f4be6  subs r6, r4, #1
 *   0x082f4be8  mov r4, r6
 *   0x082f4bea  mov r0, sp
 *   0x082f4bec  add r1, sp, #4
 *   0x082f4bee  mov r2, r5
 *   0x082f4bf0  bl #0x82f490c
 *   0x082f4bf4  ldr r1, [sp, #4]
 *   0x082f4bf6  lsrs r2, r1, #0x14
 *   0x082f4bf8  lsls r0, r2, #0x14
 *   0x082f4bfa  cmn.w r0, #0x100000
 *   0x082f4bfe  bne.w #0x82f4d46
 *   0x082f4c02  b #0x82f4d28
 *   0x082f4c04  cmp.w r4, #-1
 *   0x082f4c08  beq #0x82f4c12
 *   0x082f4c0a  ldr r0, [sp, #4]
 *   0x082f4c0c  b #0x82f4c14
 *   0x082f4c0e  movs r0, #0
 *   0x082f4c10  b #0x82f4c14
 *   0x082f4c12  movs r0, #0
 *   0x082f4c14  add sp, #8
 *   0x082f4c16  pop {r4, r5, r6, pc}
 *   0x082f4c18  ubfx r3, r0, #0x11, #2
 *   0x082f4c1c  cmp r3, #3
 *   0x082f4c1e  beq #0x82f4c40
 *   0x082f4c20  cbz r3, #0x82f4c40
 *   0x082f4c22  ubfx r1, r0, #0xc, #4
 *   0x082f4c26  cmp r1, #0xf
 *   0x082f4c28  beq #0x82f4c40
 *   0x082f4c2a  cbz r1, #0x82f4c40
 *   0x082f4c2c  ubfx r0, r0, #0xa, #2
 *   0x082f4c30  cmp r0, #3
 *   0x082f4c32  beq #0x82f4c40
 *   0x082f4c34  b #0x82f4c04
 *   0x082f4c36  lsrs r1, r0, #0x13
 *   0x082f4c38  lsls r2, r1, #0x13
 *   0x082f4c3a  cmn.w r2, #0x200000
 *   0x082f4c3e  beq #0x82f4c18
 *   0x082f4c40  subs r4, #1
 *   0x082f4c42  cmp.w r4, #-1
 *   0x082f4c46  beq #0x82f4c0e
 *   0x082f4c48  cmp r6, #0
 *   0x082f4c4a  beq #0x82f4ba6
 *   0x082f4c4c  cmp r6, #1
 *   0x082f4c4e  beq #0x82f4cda
 *   0x082f4c50  cmp r6, #2
 *   0x082f4c52  beq #0x82f4c96
 *   0x082f4c54  mov r0, sp
 *   0x082f4c56  add r1, sp, #4
 *   0x082f4c58  mov r2, r5
 *   0x082f4c5a  bl #0x82f490c
 *   0x082f4c5e  ldr r6, [sp, #4]
 *   0x082f4c60  lsrs r2, r6, #0x14
 *   0x082f4c62  lsl.w ip, r2, #0x14
 *   0x082f4c66  cmn.w ip, #0x100000
 *   0x082f4c6a  bne #0x82f4c8a
 *   0x082f4c6c  ubfx r0, r6, #0x11, #2
 *   0x082f4c70  cmp r0, #3
 *   0x082f4c72  beq #0x82f4c94
 *   0x082f4c74  cbz r0, #0x82f4c94
 *   0x082f4c76  ubfx r2, r6, #0xc, #4
 *   0x082f4c7a  cmp r2, #0xf
 *   0x082f4c7c  beq #0x82f4c94
 *   0x082f4c7e  cbz r2, #0x82f4c94
 *   0x082f4c80  ubfx r6, r6, #0xa, #2
 *   0x082f4c84  cmp r6, #3
 *   0x082f4c86  beq #0x82f4c94
 *   0x082f4c88  b #0x82f4c04
 *   0x082f4c8a  lsrs r3, r6, #0x13
 *   0x082f4c8c  lsls r1, r3, #0x13
 *   0x082f4c8e  cmn.w r1, #0x200000
 *   0x082f4c92  beq #0x82f4c6c
 *   0x082f4c94  subs r4, #1
 *   0x082f4c96  mov r0, sp
 *   0x082f4c98  add r1, sp, #4
 *   0x082f4c9a  mov r2, r5
 *   0x082f4c9c  bl #0x82f490c
 *   0x082f4ca0  ldr r1, [sp, #4]
 *   0x082f4ca2  lsr.w ip, r1, #0x14
 *   0x082f4ca6  lsl.w r3, ip, #0x14
 *   0x082f4caa  cmn.w r3, #0x100000
 *   0x082f4cae  bne #0x82f4cce
 *   0x082f4cb0  ubfx r6, r1, #0x11, #2
 *   0x082f4cb4  cmp r6, #3
 *   0x082f4cb6  beq #0x82f4cd8
 *   0x082f4cb8  cbz r6, #0x82f4cd8
 *   0x082f4cba  ubfx r3, r1, #0xc, #4
 *   0x082f4cbe  cmp r3, #0xf
 *   0x082f4cc0  beq #0x82f4cd8
 *   0x082f4cc2  cbz r3, #0x82f4cd8
 *   0x082f4cc4  ubfx r1, r1, #0xa, #2
 *   0x082f4cc8  cmp r1, #3
 *   0x082f4cca  beq #0x82f4cd8
 *   0x082f4ccc  b #0x82f4c04
 *   0x082f4cce  lsrs r0, r1, #0x13
 *   0x082f4cd0  lsls r2, r0, #0x13
 *   0x082f4cd2  cmn.w r2, #0x200000
 *   0x082f4cd6  beq #0x82f4cb0
 *   0x082f4cd8  subs r4, #1
 *   0x082f4cda  mov r0, sp
 *   0x082f4cdc  add r1, sp, #4
 *   0x082f4cde  mov r2, r5
 *   0x082f4ce0  bl #0x82f490c
 *   0x082f4ce4  ldr r0, [sp, #4]
 *   0x082f4ce6  lsrs r2, r0, #0x14
 *   0x082f4ce8  lsls r6, r2, #0x14
 *   0x082f4cea  cmn.w r6, #0x100000
 *   0x082f4cee  bne #0x82f4d0e
 *   0x082f4cf0  ubfx r1, r0, #0x11, #2
 *   0x082f4cf4  cmp r1, #3
 *   0x082f4cf6  beq #0x82f4d1c
 *   0x082f4cf8  cbz r1, #0x82f4d1c
 *   0x082f4cfa  ubfx r2, r0, #0xc, #4
 *   0x082f4cfe  cmp r2, #0xf
 *   0x082f4d00  beq #0x82f4d1c
 *   0x082f4d02  cbz r2, #0x82f4d1c
 *   0x082f4d04  ubfx r0, r0, #0xa, #2
 *   0x082f4d08  cmp r0, #3
 *   0x082f4d0a  beq #0x82f4d1c
 *   0x082f4d0c  b #0x82f4c04
 *   0x082f4d0e  lsr.w ip, r0, #0x13
 *   0x082f4d12  lsl.w r3, ip, #0x13
 *   0x082f4d16  cmn.w r3, #0x200000
 *   0x082f4d1a  beq #0x82f4cf0
 *   0x082f4d1c  subs r4, #1
 *   0x082f4d1e  cmp.w r4, #-1
 *   0x082f4d22  bne.w #0x82f4ba6
 *   0x082f4d26  b #0x82f4c0e
 *   0x082f4d28  ubfx r2, r1, #0x11, #2
 *   0x082f4d2c  cmp r2, #3
 *   0x082f4d2e  beq #0x82f4d54
 *   0x082f4d30  cbz r2, #0x82f4d54
 *   0x082f4d32  ubfx r0, r1, #0xc, #4
 *   0x082f4d36  cmp r0, #0xf
 *   0x082f4d38  beq #0x82f4d54
 *   0x082f4d3a  cbz r0, #0x82f4d54
 *   0x082f4d3c  ubfx r1, r1, #0xa, #2
 *   0x082f4d40  cmp r1, #3
 *   0x082f4d42  beq #0x82f4d54
 *   0x082f4d44  b #0x82f4c04
 *   0x082f4d46  lsr.w ip, r1, #0x13
 *   0x082f4d4a  lsl.w r3, ip, #0x13
 *   0x082f4d4e  cmn.w r3, #0x200000
 *   0x082f4d52  beq #0x82f4d28
 *   0x082f4d54  subs r4, r6, #1
 *   0x082f4d56  mov r0, sp
 *   0x082f4d58  add r1, sp, #4
 *   0x082f4d5a  mov r2, r5
 *   0x082f4d5c  bl #0x82f490c
 *   0x082f4d60  ldr r2, [sp, #4]
 *   0x082f4d62  lsr.w ip, r2, #0x14
 *   0x082f4d66  lsl.w r3, ip, #0x14
 *   0x082f4d6a  cmn.w r3, #0x100000
 *   0x082f4d6e  bne #0x82f4d8e
 *   0x082f4d70  ubfx r3, r2, #0x11, #2
 *   0x082f4d74  cmp r3, #3
 *   0x082f4d76  beq #0x82f4d98
 *   0x082f4d78  cbz r3, #0x82f4d98
 *   0x082f4d7a  ubfx r0, r2, #0xc, #4
 *   0x082f4d7e  cmp r0, #0xf
 *   0x082f4d80  beq #0x82f4d98
 *   0x082f4d82  cbz r0, #0x82f4d98
 *   0x082f4d84  ubfx r2, r2, #0xa, #2
 *   0x082f4d88  cmp r2, #3
 *   0x082f4d8a  beq #0x82f4d98
 *   0x082f4d8c  b #0x82f4c04
 *   0x082f4d8e  lsrs r0, r2, #0x13
 *   0x082f4d90  lsls r1, r0, #0x13
 *   0x082f4d92  cmn.w r1, #0x200000
 *   0x082f4d96  beq #0x82f4d70
 *   0x082f4d98  subs r4, r6, #2
 *   0x082f4d9a  mov r0, sp
 *   0x082f4d9c  add r1, sp, #4
 *   0x082f4d9e  mov r2, r5
 *   0x082f4da0  bl #0x82f490c
 *   0x082f4da4  ldr r1, [sp, #4]
 *   0x082f4da6  lsr.w ip, r1, #0x14
 *   0x082f4daa  lsl.w r3, ip, #0x14
 *   0x082f4dae  cmn.w r3, #0x100000
 *   0x082f4db2  bne #0x82f4dd2
 *   0x082f4db4  ubfx r3, r1, #0x11, #2
 *   0x082f4db8  cmp r3, #3
 *   0x082f4dba  beq #0x82f4ddc
 *   0x082f4dbc  cbz r3, #0x82f4ddc
 *   0x082f4dbe  ubfx r0, r1, #0xc, #4
 *   0x082f4dc2  cmp r0, #0xf
 *   0x082f4dc4  beq #0x82f4ddc
 *   0x082f4dc6  cbz r0, #0x82f4ddc
 *   0x082f4dc8  ubfx r1, r1, #0xa, #2
 *   0x082f4dcc  cmp r1, #3
 *   0x082f4dce  beq #0x82f4ddc
 *   0x082f4dd0  b #0x82f4c04
 *   0x082f4dd2  lsrs r0, r1, #0x13
 *   0x082f4dd4  lsls r2, r0, #0x13
 *   0x082f4dd6  cmn.w r2, #0x200000
 *   0x082f4dda  beq #0x82f4db4
 *   0x082f4ddc  subs r4, r6, #3
 *   0x082f4dde  cmp.w r4, #-1
 *   0x082f4de2  bne.w #0x82f4ba6
 *   0x082f4de6  b #0x82f4c0e
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f490c(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082f4b30(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082f4b30;
L082f4b30:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000008u;
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r0 + -8));
    *(volatile uint32_t *)(((uint8_t *)_ea)) = (uint32_t)r1;
    r0 = (uint32_t)_ea;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 1004));
    r1 = sh_lsr(r2, 0x00000014u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = sh_lsl(r1, 0x00000014u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r6) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4b66;
L082f4b58:
    r12 = r2 >> (0x00000013u & 0xFFu);
    r3 = r12 << (0x00000013u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4b82;
L082f4b66:
    r0 = (r2 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4b82;
L082f4b6e:
    if (r0 == 0) goto L082f4b82;
L082f4b70:
    r1 = (r2 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r1) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Fu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4b82;
L082f4b78:
    if (r1 == 0) goto L082f4b82;
L082f4b7a:
    r2 = (r2 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4c0a;
L082f4b82:
    { int64_t _d = (int64_t)(r4) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000002u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    if (fN) goto L082f4c04;
L082f4b86:
    r6 = (r4 & 0x00000003u);
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 1004));
    r12 = r0 >> (0x00000014u & 0xFFu);
    r3 = r12 << (0x00000014u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4c36;
L082f4ba4:
    goto L082f4c18;
L082f4ba6:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)((_frame + 1004));
    r12 = r6 >> (0x00000014u & 0xFFu);
    r3 = r12 << (0x00000014u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4bca;
L082f4bc0:
    r1 = sh_lsr(r6, 0x00000013u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsl(r1, 0x00000013u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r2) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4be6;
L082f4bca:
    r0 = (r6 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4be6;
L082f4bd2:
    if (r0 == 0) goto L082f4be6;
L082f4bd4:
    r3 = (r6 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r3) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4be6;
L082f4bdc:
    if (r3 == 0) goto L082f4be6;
L082f4bde:
    r6 = (r6 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4c04;
L082f4be6:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    r4 = r6;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    r2 = sh_lsr(r1, 0x00000014u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r0 = sh_lsl(r2, 0x00000014u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r0) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4d46;
L082f4c02:
    goto L082f4d28;
L082f4c04:
    { int64_t _d = (int64_t)(r4) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0xFFFFFFFFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c12;
L082f4c0a:
    r0 = *(volatile uint32_t *)((_frame + 1004));
    goto L082f4c14;
L082f4c0e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082f4c14;
L082f4c12:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082f4c14:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L082f4c18:
    r3 = (r0 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c40;
L082f4c20:
    if (r3 == 0) goto L082f4c40;
L082f4c22:
    r1 = (r0 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r1) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x0000000Fu)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c40;
L082f4c2a:
    if (r1 == 0) goto L082f4c40;
L082f4c2c:
    r0 = (r0 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c40;
L082f4c34:
    goto L082f4c04;
L082f4c36:
    r1 = sh_lsr(r0, 0x00000013u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsl(r1, 0x00000013u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r2) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c18;
L082f4c40:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r4) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0xFFFFFFFFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c0e;
L082f4c48:
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4ba6;
L082f4c4c:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4cda;
L082f4c50:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c96;
L082f4c54:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)((_frame + 1004));
    r2 = sh_lsr(r6, 0x00000014u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r12 = r2 << (0x00000014u & 0xFFu);
    { uint64_t _s = (uint64_t)(r12) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r12) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4c8a;
L082f4c6c:
    r0 = (r6 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c94;
L082f4c74:
    if (r0 == 0) goto L082f4c94;
L082f4c76:
    r2 = (r6 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r2) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Fu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c94;
L082f4c7e:
    if (r2 == 0) goto L082f4c94;
L082f4c80:
    r6 = (r6 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c94;
L082f4c88:
    goto L082f4c04;
L082f4c8a:
    r3 = sh_lsr(r6, 0x00000013u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_lsl(r3, 0x00000013u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r1) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4c6c;
L082f4c94:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f4c96:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    r12 = r1 >> (0x00000014u & 0xFFu);
    r3 = r12 << (0x00000014u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4cce;
L082f4cb0:
    r6 = (r1 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4cd8;
L082f4cb8:
    if (r6 == 0) goto L082f4cd8;
L082f4cba:
    r3 = (r1 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r3) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Fu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4cd8;
L082f4cc2:
    if (r3 == 0) goto L082f4cd8;
L082f4cc4:
    r1 = (r1 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4cd8;
L082f4ccc:
    goto L082f4c04;
L082f4cce:
    r0 = sh_lsr(r1, 0x00000013u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsl(r0, 0x00000013u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r2) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4cb0;
L082f4cd8:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
L082f4cda:
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)((_frame + 1004));
    r2 = sh_lsr(r0, 0x00000014u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r6 = sh_lsl(r2, 0x00000014u);
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r6) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4d0e;
L082f4cf0:
    r1 = (r0 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d1c;
L082f4cf8:
    if (r1 == 0) goto L082f4d1c;
L082f4cfa:
    r2 = (r0 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r2) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Fu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d1c;
L082f4d02:
    if (r2 == 0) goto L082f4d1c;
L082f4d04:
    r0 = (r0 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r0) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000003u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d1c;
L082f4d0c:
    goto L082f4c04;
L082f4d0e:
    r12 = r0 >> (0x00000013u & 0xFFu);
    r3 = r12 << (0x00000013u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4cf0;
L082f4d1c:
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r4) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0xFFFFFFFFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4ba6;
L082f4d26:
    goto L082f4c0e;
L082f4d28:
    r2 = (r1 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d54;
L082f4d30:
    if (r2 == 0) goto L082f4d54;
L082f4d32:
    r0 = (r1 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r0) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d54;
L082f4d3a:
    if (r0 == 0) goto L082f4d54;
L082f4d3c:
    r1 = (r1 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d54;
L082f4d44:
    goto L082f4c04;
L082f4d46:
    r12 = r1 >> (0x00000013u & 0xFFu);
    r3 = r12 << (0x00000013u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d28;
L082f4d54:
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 1004));
    r12 = r2 >> (0x00000014u & 0xFFu);
    r3 = r12 << (0x00000014u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4d8e;
L082f4d70:
    r3 = (r2 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d98;
L082f4d78:
    if (r3 == 0) goto L082f4d98;
L082f4d7a:
    r0 = (r2 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r0) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d98;
L082f4d82:
    if (r0 == 0) goto L082f4d98;
L082f4d84:
    r2 = (r2 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d98;
L082f4d8c:
    goto L082f4c04;
L082f4d8e:
    r0 = sh_lsr(r2, 0x00000013u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r1 = sh_lsl(r0, 0x00000013u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r1) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4d70;
L082f4d98:
    { int64_t _d = (int64_t)(r6) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000002u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    r0 = (uint32_t)(uintptr_t)(_frame + 1000);
    r1 = (uint32_t)(uintptr_t)(_frame + 1000) + 0x00000004u;
    r2 = r5;
    r0 = ext_082f490c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 1004));
    r12 = r1 >> (0x00000014u & 0xFFu);
    r3 = r12 << (0x00000014u & 0xFFu);
    { uint64_t _s = (uint64_t)(r3) + (0x00100000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00100000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4dd2;
L082f4db4:
    r3 = (r1 >> 17) & 0x00000003u;
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4ddc;
L082f4dbc:
    if (r3 == 0) goto L082f4ddc;
L082f4dbe:
    r0 = (r1 >> 12) & 0x0000000Fu;
    { int64_t _d = (int64_t)(r0) - (0x0000000Fu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x0000000Fu)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4ddc;
L082f4dc6:
    if (r0 == 0) goto L082f4ddc;
L082f4dc8:
    r1 = (r1 >> 10) & 0x00000003u;
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4ddc;
L082f4dd0:
    goto L082f4c04;
L082f4dd2:
    r0 = sh_lsr(r1, 0x00000013u);
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r2 = sh_lsl(r0, 0x00000013u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { uint64_t _s = (uint64_t)(r2) + (0x00200000u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00200000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082f4db4;
L082f4ddc:
    { int64_t _d = (int64_t)(r6) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000003u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    { int64_t _d = (int64_t)(r4) - (0xFFFFFFFFu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0xFFFFFFFFu)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082f4ba6;
L082f4de6:
    goto L082f4c0e;
    return r0;
}
