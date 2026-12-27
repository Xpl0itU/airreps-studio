/*
 * fn_082b6d4c — S865 CM4 image, flash 0x082B6D4C, 532 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082b6d4c  movs r1, #7
 *   0x082b6d4e  add.w r0, r7, #0x190
 *   0x082b6d52  ldr.w sb, [r6, #0x58]
 *   0x082b6d56  bl #0x82d2c16
 *   0x082b6d5a  mov r5, r0
 *   0x082b6d5c  cbz r0, #0x82b6d76
 *   0x082b6d5e  movs r2, #0
 *   0x082b6d60  mov r0, r2
 *   0x082b6d62  ldr r1, [pc, #0x138]
 *   0x082b6d64  bl #0x81fd344
 *   0x082b6d68  movs r0, #0xc
 *   0x082b6d6a  bl #0x829b5d8
 *   0x082b6d6e  movs r3, #4
 *   0x082b6d70  strh r0, [r4, #8]
 *   0x082b6d72  strb r3, [r4]
 *   0x082b6d74  b #0x82b6cb0
 *   0x082b6d76  mov r0, sb
 *   0x082b6d78  bl #0x82b5cec
 *   0x082b6d7c  cmp r0, #0
 *   0x082b6d7e  beq.w #0x82b6c18
 *   0x082b6d82  ldr r1, [pc, #0x11c]
 *   0x082b6d84  mov r2, r5
 *   0x082b6d86  mov r0, r5
 *   0x082b6d88  bl #0x81fd344
 *   0x082b6d8c  mov r1, r7
 *   0x082b6d8e  mov r0, sb
 *   0x082b6d90  bl #0x82b5cb0
 *   0x082b6d94  add.w r3, sb, #6
 *   0x082b6d98  str r3, [sp, #4]
 *   0x082b6d9a  cmp r5, #3
 *   0x082b6d9c  bne #0x82b6dbe
 *   0x082b6d9e  mov r1, r5
 *   0x082b6da0  mov r0, sb
 *   0x082b6da2  bl #0x82b5c38
 *   0x082b6da6  ldrb.w r3, [sb]
 *   0x082b6daa  bfi r3, r0, #3, #1
 *   0x082b6dae  strb.w r3, [sb]
 *   0x082b6db2  movs r0, #0xc
 *   0x082b6db4  bl #0x829b5d8
 *   0x082b6db8  movs r3, #4
 *   0x082b6dba  strh r0, [r4, #8]
 *   0x082b6dbc  b #0x82b6bee
 *   0x082b6dbe  ldrb r3, [r7, #0xd]
 *   0x082b6dc0  cmp r3, r5
 *   0x082b6dc2  beq #0x82b6df0
 *   0x082b6dc4  ldr r3, [sp, #4]
 *   0x082b6dc6  ldrb r3, [r3, r5]
 *   0x082b6dc8  lsls r3, r3, #0x1f
 *   0x082b6dca  bpl #0x82b6df0
 *   0x082b6dcc  movs r0, #7
 *   0x082b6dce  bl #0x82af5d8
 *   0x082b6dd2  str r0, [sp, #0xc]
 *   0x082b6dd4  uxtb r0, r5
 *   0x082b6dd6  bl #0x82d0b10
 *   0x082b6dda  ldr r2, [sp, #0xc]
 *   0x082b6ddc  str r0, [sp, #8]
 *   0x082b6dde  cbz r2, #0x82b6df4
 *   0x082b6de0  movs r1, #0
 *   0x082b6de2  bl #0x82d0d90
 *   0x082b6de6  ldr r3, [sp, #8]
 *   0x082b6de8  mov r0, sb
 *   0x082b6dea  mov r1, r3
 *   0x082b6dec  bl #0x82b5cb0
 *   0x082b6df0  adds r5, #1
 *   0x082b6df2  b #0x82b6d9a
 *   0x082b6df4  ldr r1, [pc, #0xac]
 *   0x082b6df6  mov.w r2, #0x768
 *   0x082b6dfa  mov r0, fp
 *   0x082b6dfc  bl #0x8267dd4
 *   0x082b6e00  b #0x82b6df0
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082af5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5c38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5cb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082b5cec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0b10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2c16(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082b6d4c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082b6d4c;
L082b6d4c:
    r1 = 0x00000007u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7 + 0x00000190u;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 88));
    r0 = ext_082d2c16(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L082b6d76;
L082b6d5e:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r2;
    r1 = 0x060C6DC8u;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    return r0;
L082b6d76:
    r0 = r9;
    r0 = ext_082b5cec(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) return r0;
L082b6d82:
    r1 = 0x060C6E0Eu;
    r2 = r5;
    r0 = r5;
    r0 = ext_081fd344(r0, r1, r2, r3);
    r1 = r7;
    r0 = r9;
    r0 = ext_082b5cb0(r0, r1, r2, r3);
    r3 = r9 + 0x00000006u;
    *(volatile uint32_t *)((_frame + 1028)) = (uint32_t)r3;
L082b6d9a:
    { int64_t _d = (int64_t)(r5) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000003u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082b6dbe;
L082b6d9e:
    r1 = r5;
    r0 = r9;
    r0 = ext_082b5c38(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9));
    r3 = (r3 & ~0x00000008u) | ((r0 << 3) & 0x00000008u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9)) = (uint8_t)r3;
    r0 = 0x0000000Cu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5d8(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    return r0;
L082b6dbe:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13));
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082b6df0;
L082b6dc4:
    r3 = *(volatile uint32_t *)((_frame + 1028));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + r5));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082b6df0;
L082b6dcc:
    r0 = 0x00000007u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082af5d8(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 1036)) = (uint32_t)r0;
    r0 = r5 & 0xFFu;
    r0 = ext_082d0b10(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)((_frame + 1036));
    *(volatile uint32_t *)((_frame + 1032)) = (uint32_t)r0;
    if (r2 == 0) goto L082b6df4;
L082b6de0:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d0d90(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)((_frame + 1032));
    r0 = r9;
    r1 = r3;
    r0 = ext_082b5cb0(r0, r1, r2, r3);
L082b6df0:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L082b6d9a;
L082b6df4:
    r1 = 0x0832FD93u;
    r2 = 0x00000768u;
    r0 = r11;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082b6df0;
    return r0;
}
