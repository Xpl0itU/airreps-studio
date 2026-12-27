/*
 * fn_082de47c — S865 CM4 image, flash 0x082DE47C, 179262 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082de47c  push {r4, lr}
 *   0x082de47e  ldr r4, [pc, #0x78]
 *   0x082de480  ldrb.w r3, [r4, #0xb8]
 *   0x082de484  cmp r3, #0
 *   0x082de486  beq #0x82de4f6
 *   0x082de488  cmp r3, #4
 *   0x082de48a  bne #0x82de492
 *   0x082de48c  ldr.w r3, [r4, #0x38c]
 *   0x082de490  blx r3
 *   0x082de492  ldr r3, [pc, #0x68]
 *   0x082de494  ldr.w r2, [r4, #0xd4]
 *   0x082de498  ldrb r1, [r3]
 *   0x082de49a  ldrb r2, [r2]
 *   0x082de49c  cmp r1, r2
 *   0x082de49e  bne #0x82de4a8
 *   0x082de4a0  movs r2, #0xff
 *   0x082de4a2  strb r2, [r3]
 *   0x082de4a4  bl #0x830a1c0
 *   0x082de4a8  movs r3, #0
 *   0x082de4aa  strb.w r3, [r4, #0xb8]
 *   0x082de4ae  ldr.w r3, [r4, #0xd4]
 *   0x082de4b2  ldrb r0, [r3]
 *   0x082de4b4  bl #0x8309ac0
 *   0x082de4b8  ldr.w r0, [r4, #0xd4]
 *   0x082de4bc  bl #0x830a0a0
 *   0x082de4c0  ldr r1, [pc, #0x3c]
 *   0x082de4c2  ldrb.w r0, [r4, #0xb9]
 *   0x082de4c6  ldrb r3, [r1]
 *   0x082de4c8  asr.w r2, r3, r0
 *   0x082de4cc  lsls r2, r2, #0x1f
 *   0x082de4ce  bpl #0x82de4ea
 *   0x082de4d0  movs r2, #1
 *   0x082de4d2  lsls r2, r0
 *   0x082de4d4  bic.w r3, r3, r2
 *   0x082de4d8  strb r3, [r1]
 *   0x082de4da  ldr.w r3, [r4, #0xd4]
 *   0x082de4de  movs r0, #0
 *   0x082de4e0  pop.w {r4, lr}
 *   0x082de4e4  ldrb r1, [r3]
 *   0x082de4e6  b.w #0x830a0b0
 *   0x082de4ea  ldr r1, [pc, #0x18]
 *   0x082de4ec  ldr r0, [pc, #0x18]
 *   0x082de4ee  movs r2, #0x92
 *   0x082de4f0  bl #0x8267dd4
 *   0x082de4f4  b #0x82de4da
 *   0x082de4f6  pop {r4, pc}
 *   0x0830a0b0  push {r0}
 *   0x0830a0b2  ldr r0, [pc, #8]
 *   0x0830a0b4  mov ip, r0
 *   0x0830a0b6  pop {r0}
 *   0x0830a0b8  bx ip
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ac0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a0a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0830a1c0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082de47c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082de47c;
L082de47c:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x04025B98u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 184));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082de4f6;
L082de488:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082de492;
L082de48c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 908));
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L082de492:
    r3 = 0x0402445Cu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082de4a8;
L082de4a0:
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r2;
    r0 = ext_0830a1c0(r0, r1, r2, r3);
L082de4a8:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 184)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_08309ac0(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r0 = ext_0830a0a0(r0, r1, r2, r3);
    r1 = 0x14246038u;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 185));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r2 = (uint32_t)((int32_t)r3 >> (r0 & 0xFFu));
    r2 = sh_lsl(r2, 0x0000001Fu);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082de4ea;
L082de4d0:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = sh_lsl(r2, r0);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = (r3 & ~r2);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
L082de4da:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 212));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    goto L0830a0b0;
L082de4ea:
    r1 = 0x08330FA4u;
    r0 = 0x0832E881u;
    r2 = 0x00000092u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082de4da;
L082de4f6:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0830a0b0:
    *(uint32_t *)(_frame + 1020) = r0;
    r0 = 0x0401F47Du;
    r12 = r0;
    r0 = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
