/*
 * func_0821a874 — S865 CM4 image, flash 0x0821A874, 650 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0821a874  push.w {r4, r5, r6, r7, r8, sb, sl, fp, lr}
 *   0x0821a878  ubfx r3, r0, #0x10, #4
 *   0x0821a87c  sub sp, #0x34
 *   0x0821a87e  movs r7, #1
 *   0x0821a880  lsls r7, r3
 *   0x0821a882  mov r5, r1
 *   0x0821a884  mov r6, r0
 *   0x0821a886  bl #0x821a1f0
 *   0x0821a88a  mov r4, r0
 *   0x0821a88c  bl #0x820e51c
 *   0x0821a890  tst.w r7, #0xc
 *   0x0821a894  beq.w #0x821aadc
 *   0x0821a898  ldr r0, [r4, #8]
 *   0x0821a89a  cbnz r0, #0x821a8a8
 *   0x0821a89c  mov r2, r5
 *   0x0821a89e  mov r1, r6
 *   0x0821a8a0  mov r0, r4
 *   0x0821a8a2  bl #0x821a850
 *   0x0821a8a6  b #0x821aad8
 *   0x0821a8a8  ldr r3, [pc, #0x254]
 *   0x0821a8aa  ldrh.w sl, [r0, #8]
 *   0x0821a8ae  movs r2, #0
 *   0x0821a8b0  str r2, [sp, #0xc]
 *   0x0821a8b2  mov r7, r2
 *   0x0821a8b4  mov lr, r3
 *   0x0821a8b6  add.w r8, r4, #0xcc
 *   0x0821a8ba  ldr r2, [sp, #0xc]
 *   0x0821a8bc  cmp r2, #0xc
 *   0x0821a8be  bne #0x821a908
 *   0x0821a8c0  ldrb r3, [r0]
 *   0x0821a8c2  cmp r3, #1
 *   0x0821a8c4  bne.w #0x821aad2
 *   0x0821a8c8  bl #0x81fdb00
 *   0x0821a8cc  cmp r0, #0x20
 *   0x0821a8ce  bne.w #0x821aaf2
 *   0x0821a8d2  movs r2, #0x14
 *   0x0821a8d4  movs r1, #0
 *   0x0821a8d6  add r0, sp, #0x1c
 *   0x0821a8d8  bl #0x82665c0
 *   0x0821a8dc  cmp r5, #0
 *   0x0821a8de  beq.w #0x821aa82
 *   0x0821a8e2  ldr r3, [pc, #0x220]
 *   0x0821a8e4  add r3, r6
 *   0x0821a8e6  cmp r3, #0x17
 *   0x0821a8e8  bhi.w #0x821aa7e
 *   0x0821a8ec  tbb [pc, r3]
 *   0x0821a908  ldr r2, [r3, #4]
 *   0x0821a90a  cmp r6, r2
 *   0x0821a90c  bne #0x821a92a
 *   0x0821a90e  ldrh r2, [r3]
 *   0x0821a910  cmp r2, sl
 *   0x0821a912  bne #0x821a92a
 *   0x0821a914  ldrb r2, [r3, #0x11]
 *   0x0821a916  ldrh.w sb, [r3, #2]
 *   0x0821a91a  mov r1, r2
 *   0x0821a91c  mov.w ip, #0
 *   0x0821a920  add.w r2, r4, #0xc
 *   0x0821a924  cmp r8, r2
 *   0x0821a926  bne #0x821aa10
 *   0x0821a928  mov r7, ip
 *   0x0821a92a  adds r3, #0x14
 *   0x0821a92c  cmp r7, #0
 *   0x0821a92e  beq.w #0x821aa40
 *   0x0821a932  ldr r3, [sp, #0xc]
 *   0x0821a934  ldr r1, [pc, #0x1d0]
 *   0x0821a936  ldr r0, [pc, #0x1d4]
 *   0x0821a938  movs r6, #0x14
 *   0x0821a93a  mla r6, r6, r3, lr
 *   0x0821a93e  ldrd sb, r8, [r6, #8]
 *   0x0821a942  movs r2, #2
 *   0x0821a944  str.w r8, [sp]
 *   0x0821a948  mov r3, sb
 *   0x0821a94a  bl #0x8309260
 *   0x0821a94e  ldrb r6, [r6, #0x10]
 *   0x0821a950  cmp r6, #0
 *   0x0821a952  beq #0x821a9d4
 *   0x0821a954  ldr r3, [r4, #8]
 *   0x0821a956  ldrb r3, [r3]
 *   0x0821a958  cmp r3, #1
 *   0x0821a95a  bne #0x821a962
 *   0x0821a95c  ldrb r6, [r7]
 *   0x0821a95e  cmp r6, #1
 *   0x0821a960  beq #0x821a9d4
 *   0x0821a962  movs r1, #0
 *   0x0821a964  movs r2, #0x14
 *   0x0821a966  add r0, sp, #0x1c
 *   0x0821a968  strd r1, r1, [sp, #0x10]
 *   0x0821a96c  str.w r1, [sp, #0x17]
 *   0x0821a970  bl #0x82665c0
 *   0x0821a974  bl #0x81fdb00
 *   0x0821a978  movw r3, #0xb01
 *   0x0821a97c  sub.w r2, r0, #0x40
 *   0x0821a980  strh.w r3, [sp, #0x10]
 *   0x0821a984  rsbs r3, r2, #0
 *   0x0821a986  adcs r3, r2
 *   0x0821a988  strb.w r3, [sp, #0x12]
 *   0x0821a98c  mov r1, r7
 *   0x0821a98e  movs r3, #1
 *   0x0821a990  strb.w r3, [sp, #0x13]
 *   0x0821a994  ldrb r3, [r1], #1
 *   0x0821a998  strb.w r3, [sp, #0x14]
 *   0x0821a99c  mov r6, r0
 *   0x0821a99e  movs r2, #6
 *   0x0821a9a0  add.w r0, sp, #0x15
 *   0x0821a9a4  bl #0x820e4aa
 *   0x0821a9a8  movs r3, #0x3e
 *   0x0821a9aa  add.w sl, sp, #0x10
 *   0x0821a9ae  strb.w r3, [sp, #0x1c]
 *   0x0821a9b2  cmp r6, #0x40
 *   0x0821a9b4  mov.w r3, #0xb
 *   0x0821a9b8  str.w sl, [sp, #0x2c]
 *   0x0821a9bc  str r3, [sp, #0x24]
 *   0x0821a9be  add r0, sp, #0x1c
 *   0x0821a9c0  bne #0x821aa2a
 *   0x0821a9c2  bl #0x820c97c
 *   0x0821a9c6  mov r3, r0
 *   0x0821a9c8  ldr r1, [pc, #0x144]
 *   0x0821a9ca  ldr r0, [pc, #0x140]
 *   0x0821a9cc  movs r2, #1
 *   0x0821a9ce  bl #0x8309260
 *   0x0821a9d2  movs r6, #1
 *   0x0821a9d4  ldr r3, [r4, #8]
 *   0x0821a9d6  ldrb r3, [r3]
 *   0x0821a9d8  cmp r3, #1
 *   0x0821a9da  bne #0x821aa30
 *   0x0821a9dc  mov r2, r5
 *   0x0821a9de  mov r1, sb
 *   0x0821a9e0  mov r0, r4
 *   0x0821a9e2  bl #0x821a7f8
 *   0x0821a9e6  ldrb r3, [r7]
 *   0x0821a9e8  cmp r3, #1
 *   0x0821a9ea  bne #0x821aa38
 *   0x0821a9ec  mov r2, r5
 *   0x0821a9ee  mov r1, r8
 *   0x0821a9f0  mov r0, r4
 *   0x0821a9f2  bl #0x821a7f8
 *   0x0821a9f6  mov r5, r0
 *   0x0821a9f8  cbz r6, #0x821aa04
 *   0x0821a9fa  movs r2, #1
 *   0x0821a9fc  mov r1, r7
 *   0x0821a9fe  mov r0, r4
 *   0x0821aa00  bl #0x821a2d0
 *   0x0821aa04  bl #0x820e520
 *   0x0821aa08  mov r0, r5
 *   0x0821aa0a  add sp, #0x34
 *   0x0821aa0c  pop.w {r4, r5, r6, r7, r8, sb, sl, fp, pc}
 *   0x0821aa10  cmp r0, r2
 *   0x0821aa12  mov r7, r2
 *   0x0821aa14  beq #0x821aa26
 *   0x0821aa16  ldrh.w fp, [r2, #8]
 *   0x0821aa1a  tst.w sb, fp
 *   0x0821aa1e  beq #0x821aa26
 *   0x0821aa20  cmp r1, #0
 *   0x0821aa22  beq #0x821a92a
 *   0x0821aa24  mov ip, r2
 *   0x0821aa26  adds r2, #0x20
 *   0x0821aa28  b #0x821a924
 *   0x0821aa2a  bl #0x820c974
 *   0x0821aa2e  b #0x821a9c6
 *   0x0821aa30  mov r0, sb
 *   0x0821aa32  bl #0x821a7d0
 *   0x0821aa36  b #0x821a9e6
 *   0x0821aa38  mov r0, r8
 *   0x0821aa3a  bl #0x821a7d0
 *   0x0821aa3e  b #0x821a9f6
 *   0x0821aa40  ldr r2, [sp, #0xc]
 *   0x0821aa42  adds r2, #1
 *   0x0821aa44  str r2, [sp, #0xc]
 *   0x0821aa46  b #0x821a8ba
 *   0x0821aa48  movs r7, #1
 *   0x0821aa4a  ldr r1, [pc, #0xc8]
 *   0x0821aa4c  ldr r0, [pc, #0xbc]
 *   0x0821aa4e  mov r3, r7
 *   0x0821aa50  movs r2, #1
 *   0x0821aa52  bl #0x8309260
 *   0x0821aa56  add.w r0, r7, #0x10
 *   0x0821aa5a  uxth r0, r0
 *   0x0821aa5c  bl #0x820e492
 *   0x0821aa60  mov r4, r0
 *   0x0821aa62  cbnz r0, #0x821aa86
 *   0x0821aa64  movs r5, #0
 *   0x0821aa66  b #0x821aa04
 *   0x0821aa68  movs r7, #6
 *   0x0821aa6a  b #0x821aa4a
 *   0x0821aa6c  movs r7, #7
 *   0x0821aa6e  b #0x821aa4a
 *   0x0821aa70  movs r7, #0xc
 *   0x0821aa72  b #0x821aa4a
 *   0x0821aa74  mov r0, r5
 *   0x0821aa76  bl #0x820e4b2
 *   0x0821aa7a  mov r7, r0
 *   0x0821aa7c  b #0x821aa4a
 *   0x0821aa7e  movs r7, #0
 *   0x0821aa80  b #0x821aa4a
 *   0x0821aa82  mov r7, r5
 *   0x0821aa84  b #0x821aa56
 *   0x0821aa86  movw r3, #0x1003
 *   0x0821aa8a  strh r3, [r0]
 *   0x0821aa8c  movs r3, #0
 *   0x0821aa8e  strb r3, [r0, #2]
 *   0x0821aa90  strd r6, r7, [r0, #4]
 *   0x0821aa94  mov r2, r7
 *   0x0821aa96  mov r1, r5
 *   0x0821aa98  adds r0, #0xc
 *   0x0821aa9a  bl #0x820e4aa
 *   0x0821aa9e  movs r3, #0x3e
 *   0x0821aaa0  strb.w r3, [sp, #0x1c]
 *   0x0821aaa4  movs r3, #0x10
 *   0x0821aaa6  str r4, [sp, #0x2c]
 *   0x0821aaa8  str r3, [sp, #0x24]
 *   0x0821aaaa  bl #0x81fdb00
 *   0x0821aaae  cmp r0, #0x20
 *   0x0821aab0  bne #0x821aace
 *   0x0821aab2  add r0, sp, #0x1c
 *   0x0821aab4  bl #0x820c974
 *   0x0821aab8  mov r5, r0
 *   0x0821aaba  mov r0, r4
 *   0x0821aabc  bl #0x820e486
 *   0x0821aac0  ldr r1, [pc, #0x54]
 *   0x0821aac2  ldr r0, [pc, #0x48]
 *   0x0821aac4  mov r3, r5
 *   0x0821aac6  movs r2, #1
 *   0x0821aac8  bl #0x8309260
 *   0x0821aacc  b #0x821aa64
 *   0x0821aace  ldr r5, [pc, #0x4c]
 *   0x0821aad0  b #0x821aaba
 *   0x0821aad2  mov r0, r6
 *   0x0821aad4  bl #0x821a7d0
 *   0x0821aad8  mov r5, r0
 *   0x0821aada  b #0x821aa04
 *   0x0821aadc  tst.w r7, #0x30
 *   0x0821aae0  beq.w #0x821a89c
 *   0x0821aae4  ldr r3, [r4, #8]
 *   0x0821aae6  cmp r3, #0
 *   0x0821aae8  beq.w #0x821a89c
 *   0x0821aaec  ldrb r3, [r3]
 *   0x0821aaee  cmp r3, #1
 *   0x0821aaf0  bne #0x821aad2
 *   0x0821aaf2  mov r2, r5
 *   0x0821aaf4  mov r1, r6
 *   0x0821aaf6  mov r0, r4
 *   0x0821aaf8  bl #0x821a7f8
 *   0x0821aafc  b #0x821aad8
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdb00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c974(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c97c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e486(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e492(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4aa(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e4b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e51c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820e520(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a1f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a2d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a7d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a7f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0821a850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0821a874(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L0821a874;
L0821a874:
    *(uint32_t *)(_frame + 988) = r4;
    *(uint32_t *)(_frame + 992) = r5;
    *(uint32_t *)(_frame + 996) = r6;
    *(uint32_t *)(_frame + 1000) = r7;
    *(uint32_t *)(_frame + 1004) = r8;
    *(uint32_t *)(_frame + 1008) = r9;
    *(uint32_t *)(_frame + 1012) = r10;
    *(uint32_t *)(_frame + 1016) = r11;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = (r0 >> 16) & 0x0000000Fu;
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = sh_lsl(r7, r3);
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r5 = r1;
    r6 = r0;
    r0 = ext_0821a1f0(r0, r1, r2, r3);
    r4 = r0;
    r0 = ext_0820e51c(r0, r1, r2, r3);
    _res = (r7 & 0x0000000Cu);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821aadc;
L0821a898:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (r0 != 0) goto L0821a8a8;
L0821a89c:
    r2 = r5;
    r1 = r6;
    r0 = r4;
    r0 = ext_0821a850(r0, r1, r2, r3);
    goto L0821aad8;
L0821a8a8:
    r3 = 0x08310F38u;
    r10 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 8));
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    r7 = r2;
    lr_ = r3;
    r8 = r4 + 0x000000CCu;
L0821a8ba:
    r2 = *(volatile uint32_t *)((_frame + 948));
    { int64_t _d = (int64_t)(r2) - (0x0000000Cu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x0000000Cu)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821a908;
L0821a8c0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821aad2;
L0821a8c8:
    r0 = ext_081fdb00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821aaf2;
L0821a8d2:
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = ext_082665c0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r5) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000000u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821aa82;
L0821a8e2:
    r3 = 0x07EDFFFAu;
    r3 = r3 + r6;
    { int64_t _d = (int64_t)(r3) - (0x00000017u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000017u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0821aa7e;
L0821a8ec:
    switch (r3) {
    case 0: goto L0821aa68;
    case 1: goto L0821aa68;
    case 2: goto L0821aa7e;
    case 3: goto L0821aa7e;
    case 4: goto L0821aa48;
    case 5: goto L0821aa7e;
    case 6: goto L0821aa48;
    case 7: goto L0821aa7e;
    case 8: goto L0821aa7e;
    case 9: goto L0821aa7e;
    case 10: goto L0821aa48;
    case 11: goto L0821aa6c;
    case 12: goto L0821aa74;
    case 13: goto L0821aa48;
    case 14: goto L0821aa7e;
    case 15: goto L0821aa7e;
    case 16: goto L0821aa7e;
    case 17: goto L0821aa7e;
    case 18: goto L0821aa7e;
    case 19: goto L0821aa7e;
    case 20: goto L0821aa48;
    case 21: goto L0821aa48;
    case 22: goto L0821aa48;
    case 23: goto L0821aa70;
    default: return r0; }
L0821a908:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    { int64_t _d = (int64_t)(r6) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (r2)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821a92a;
L0821a90e:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r2) - (r10);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r10)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821a92a;
L0821a914:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17));
    r9 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    r1 = r2;
    r12 = 0x00000000u;
    r2 = r4 + 0x0000000Cu;
L0821a924:
    { int64_t _d = (int64_t)(r8) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (r2)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821aa10;
L0821a928:
    r7 = r12;
L0821a92a:
    { uint64_t _s = (uint64_t)(r3) + (0x00000014u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((0x00000014u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r7) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r7) ^ (0x00000000u)) & ((r7) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821aa40;
L0821a932:
    r3 = *(volatile uint32_t *)((_frame + 948));
    r1 = 0x0607DC87u;
    r0 = 0x08339484u;
    r6 = 0x00000014u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 * r3 + lr_;
    r9 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8));
    r8 = *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) + 4);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 936)) = (uint32_t)r8;
    r3 = r9;
    r0 = ext_08309260(r0, r1, r2, r3);
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 16));
    { int64_t _d = (int64_t)(r6) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000000u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821a9d4;
L0821a954:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821a962;
L0821a95c:
    r6 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r6) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000001u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821a9d4;
L0821a962:
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    *(volatile uint32_t *)((_frame + 952)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 952)) + 4) = r1;
    *(volatile uint32_t *)((_frame + 959)) = (uint32_t)r1;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r0 = ext_081fdb00(r0, r1, r2, r3);
    r3 = 0x0B01u;
    r2 = r0 - 0x00000040u;
    *(volatile uint16_t *)((_frame + 952)) = (uint16_t)r3;
    { int64_t _d = (int64_t)(0x00000000u) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r2)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (r2) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)((_frame + 954)) = (uint8_t)r3;
    r1 = r7;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 955)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1));
    r1 += 1;
    *(volatile uint8_t *)((_frame + 956)) = (uint8_t)r3;
    r6 = r0;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000015u;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = 0x0000003Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r10 = (uint32_t)(uintptr_t)(_frame + 936) + 0x00000010u;
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r6) - (0x00000040u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r6) ^ (0x00000040u)) & ((r6) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000000Bu;
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r10;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    if (!fZ) goto L0821aa2a;
L0821a9c2:
    r0 = ext_0820c97c(r0, r1, r2, r3);
L0821a9c6:
    r3 = r0;
    r1 = 0x0607DCEAu;
    r0 = 0x08339484u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r6 = 0x00000001u;
    _res = r6;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821a9d4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821aa30;
L0821a9dc:
    r2 = r5;
    r1 = r9;
    r0 = r4;
    r0 = ext_0821a7f8(r0, r1, r2, r3);
L0821a9e6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821aa38;
L0821a9ec:
    r2 = r5;
    r1 = r8;
    r0 = r4;
    r0 = ext_0821a7f8(r0, r1, r2, r3);
L0821a9f6:
    r5 = r0;
    if (r6 == 0) goto L0821aa04;
L0821a9fa:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = r4;
    r0 = ext_0821a2d0(r0, r1, r2, r3);
L0821aa04:
    r0 = ext_0820e520(r0, r1, r2, r3);
    r0 = r5;
    r4 = *(uint32_t *)(_frame + 988);
    r5 = *(uint32_t *)(_frame + 992);
    r6 = *(uint32_t *)(_frame + 996);
    r7 = *(uint32_t *)(_frame + 1000);
    r8 = *(uint32_t *)(_frame + 1004);
    r9 = *(uint32_t *)(_frame + 1008);
    r10 = *(uint32_t *)(_frame + 1012);
    r11 = *(uint32_t *)(_frame + 1016);
    return r0;
L0821aa10:
    { int64_t _d = (int64_t)(r0) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (r2)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r7 = r2;
    if (fZ) goto L0821aa26;
L0821aa16:
    r11 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2 + 8));
    _res = (r9 & r11);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821aa26;
L0821aa20:
    { int64_t _d = (int64_t)(r1) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000000u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821a92a;
L0821aa24:
    r12 = r2;
L0821aa26:
    { uint64_t _s = (uint64_t)(r2) + (0x00000020u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000020u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    goto L0821a924;
L0821aa2a:
    r0 = ext_0820c974(r0, r1, r2, r3);
    goto L0821a9c6;
L0821aa30:
    r0 = r9;
    r0 = ext_0821a7d0(r0, r1, r2, r3);
    goto L0821a9e6;
L0821aa38:
    r0 = r8;
    r0 = ext_0821a7d0(r0, r1, r2, r3);
    goto L0821a9f6;
L0821aa40:
    r2 = *(volatile uint32_t *)((_frame + 948));
    { uint64_t _s = (uint64_t)(r2) + (0x00000001u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r2) ^ _res) & ((0x00000001u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    *(volatile uint32_t *)((_frame + 948)) = (uint32_t)r2;
    goto L0821a8ba;
L0821aa48:
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0821aa4a:
    r1 = 0x0607DD2Du;
    r0 = 0x08339484u;
    r3 = r7;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
L0821aa56:
    r0 = r7 + 0x00000010u;
    r0 = r0 & 0xFFFFu;
    r0 = ext_0820e492(r0, r1, r2, r3);
    r4 = r0;
    if (r0 != 0) goto L0821aa86;
L0821aa64:
    r5 = 0x00000000u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821aa04;
L0821aa68:
    r7 = 0x00000006u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821aa4a;
L0821aa6c:
    r7 = 0x00000007u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821aa4a;
L0821aa70:
    r7 = 0x0000000Cu;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821aa4a;
L0821aa74:
    r0 = r5;
    r0 = ext_0820e4b2(r0, r1, r2, r3);
    r7 = r0;
    goto L0821aa4a;
L0821aa7e:
    r7 = 0x00000000u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0821aa4a;
L0821aa82:
    r7 = r5;
    goto L0821aa56;
L0821aa86:
    r3 = 0x1003u;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r3;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2)) = (uint8_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 4)) = r6;
    *(volatile uint32_t *)((uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4)) + 4) = r7;
    r2 = r7;
    r1 = r5;
    { uint64_t _s = (uint64_t)(r0) + (0x0000000Cu);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x0000000Cu) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_0820e4aa(r0, r1, r2, r3);
    r3 = 0x0000003Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 964)) = (uint8_t)r3;
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r4;
    *(volatile uint32_t *)((_frame + 972)) = (uint32_t)r3;
    r0 = ext_081fdb00(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000020u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000020u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821aace;
L0821aab2:
    r0 = (uint32_t)(uintptr_t)(_frame + 936) + 0x0000001Cu;
    r0 = ext_0820c974(r0, r1, r2, r3);
    r5 = r0;
L0821aaba:
    r0 = r4;
    r0 = ext_0820e486(r0, r1, r2, r3);
    r1 = 0x0607DD70u;
    r0 = 0x08339484u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L0821aa64;
L0821aace:
    r5 = 0x03FFFFF1u;
    goto L0821aaba;
L0821aad2:
    r0 = r6;
    r0 = ext_0821a7d0(r0, r1, r2, r3);
L0821aad8:
    r5 = r0;
    goto L0821aa04;
L0821aadc:
    _res = (r7 & 0x00000030u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821a89c;
L0821aae4:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0821a89c;
L0821aaec:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0821aad2;
L0821aaf2:
    r2 = r5;
    r1 = r6;
    r0 = r4;
    r0 = ext_0821a7f8(r0, r1, r2, r3);
    goto L0821aad8;
    return r0;
}
