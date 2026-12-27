/*
 * fn_082ac3e6 — S865 CM4 image, flash 0x082AC3E6, 876 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082ac3e6  mov r0, r4
 *   0x082ac3e8  pop.w {r3, r4, r5, lr}
 *   0x082ac3ec  b.w #0x82ac664
 *   0x082ac664  push.w {r3, r4, r5, r6, r7, r8, sb, lr}
 *   0x082ac668  movs r1, #1
 *   0x082ac66a  ldrh r4, [r0]
 *   0x082ac66c  mov r5, r0
 *   0x082ac66e  movw r0, #0xfc05
 *   0x082ac672  bl #0x82abdb2
 *   0x082ac676  mov r8, r0
 *   0x082ac678  cmp r0, #0
 *   0x082ac67a  beq #0x82ac74e
 *   0x082ac67c  adds r3, r5, r4
 *   0x082ac67e  ldr r2, [pc, #0xd4]
 *   0x082ac680  ldrb r1, [r3, #3]
 *   0x082ac682  cbnz r1, #0x82ac6dc
 *   0x082ac684  strh r1, [r2]
 *   0x082ac686  ldrb r0, [r3, #8]
 *   0x082ac688  ldrb r1, [r3, #7]
 *   0x082ac68a  ldr r7, [pc, #0xcc]
 *   0x082ac68c  orr.w r1, r1, r0, lsl #8
 *   0x082ac690  strh r1, [r2, #0xa]
 *   0x082ac692  ldrb r0, [r3, #0xa]
 *   0x082ac694  ldrb r1, [r3, #9]
 *   0x082ac696  orr.w r1, r1, r0, lsl #8
 *   0x082ac69a  strh r1, [r2, #0xc]
 *   0x082ac69c  ldrb r1, [r3, #0xb]
 *   0x082ac69e  ldrb r0, [r3, #0xc]
 *   0x082ac6a0  orr.w r1, r1, r0, lsl #8
 *   0x082ac6a4  strh r1, [r2, #0xe]
 *   0x082ac6a6  ldrh r1, [r3, #0xe]
 *   0x082ac6a8  strh r1, [r2, #0x12]
 *   0x082ac6aa  ldrb r1, [r3, #0x10]
 *   0x082ac6ac  strb r1, [r2, #0x14]
 *   0x082ac6ae  ldrh.w r1, [r3, #0x11]
 *   0x082ac6b2  strh r1, [r2, #0x16]
 *   0x082ac6b4  ldrh.w r1, [r3, #0x13]
 *   0x082ac6b8  strh r1, [r2, #0x18]
 *   0x082ac6ba  ldrb r3, [r3, #0xd]
 *   0x082ac6bc  strb r3, [r7, #0xd]
 *   0x082ac6be  movs r6, #5
 *   0x082ac6c0  mov.w sb, #1
 *   0x082ac6c4  cmp r6, #8
 *   0x082ac6c6  uxtb r0, r6
 *   0x082ac6c8  bne #0x82ac70e
 *   0x082ac6ca  mov r0, r5
 *   0x082ac6cc  bl #0x8309150
 *   0x082ac6d0  mov r0, r8
 *   0x082ac6d2  bl #0x82abc2c
 *   0x082ac6d6  movs r0, #0
 *   0x082ac6d8  pop.w {r3, r4, r5, r6, r7, r8, sb, pc}
 *   0x082ac6dc  cmp r1, #1
 *   0x082ac6de  bne #0x82ac6f2
 *   0x082ac6e0  ldrb r0, [r3, #4]
 *   0x082ac6e2  strb r0, [r2, #3]
 *   0x082ac6e4  ldrb r0, [r3, #5]
 *   0x082ac6e6  strb r0, [r2, #4]
 *   0x082ac6e8  ldrb r0, [r3, #6]
 *   0x082ac6ea  strb r1, [r2]
 *   0x082ac6ec  strb r0, [r2, #5]
 *   0x082ac6ee  strb r1, [r2, #2]
 *   0x082ac6f0  b #0x82ac686
 *   0x082ac6f2  cmp r1, #2
 *   0x082ac6f4  bne #0x82ac686
 *   0x082ac6f6  ldrsb.w r0, [r3, #4]
 *   0x082ac6fa  strb r0, [r2, #6]
 *   0x082ac6fc  ldrsb.w r0, [r3, #5]
 *   0x082ac700  strb r0, [r2, #7]
 *   0x082ac702  ldrsb.w r0, [r3, #6]
 *   0x082ac706  strb r0, [r2, #8]
 *   0x082ac708  movs r1, #1
 *   0x082ac70a  strb r1, [r2, #1]
 *   0x082ac70c  b #0x82ac6ee
 *   0x082ac70e  ldr r2, [r7, #4]
 *   0x082ac710  lsl.w r3, sb, r6
 *   0x082ac714  tst r3, r2
 *   0x082ac716  beq #0x82ac74a
 *   0x082ac718  bl #0x82d0ab0
 *   0x082ac71c  mov r4, r0
 *   0x082ac71e  cbz r0, #0x82ac74a
 *   0x082ac720  ldrb r3, [r7, #0xd]
 *   0x082ac722  strb.w r3, [r0, #0x50]
 *   0x082ac726  bl #0x82af910
 *   0x082ac72a  cbz r0, #0x82ac74a
 *   0x082ac72c  ldrb r3, [r4, #5]
 *   0x082ac72e  cbnz r3, #0x82ac74a
 *   0x082ac730  ldrb.w r0, [r4, #0x4c]
 *   0x082ac734  cbnz r0, #0x82ac74a
 *   0x082ac736  bl #0x82af5d8
 *   0x082ac73a  mov r2, r0
 *   0x082ac73c  cbz r0, #0x82ac74a
 *   0x082ac73e  movs r1, #3
 *   0x082ac740  mov r0, r4
 *   0x082ac742  bl #0x82d0d90
 *   0x082ac746  strb.w sb, [r4, #0x4c]
 *   0x082ac74a  adds r6, #1
 *   0x082ac74c  b #0x82ac6c4
 *   0x082ac74e  movs r0, #1
 *   0x082ac750  b #0x82ac6d8
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abdb2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082af5d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082af910(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0ab0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d0d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082ac3e6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082ac3e6;
L082ac3e6:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1024);
    r4 = *(uint32_t *)(_frame + 1028);
    r5 = *(uint32_t *)(_frame + 1032);
    lr_ = *(uint32_t *)(_frame + 1036);
    goto L082ac664;
L082ac664:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = r6;
    *(uint32_t *)(_frame + 1024) = r7;
    *(uint32_t *)(_frame + 1028) = r8;
    *(uint32_t *)(_frame + 1032) = r9;
    *(uint32_t *)(_frame + 1036) = lr_;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = r0;
    r0 = 0xFC05u;
    r0 = ext_082abdb2(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ac74e;
L082ac67c:
    { uint64_t _s = (uint64_t)(r5) + (r4);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x14242F6Eu;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    if (r1 != 0) goto L082ac6dc;
L082ac684:
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r1;
L082ac686:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7));
    r7 = 0x14242404u;
    r1 = (r1 | sh_lsl(r0, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 10)) = (uint16_t)r1;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 10));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    r1 = (r1 | sh_lsl(r0, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 12)) = (uint16_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 12));
    r1 = (r1 | sh_lsl(r0, 8u));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 14)) = (uint16_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 14));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 18)) = (uint16_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 16));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 20)) = (uint8_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 17));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 22)) = (uint16_t)r1;
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 19));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 24)) = (uint16_t)r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 13));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13)) = (uint8_t)r3;
    r6 = 0x00000005u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = 0x00000001u;
L082ac6c4:
    { int64_t _d = (int64_t)(r6) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000008u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r6 & 0xFFu;
    if (!fZ) goto L082ac70e;
L082ac6ca:
    r0 = r5;
    r0 = ext_08309150(r0, r1, r2, r3);
    r0 = r8;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082ac6d8:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    r6 = *(uint32_t *)(_frame + 1020);
    r7 = *(uint32_t *)(_frame + 1024);
    r8 = *(uint32_t *)(_frame + 1028);
    r9 = *(uint32_t *)(_frame + 1032);
    return r0;
L082ac6dc:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ac6f2;
L082ac6e0:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 3)) = (uint8_t)r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 4)) = (uint8_t)r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 5)) = (uint8_t)r0;
L082ac6ee:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 2)) = (uint8_t)r1;
    goto L082ac686;
L082ac6f2:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082ac686;
L082ac6f6:
    r0 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 4)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 6)) = (uint8_t)r0;
    r0 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 5)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 7)) = (uint8_t)r0;
    r0 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r3 + 6)));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 8)) = (uint8_t)r0;
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 1)) = (uint8_t)r1;
    goto L082ac6ee;
L082ac70e:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7 + 4));
    r3 = r9 << (r6 & 0xFFu);
    _res = (r3 & r2);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082ac74a;
L082ac718:
    r0 = ext_082d0ab0(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082ac74a;
L082ac720:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 80)) = (uint8_t)r3;
    r0 = ext_082af910(r0, r1, r2, r3);
    if (r0 == 0) goto L082ac74a;
L082ac72c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    if (r3 != 0) goto L082ac74a;
L082ac730:
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 76));
    if (r0 != 0) goto L082ac74a;
L082ac736:
    r0 = ext_082af5d8(r0, r1, r2, r3);
    r2 = r0;
    if (r0 == 0) goto L082ac74a;
L082ac73e:
    r1 = 0x00000003u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_082d0d90(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 76)) = (uint8_t)r9;
L082ac74a:
    { uint64_t _s = (uint64_t)(r6) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = _res;
    goto L082ac6c4;
L082ac74e:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082ac6d8;
    return r0;
}
