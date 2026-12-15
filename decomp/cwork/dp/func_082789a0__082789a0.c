/*
 * func_082789a0 — S865 CM4 image, flash 0x082789A0, 222 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082789a0  push.w {r0, r1, r2, r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x082789a4  movs r3, #0
 *   0x082789a6  mov r7, r0
 *   0x082789a8  mov r8, r1
 *   0x082789aa  add r0, sp, #4
 *   0x082789ac  movs r1, #1
 *   0x082789ae  str r3, [sp, #4]
 *   0x082789b0  bl #0x82757a0
 *   0x082789b4  cbz r0, #0x8278a02
 *   0x082789b6  ldr r1, [sp, #4]
 *   0x082789b8  ldr r0, [pc, #0xc4]
 *   0x082789ba  movs r2, #6
 *   0x082789bc  adds r1, #0x23
 *   0x082789be  bl #0x8283798
 *   0x082789c2  ldr r4, [pc, #0xc0]
 *   0x082789c4  ldr r2, [r4, #0x10]
 *   0x082789c6  cbnz r2, #0x82789ee
 *   0x082789c8  lsls r5, r7, #3
 *   0x082789ca  movs r3, #0xb0
 *   0x082789cc  mov r1, r5
 *   0x082789ce  mov r0, r2
 *   0x082789d0  bl #0x82822e4
 *   0x082789d4  str r0, [r4, #0x10]
 *   0x082789d6  cbnz r0, #0x82789e4
 *   0x082789d8  ldr r2, [pc, #0xac]
 *   0x082789da  movs r3, #0xb3
 *   0x082789dc  add.w r1, r2, #0x4a
 *   0x082789e0  bl #0x81fc7fc
 *   0x082789e4  ldr r0, [r4, #0x10]
 *   0x082789e6  mov r2, r5
 *   0x082789e8  movs r1, #0
 *   0x082789ea  bl #0x828380c
 *   0x082789ee  ldr.w sl, [pc, #0xa8]
 *   0x082789f2  ldr.w fp, [pc, #0xa8]
 *   0x082789f6  str r7, [r4]
 *   0x082789f8  movs r5, #0
 *   0x082789fa  cmp r5, r7
 *   0x082789fc  bne #0x8278a10
 *   0x082789fe  movs r0, #0
 *   0x08278a00  b #0x8278a50
 *   0x08278a02  ldr r2, [pc, #0x88]
 *   0x08278a04  movs r3, #0xaa
 *   0x08278a06  add.w r1, r2, #0x4a
 *   0x08278a0a  bl #0x81fc7fc
 *   0x08278a0e  b #0x82789c2
 *   0x08278a10  ldr r3, [r4, #0x10]
 *   0x08278a12  mov r1, r8
 *   0x08278a14  add.w r3, r3, r5, lsl #3
 *   0x08278a18  ldrh r2, [r1], #3
 *   0x08278a1c  strh r2, [r3, #6]
 *   0x08278a1e  ldr r0, [r4, #0x10]
 *   0x08278a20  movs r2, #6
 *   0x08278a22  add.w r0, r0, r5, lsl #3
 *   0x08278a26  bl #0x8283798
 *   0x08278a2a  lsl.w sb, r5, #3
 *   0x08278a2e  add.w r8, r8, #9
 *   0x08278a32  cbz r5, #0x8278a7a
 *   0x08278a34  movs r2, #0xbf
 *   0x08278a36  mov r1, sl
 *   0x08278a38  movs r0, #2
 *   0x08278a3a  bl #0x82828f4
 *   0x08278a3e  mov r6, r0
 *   0x08278a40  cbnz r0, #0x8278a56
 *   0x08278a42  ldr r2, [pc, #0x4c]
 *   0x08278a44  movs r3, #0xc1
 *   0x08278a46  add.w r1, r2, #0x4a
 *   0x08278a4a  bl #0x81fc7fc
 *   0x08278a4e  ldr r0, [pc, #0x44]
 *   0x08278a50  add sp, #0xc
 *   0x08278a52  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x08278a56  ldr r1, [r4, #0x10]
 *   0x08278a58  movs r2, #6
 *   0x08278a5a  add r1, sb
 *   0x08278a5c  adds r0, #0x23
 *   0x08278a5e  bl #0x8283798
 *   0x08278a62  ldr r3, [r4, #0x10]
 *   0x08278a64  add r3, sb
 *   0x08278a66  mov r0, fp
 *   0x08278a68  ldrh r3, [r3, #6]
 *   0x08278a6a  strh r3, [r6, #0x16]
 *   0x08278a6c  movs r2, #0
 *   0x08278a6e  mov r1, r6
 *   0x08278a70  bl #0x8281ea4
 *   0x08278a74  mov r0, r6
 *   0x08278a76  bl #0x826bcb0
 *   0x08278a7a  adds r5, #1
 *   0x08278a7c  b #0x82789fa
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826bcb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082757a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281ea4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082822e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_082789a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082789a0;
L082789a0:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r0;
    r8 = r1;
    r0 = (uint32_t)(uintptr_t)(_frame + 976) + 0x00000004u;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r3;
    r0 = ext_082757a0(r0, r1, r2, r3);
    if (r0 == 0) goto L08278a02;
L082789b6:
    r1 = *(volatile uint32_t *)((_frame + 980));
    r0 = 0x14241460u;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r1) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r1) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
L082789c2:
    r4 = 0x1424144Cu;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    if (r2 != 0) goto L082789ee;
L082789c8:
    r5 = sh_lsl(r7, 0x00000003u);
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = 0x000000B0u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r2;
    r0 = ext_082822e4(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint32_t)r0;
    if (r0 != 0) goto L082789e4;
L082789d8:
    r2 = 0x060D8A3Cu;
    r3 = 0x000000B3u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L082789e4:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0828380c(r0, r1, r2, r3);
L082789ee:
    r10 = 0x0832C74Fu;
    r11 = 0x14241688u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r7;
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082789fa:
    { int64_t _d = (int64_t)(r5) - (r7);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (r7)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08278a10;
L082789fe:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08278a50;
L08278a02:
    r2 = 0x060D89C4u;
    r3 = 0x000000AAu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    goto L082789c2;
L08278a10:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r1 = r8;
    r3 = r3 + sh_lsl(r5, 3u);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 3;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6)) = (uint16_t)r2;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + sh_lsl(r5, 3u);
    r0 = ext_08283798(r0, r1, r2, r3);
    r9 = r5 << (0x00000003u & 0xFFu);
    r8 = r8 + 0x00000009u;
    if (r5 == 0) goto L08278a7a;
L08278a34:
    r2 = 0x000000BFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r10;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r6 = r0;
    if (r0 != 0) goto L08278a56;
L08278a42:
    r2 = 0x060D8ACEu;
    r3 = 0x000000C1u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Au;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
    r0 = 0x03FFFFF1u;
L08278a50:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L08278a56:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + r9;
    { uint64_t _s = (uint64_t)(r0) + (0x00000023u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000023u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08283798(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r3 = r3 + r9;
    r0 = r11;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 22)) = (uint16_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6;
    r0 = ext_08281ea4(r0, r1, r2, r3);
    r0 = r6;
    r0 = ext_0826bcb0(r0, r1, r2, r3);
L08278a7a:
    { uint64_t _s = (uint64_t)(r5) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = _res;
    goto L082789fa;
    return r0;
}
