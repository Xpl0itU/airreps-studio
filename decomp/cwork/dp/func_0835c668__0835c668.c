/*
 * func_0835c668 — S865 CM4 image, flash 0x0835C668, 692 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0835c668  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0835c66c  ldr r6, [pc, #0x2ac]
 *   0x0835c66e  ldr r3, [pc, #0x2b0]
 *   0x0835c670  ldr.w r4, [r6, #0x2ac]
 *   0x0835c674  mov.w sl, #0xff
 *   0x0835c678  sub sp, #0x14
 *   0x0835c67a  mov r5, r0
 *   0x0835c67c  strb.w sl, [r3]
 *   0x0835c680  mov sb, r3
 *   0x0835c682  mov r8, r6
 *   0x0835c684  cmp r4, #0
 *   0x0835c686  beq #0x835c71e
 *   0x0835c688  movs r1, #0
 *   0x0835c68a  bl #0x8366098
 *   0x0835c68e  ldrb.w r2, [r5, #0x102]
 *   0x0835c692  ldrb r3, [r4, #0xd]
 *   0x0835c694  ldrh r0, [r4]
 *   0x0835c696  orr.w r3, r3, r2, lsl #5
 *   0x0835c69a  strb r3, [r4, #0xd]
 *   0x0835c69c  ldr r3, [pc, #0x284]
 *   0x0835c69e  movs r2, #1
 *   0x0835c6a0  strb r2, [r3, #0xb]
 *   0x0835c6a2  ldr r2, [pc, #0x284]
 *   0x0835c6a4  ldrh r3, [r2]
 *   0x0835c6a6  add r0, r4
 *   0x0835c6a8  cbz r3, #0x835c6ae
 *   0x0835c6aa  adds r3, #1
 *   0x0835c6ac  strh r3, [r2]
 *   0x0835c6ae  ldrb r3, [r4, #0xc]
 *   0x0835c6b0  cmp r3, #1
 *   0x0835c6b2  beq #0x835c6d2
 *   0x0835c6b4  ldrb r3, [r0, #4]
 *   0x0835c6b6  cmp r3, #6
 *   0x0835c6b8  bne #0x835c6d6
 *   0x0835c6ba  ldrb.w r3, [r8, #0x154]
 *   0x0835c6be  lsls r4, r3, #0x1a
 *   0x0835c6c0  bmi #0x835c6d2
 *   0x0835c6c2  lsls r1, r3, #0x18
 *   0x0835c6c4  bpl #0x835c6d2
 *   0x0835c6c6  ldrb r3, [r0, #8]
 *   0x0835c6c8  tst.w r3, #0xfd
 *   0x0835c6cc  bne #0x835c6d2
 *   0x0835c6ce  bl #0x835c62c
 *   0x0835c6d2  movs r0, #0x60
 *   0x0835c6d4  b #0x835c72a
 *   0x0835c6d6  cmp r3, #3
 *   0x0835c6d8  bne #0x835c6ee
 *   0x0835c6da  ldrb.w r3, [r8, #0x154]
 *   0x0835c6de  ands r1, r3, #0x20
 *   0x0835c6e2  bne #0x835c6d2
 *   0x0835c6e4  lsls r2, r3, #0x18
 *   0x0835c6e6  bpl #0x835c6d2
 *   0x0835c6e8  bl #0x8364ea8
 *   0x0835c6ec  b #0x835c6d2
 *   0x0835c6ee  cmp r3, #4
 *   0x0835c6f0  bne #0x835c6f6
 *   0x0835c6f2  movs r1, #1
 *   0x0835c6f4  b #0x835c6e8
 *   0x0835c6f6  cmp r3, #0x1c
 *   0x0835c6f8  bne #0x835c6d2
 *   0x0835c6fa  ldr r2, [pc, #0x230]
 *   0x0835c6fc  ldrb r3, [r2]
 *   0x0835c6fe  cmp r3, #2
 *   0x0835c700  bne #0x835c714
 *   0x0835c702  movs r3, #3
 *   0x0835c704  strb r3, [r2]
 *   0x0835c706  ldr r1, [pc, #0x228]
 *   0x0835c708  ldrb r3, [r0, #5]
 *   0x0835c70a  movs r2, #1
 *   0x0835c70c  mov r0, r2
 *   0x0835c70e  bl #0x8366168
 *   0x0835c712  b #0x835c6d2
 *   0x0835c714  movs r2, #0xff
 *   0x0835c716  strb r2, [r0, #5]
 *   0x0835c718  ldr r1, [pc, #0x218]
 *   0x0835c71a  movs r2, #1
 *   0x0835c71c  b #0x835c70c
 *   0x0835c71e  ldr.w fp, [r6, #0x26c]
 *   0x0835c722  cmp.w fp, #0
 *   0x0835c726  beq #0x835c730
 *   0x0835c728  movs r0, #0x10
 *   0x0835c72a  add sp, #0x14
 *   0x0835c72c  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0835c730  movs r0, #0x17
 *   0x0835c732  bl #0x8364e8c
 *   0x0835c736  cbz r0, #0x835c764
 *   0x0835c738  ldr.w r7, [r6, #0x2e4]
 *   0x0835c73c  ldrh r4, [r7]
 *   0x0835c73e  add r4, r7
 *   0x0835c740  add.w r1, r6, #0x154
 *   0x0835c744  mov r0, r4
 *   0x0835c746  bl #0x8366b68
 *   0x0835c74a  str.w r7, [r6, #0x2ac]
 *   0x0835c74e  mov r1, fp
 *   0x0835c750  mov r0, r5
 *   0x0835c752  bl #0x8366098
 *   0x0835c756  ldrb.w r2, [r5, #0x102]
 *   0x0835c75a  ldrb r3, [r7, #0xd]
 *   0x0835c75c  orr.w r3, r3, r2, lsl #5
 *   0x0835c760  strb r3, [r7, #0xd]
 *   0x0835c762  b #0x835c8aa
 *   0x0835c764  str r0, [sp, #0xc]
 *   0x0835c766  ldr r0, [pc, #0x1d0]
 *   0x0835c768  bl #0x8346f84
 *   0x0835c76c  mov r7, r0
 *   0x0835c76e  cmp r0, #0
 *   0x0835c770  beq #0x835c870
 *   0x0835c772  ldrh r4, [r0]
 *   0x0835c774  ldr r2, [sp, #0xc]
 *   0x0835c776  add r4, r0
 *   0x0835c778  ldrb r3, [r4, #4]
 *   0x0835c77a  cmp r3, #0x1c
 *   0x0835c77c  bne #0x835c79c
 *   0x0835c77e  ldr r1, [pc, #0x1ac]
 *   0x0835c780  ldrb r3, [r1]
 *   0x0835c782  cmp r3, #2
 *   0x0835c784  bne #0x835c866
 *   0x0835c786  strb r2, [r4, #5]
 *   0x0835c788  movs r3, #3
 *   0x0835c78a  strb r3, [r1]
 *   0x0835c78c  ldrb.w r3, [r6, #0x32c]
 *   0x0835c790  ldr r1, [pc, #0x1a8]
 *   0x0835c792  adds r3, #1
 *   0x0835c794  movs r2, #1
 *   0x0835c796  mov r0, r2
 *   0x0835c798  bl #0x8366168
 *   0x0835c79c  ldr r1, [pc, #0x1a0]
 *   0x0835c79e  mov r0, r4
 *   0x0835c7a0  bl #0x8366b68
 *   0x0835c7a4  mov r0, r5
 *   0x0835c7a6  str.w r7, [r8, #0x2ac]
 *   0x0835c7aa  movs r1, #0
 *   0x0835c7ac  bl #0x8366098
 *   0x0835c7b0  ldrb.w r2, [r5, #0x102]
 *   0x0835c7b4  ldrb r3, [r7, #0xd]
 *   0x0835c7b6  orr.w r3, r3, r2, lsl #5
 *   0x0835c7ba  strb r3, [r7, #0xd]
 *   0x0835c7bc  ldr r3, [pc, #0x164]
 *   0x0835c7be  movs r0, #1
 *   0x0835c7c0  strb r0, [r3, #0xb]
 *   0x0835c7c2  ldrb r3, [r4, #4]
 *   0x0835c7c4  cmp r3, #0x22
 *   0x0835c7c6  bne #0x835c7da
 *   0x0835c7c8  ldr r3, [pc, #0x178]
 *   0x0835c7ca  ldr r1, [pc, #0x17c]
 *   0x0835c7cc  ldr.w r3, [r3, #0x10c]
 *   0x0835c7d0  str r3, [sp]
 *   0x0835c7d2  ldr r3, [r4, #0xc]
 *   0x0835c7d4  movs r2, #2
 *   0x0835c7d6  bl #0x8366168
 *   0x0835c7da  ldrb r3, [r4, #4]
 *   0x0835c7dc  cmp r3, #0x23
 *   0x0835c7de  bne #0x835c7ec
 *   0x0835c7e0  movs r2, #1
 *   0x0835c7e2  ldr r3, [r4, #8]
 *   0x0835c7e4  ldr r1, [pc, #0x164]
 *   0x0835c7e6  mov r0, r2
 *   0x0835c7e8  bl #0x8366168
 *   0x0835c7ec  ldrh r4, [r7]
 *   0x0835c7ee  add r4, r7
 *   0x0835c7f0  ldrb r3, [r4, #4]
 *   0x0835c7f2  cmp r3, #6
 *   0x0835c7f4  bne #0x835c83a
 *   0x0835c7f6  ldrsb.w r2, [r8, #0x154]
 *   0x0835c7fa  ldrb.w r3, [r8, #0x154]
 *   0x0835c7fe  cmp r2, #0
 *   0x0835c800  bge #0x835c83a
 *   0x0835c802  lsls r3, r3, #0x1a
 *   0x0835c804  bmi #0x835c83a
 *   0x0835c806  ldrb r3, [r4, #8]
 *   0x0835c808  tst.w r3, #0xfd
 *   0x0835c80c  bne #0x835c83a
 *   0x0835c80e  mov r0, r4
 *   0x0835c810  bl #0x835c62c
 *   0x0835c814  ldr.w r1, [r4, #0x11]
 *   0x0835c818  add.w r0, r5, #0x150
 *   0x0835c81c  bl #0x835b6cc
 *   0x0835c820  ldr.w r2, [r4, #0x11]
 *   0x0835c824  ldr.w r3, [r4, #9]
 *   0x0835c828  str r2, [sp, #4]
 *   0x0835c82a  ldrh.w r2, [r4, #0xd]
 *   0x0835c82e  str r2, [sp]
 *   0x0835c830  ldr r1, [pc, #0x11c]
 *   0x0835c832  movs r2, #3
 *   0x0835c834  movs r0, #1
 *   0x0835c836  bl #0x8366168
 *   0x0835c83a  ldrb r3, [r4, #4]
 *   0x0835c83c  cmp r3, #0x10
 *   0x0835c83e  bne #0x835c85e
 *   0x0835c840  ldrb.w r3, [r8, #0x32c]
 *   0x0835c844  adds r3, #1
 *   0x0835c846  strb.w r3, [r8, #0x32c]
 *   0x0835c84a  ldrb r3, [r4, #5]
 *   0x0835c84c  and r3, r3, #0xfc
 *   0x0835c850  strb r3, [r4, #5]
 *   0x0835c852  ldrb.w r2, [r8, #0x32c]
 *   0x0835c856  and r2, r2, #3
 *   0x0835c85a  orrs r3, r2
 *   0x0835c85c  strb r3, [r4, #5]
 *   0x0835c85e  ldrb r3, [r4, #4]
 *   0x0835c860  strb.w r3, [sb]
 *   0x0835c864  b #0x835c6d2
 *   0x0835c866  ldr r1, [pc, #0xec]
 *   0x0835c868  strb.w sl, [r4, #5]
 *   0x0835c86c  movs r2, #1
 *   0x0835c86e  b #0x835c796
 *   0x0835c870  movs r0, #3
 *   0x0835c872  bl #0x8364e8c
 *   0x0835c876  mov r8, r0
 *   0x0835c878  cbz r0, #0x835c8b2
 *   0x0835c87a  ldr.w r8, [r6, #0x2e0]
 *   0x0835c87e  ldrh.w r4, [r8]
 *   0x0835c882  add r4, r8
 *   0x0835c884  add.w r1, r6, #0x154
 *   0x0835c888  mov r0, r4
 *   0x0835c88a  bl #0x8366b68
 *   0x0835c88e  mov r1, r7
 *   0x0835c890  mov r0, r5
 *   0x0835c892  str.w r8, [r6, #0x2ac]
 *   0x0835c896  bl #0x8366098
 *   0x0835c89a  ldrb.w r2, [r5, #0x102]
 *   0x0835c89e  ldrb.w r3, [r8, #0xd]
 *   0x0835c8a2  orr.w r3, r3, r2, lsl #5
 *   0x0835c8a6  strb.w r3, [r8, #0xd]
 *   0x0835c8aa  ldr r3, [pc, #0x78]
 *   0x0835c8ac  movs r2, #1
 *   0x0835c8ae  strb r2, [r3, #0xb]
 *   0x0835c8b0  b #0x835c85e
 *   0x0835c8b2  ldr r0, [pc, #0xa4]
 *   0x0835c8b4  bl #0x8346f84
 *   0x0835c8b8  mov r7, r0
 *   0x0835c8ba  cbz r0, #0x835c8d2
 *   0x0835c8bc  ldrh r4, [r0]
 *   0x0835c8be  add r4, r0
 *   0x0835c8c0  add.w r1, r6, #0x154
 *   0x0835c8c4  mov r0, r4
 *   0x0835c8c6  bl #0x8366b68
 *   0x0835c8ca  str.w r7, [r6, #0x2ac]
 *   0x0835c8ce  mov r1, r8
 *   0x0835c8d0  b #0x835c750
 *   0x0835c8d2  ldr r0, [pc, #0x88]
 *   0x0835c8d4  bl #0x8346f84
 *   0x0835c8d8  mov r8, r0
 *   0x0835c8da  cmp r0, #0
 *   0x0835c8dc  beq.w #0x835c728
 *   0x0835c8e0  ldrh r4, [r0]
 *   0x0835c8e2  add r4, r0
 *   0x0835c8e4  add.w r1, r6, #0x154
 *   0x0835c8e8  mov r0, r4
 *   0x0835c8ea  bl #0x8366b68
 *   0x0835c8ee  mov r1, r7
 *   0x0835c8f0  mov r0, r5
 *   0x0835c8f2  str.w r8, [r6, #0x2ac]
 *   0x0835c8f6  bl #0x8366098
 *   0x0835c8fa  ldrb.w r2, [r5, #0x102]
 *   0x0835c8fe  ldrb.w r3, [r8, #0xd]
 *   0x0835c902  orr.w r3, r3, r2, lsl #5
 *   0x0835c906  ldr r2, [pc, #0x1c]
 *   0x0835c908  strb.w r3, [r8, #0xd]
 *   0x0835c90c  movs r3, #1
 *   0x0835c90e  strb r3, [r2, #0xb]
 *   0x0835c910  ldrb r2, [r4, #4]
 *   0x0835c912  cmp r2, #0xd
 *   0x0835c914  itt eq
 *   0x0835c916  ldr r2, [pc, #0x10]
 *   0x0835c918  strh r3, [r2]
 *   0x0835c91a  b #0x835c85e
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08346f84(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835b6cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0835c62c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364e8c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08364ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366098(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366168(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08366b68(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0835c668(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0835c668;
L0835c668:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x04025B98u;
    r3 = 0x14245C5Au;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 684));
    r10 = 0x000000FFu;
    r5 = r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3)) = (uint8_t)r10;
    r9 = r3;
    r8 = r6;
    { int64_t _d = (int64_t)(r4) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000000u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835c71e;
L0835c688:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366098(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 258));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    r0 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = (r3 | sh_lsl(r2, 5u));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r3;
    r3 = 0x14245CB0u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    r2 = 0x14245C2Cu;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    r0 = r0 + r4;
    if (r3 == 0) goto L0835c6ae;
L0835c6aa:
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
L0835c6ae:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835c6d2;
L0835c6b4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c6d6;
L0835c6ba:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 340));
    r4 = sh_lsl(r3, 0x0000001Au);
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0835c6d2;
L0835c6c2:
    r1 = sh_lsl(r3, 0x00000018u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835c6d2;
L0835c6c6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    _res = (r3 & 0x000000FDu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c6d2;
L0835c6ce:
    r0 = ext_0835c62c(r0, r1, r2, r3);
L0835c6d2:
    r0 = 0x00000060u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835c72a;
L0835c6d6:
    { int64_t _d = (int64_t)(r3) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000003u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c6ee;
L0835c6da:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 340));
    r1 = (r3 & 0x00000020u);
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c6d2;
L0835c6e4:
    r2 = sh_lsl(r3, 0x00000018u);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L0835c6d2;
L0835c6e8:
    r0 = ext_08364ea8(r0, r1, r2, r3);
    goto L0835c6d2;
L0835c6ee:
    { int64_t _d = (int64_t)(r3) - (0x00000004u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000004u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c6f6;
L0835c6f2:
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835c6e8;
L0835c6f6:
    { int64_t _d = (int64_t)(r3) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c6d2;
L0835c6fa:
    r2 = 0x14244D3Au;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c714;
L0835c702:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r3;
    r1 = 0x060CDE64u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0835c70c:
    r0 = r2;
    r0 = ext_08366168(r0, r1, r2, r3);
    goto L0835c6d2;
L0835c714:
    r2 = 0x000000FFu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5)) = (uint8_t)r2;
    r1 = 0x060CDEA7u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835c70c;
L0835c71e:
    r11 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 620));
    { int64_t _d = (int64_t)(r11) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r11) ^ (0x00000000u)) & ((r11) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835c730;
L0835c728:
    r0 = 0x00000010u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0835c72a:
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0835c730:
    r0 = 0x00000017u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08364e8c(r0, r1, r2, r3);
    if (r0 == 0) goto L0835c764;
L0835c738:
    r7 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 740));
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    r4 = r4 + r7;
    r1 = r6 + 0x00000154u;
    r0 = r4;
    r0 = ext_08366b68(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 684)) = (uint32_t)r7;
    r1 = r11;
L0835c750:
    r0 = r5;
    r0 = ext_08366098(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 258));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13));
    r3 = (r3 | sh_lsl(r2, 5u));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13)) = (uint8_t)r3;
    goto L0835c8aa;
L0835c764:
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r0;
    r0 = 0x14245EA8u;
    r0 = ext_08346f84(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835c870;
L0835c772:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = *(volatile uint32_t *)((_frame + 980));
    r4 = r4 + r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x0000001Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000001Cu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c79c;
L0835c77e:
    r1 = 0x14244D3Au;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c866;
L0835c786:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r2;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 812));
    r1 = 0x060CDEE8u;
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0835c796:
    r0 = r2;
    r0 = ext_08366168(r0, r1, r2, r3);
L0835c79c:
    r1 = 0x04025CECu;
    r0 = r4;
    r0 = ext_08366b68(r0, r1, r2, r3);
    r0 = r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r8 + 684)) = (uint32_t)r7;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366098(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 258));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13));
    r3 = (r3 | sh_lsl(r2, 5u));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7 + 13)) = (uint8_t)r3;
    r3 = 0x14245CB0u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000022u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000022u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c7da;
L0835c7c8:
    r3 = 0xB0010000u;
    r1 = 0x060CDF68u;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 268));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
L0835c7da:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000023u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000023u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c7ec;
L0835c7e0:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r1 = 0x060CDFB9u;
    r0 = r2;
    r0 = ext_08366168(r0, r1, r2, r3);
L0835c7ec:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r7));
    r4 = r4 + r7;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000006u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000006u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c83a;
L0835c7f6:
    r2 = (uint32_t)(int32_t)(*(volatile int8_t *)(((uint8_t *)(uintptr_t)r8 + 340)));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 340));
    { int64_t _d = (int64_t)(r2) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000000u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fN == fV)) goto L0835c83a;
L0835c802:
    r3 = sh_lsl(r3, 0x0000001Au);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (fN) goto L0835c83a;
L0835c806:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    _res = (r3 & 0x000000FDu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c83a;
L0835c80e:
    r0 = r4;
    r0 = ext_0835c62c(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    r0 = r5 + 0x00000150u;
    r0 = ext_0835b6cc(r0, r1, r2, r3);
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint32_t *)((_frame + 968)) = (uint32_t)r2;
    r1 = 0x060562E6u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08366168(r0, r1, r2, r3);
L0835c83a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0835c85e;
L0835c840:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 812));
    { uint64_t _s = (uint64_t)(r3) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 812)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = (r3 & 0x000000FCu);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 812));
    r2 = (r2 & 0x00000003u);
    r3 = (r3 | r2);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r3;
L0835c85e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r9)) = (uint8_t)r3;
    goto L0835c6d2;
L0835c866:
    r1 = 0x060CDF29u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r10;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0835c796;
L0835c870:
    r0 = 0x00000003u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08364e8c(r0, r1, r2, r3);
    r8 = r0;
    if (r0 == 0) goto L0835c8b2;
L0835c87a:
    r8 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 736));
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r8));
    r4 = r4 + r8;
    r1 = r6 + 0x00000154u;
    r0 = r4;
    r0 = ext_08366b68(r0, r1, r2, r3);
    r1 = r7;
    r0 = r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 684)) = (uint32_t)r8;
    r0 = ext_08366098(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 258));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13));
    r3 = (r3 | sh_lsl(r2, 5u));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13)) = (uint8_t)r3;
L0835c8aa:
    r3 = 0x14245CB0u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 11)) = (uint8_t)r2;
    goto L0835c85e;
L0835c8b2:
    r0 = 0x14245E78u;
    r0 = ext_08346f84(r0, r1, r2, r3);
    r7 = r0;
    if (r0 == 0) goto L0835c8d2;
L0835c8bc:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = r4 + r0;
    r1 = r6 + 0x00000154u;
    r0 = r4;
    r0 = ext_08366b68(r0, r1, r2, r3);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 684)) = (uint32_t)r7;
    r1 = r8;
    goto L0835c750;
L0835c8d2:
    r0 = 0x14245E84u;
    r0 = ext_08346f84(r0, r1, r2, r3);
    r8 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0835c728;
L0835c8e0:
    r4 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r4 = r4 + r0;
    r1 = r6 + 0x00000154u;
    r0 = r4;
    r0 = ext_08366b68(r0, r1, r2, r3);
    r1 = r7;
    r0 = r5;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 684)) = (uint32_t)r8;
    r0 = ext_08366098(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 258));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13));
    r3 = (r3 | sh_lsl(r2, 5u));
    r2 = 0x14245CB0u;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 13)) = (uint8_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r2 + 11)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    { int64_t _d = (int64_t)(r2) - (0x0000000Du);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Du)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* itt: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x14245C2Cu;
    }
    if (fZ) {
        *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2)) = (uint16_t)r3;
    }
    goto L0835c85e;
    return r0;
}
