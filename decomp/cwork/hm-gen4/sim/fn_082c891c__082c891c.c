/*
 * fn_082c891c — S865 CM4 image, flash 0x082C891C, 452 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x082c891c  push {r0, r1, r2, r4, r5, r6, r7, lr}
 *   0x082c891e  mov r5, r0
 *   0x082c8920  ldr r7, [pc, #0x1bc]
 *   0x082c8922  ldrb r3, [r0]
 *   0x082c8924  ldr r1, [pc, #0x1bc]
 *   0x082c8926  ldr r4, [r7]
 *   0x082c8928  movs r2, #1
 *   0x082c892a  movs r0, #0
 *   0x082c892c  bl #0x81fd344
 *   0x082c8930  ldrb r3, [r5]
 *   0x082c8932  add.w r6, r4, #0x2e8
 *   0x082c8936  cmp r3, #8
 *   0x082c8938  bhi.w #0x82c8ab8
 *   0x082c893c  tbb [pc, r3]
 *   0x082c894a  ldrb r3, [r4, #5]
 *   0x082c894c  clz r3, r3
 *   0x082c8950  lsrs r3, r3, #5
 *   0x082c8952  str r3, [sp]
 *   0x082c8954  movs r2, #0
 *   0x082c8956  movs r3, #0x43
 *   0x082c8958  mov r1, r5
 *   0x082c895a  mov r0, r6
 *   0x082c895c  bl #0x82d31c8
 *   0x082c8960  movs r3, #1
 *   0x082c8962  strb r3, [r5]
 *   0x082c8964  mov r0, r3
 *   0x082c8966  add sp, #0xc
 *   0x082c8968  pop {r4, r5, r6, r7, pc}
 *   0x082c896a  ldr r1, [r7]
 *   0x082c896c  movs r0, #0x1f
 *   0x082c896e  add.w r1, r1, #0x2b0
 *   0x082c8972  bl #0x82d2fdc
 *   0x082c8976  cbz r0, #0x82c8996
 *   0x082c8978  movs r3, #0
 *   0x082c897a  movs r2, #2
 *   0x082c897c  movs r1, #0x1f
 *   0x082c897e  mov r0, r5
 *   0x082c8980  bl #0x82d3134
 *   0x082c8984  movs r3, #1
 *   0x082c8986  ldr r1, [pc, #0x160]
 *   0x082c8988  strb r3, [r5]
 *   0x082c898a  mov r2, r3
 *   0x082c898c  movs r0, #0
 *   0x082c898e  bl #0x81fd344
 *   0x082c8992  movs r3, #3
 *   0x082c8994  b #0x82c8964
 *   0x082c8996  ldrb r3, [r4, #5]
 *   0x082c8998  clz r3, r3
 *   0x082c899c  lsrs r3, r3, #5
 *   0x082c899e  str r3, [sp]
 *   0x082c89a0  movs r2, #1
 *   0x082c89a2  movs r3, #0x33
 *   0x082c89a4  mov r1, r5
 *   0x082c89a6  mov r0, r6
 *   0x082c89a8  bl #0x82d31c8
 *   0x082c89ac  ldrb r3, [r4, #5]
 *   0x082c89ae  cmp r3, #1
 *   0x082c89b0  bne #0x82c89b8
 *   0x082c89b2  movs r2, #2
 *   0x082c89b4  strb r2, [r5]
 *   0x082c89b6  b #0x82c8964
 *   0x082c89b8  movs r3, #3
 *   0x082c89ba  strb r3, [r5]
 *   0x082c89bc  movs r3, #1
 *   0x082c89be  b #0x82c8964
 *   0x082c89c0  movs r2, #0
 *   0x082c89c2  movs r3, #2
 *   0x082c89c4  str r2, [sp]
 *   0x082c89c6  movs r1, #0x10
 *   0x082c89c8  mov r0, r5
 *   0x082c89ca  bl #0x82d3114
 *   0x082c89ce  movs r3, #3
 *   0x082c89d0  b #0x82c8962
 *   0x082c89d2  ldrb r2, [r4, #5]
 *   0x082c89d4  clz r3, r2
 *   0x082c89d8  lsrs r3, r3, #5
 *   0x082c89da  cmp r2, #1
 *   0x082c89dc  str r3, [sp]
 *   0x082c89de  itet ne
 *   0x082c89e0  movs r2, #0
 *   0x082c89e2  movs r3, #0x34
 *   0x082c89e4  movs r3, #0x10
 *   0x082c89e6  mov r1, r5
 *   0x082c89e8  mov r0, r6
 *   0x082c89ea  bl #0x82d31c8
 *   0x082c89ee  movs r3, #4
 *   0x082c89f0  b #0x82c89ba
 *   0x082c89f2  ldrb r3, [r4, #5]
 *   0x082c89f4  ldrb.w r4, [r4, #0x1d4]
 *   0x082c89f8  cmp r4, #1
 *   0x082c89fa  bne #0x82c8aa0
 *   0x082c89fc  cmp r3, #1
 *   0x082c89fe  bne #0x82c8a14
 *   0x082c8a00  movs r2, #0
 *   0x082c8a02  movs r3, #2
 *   0x082c8a04  str r2, [sp]
 *   0x082c8a06  movs r1, #0x11
 *   0x082c8a08  mov r0, r5
 *   0x082c8a0a  bl #0x82d3114
 *   0x082c8a0e  movs r3, #5
 *   0x082c8a10  strb r3, [r5]
 *   0x082c8a12  b #0x82c8992
 *   0x082c8a14  clz r3, r3
 *   0x082c8a18  lsrs r3, r3, #5
 *   0x082c8a1a  str r3, [sp]
 *   0x082c8a1c  movs r2, #0
 *   0x082c8a1e  movs r3, #0x11
 *   0x082c8a20  mov r1, r5
 *   0x082c8a22  mov r0, r6
 *   0x082c8a24  bl #0x82d31c8
 *   0x082c8a28  movs r3, #6
 *   0x082c8a2a  b #0x82c89ba
 *   0x082c8a2c  ldrb r3, [r4, #5]
 *   0x082c8a2e  clz r3, r3
 *   0x082c8a32  lsrs r3, r3, #5
 *   0x082c8a34  str r3, [sp]
 *   0x082c8a36  movs r2, #1
 *   0x082c8a38  movs r3, #0x35
 *   0x082c8a3a  mov r1, r5
 *   0x082c8a3c  mov r0, r6
 *   0x082c8a3e  bl #0x82d31c8
 *   0x082c8a42  ldrb r3, [r4, #0xd]
 *   0x082c8a44  cmp r3, #1
 *   0x082c8a46  bne #0x82c8a4c
 *   0x082c8a48  movs r2, #6
 *   0x082c8a4a  b #0x82c89b4
 *   0x082c8a4c  movs r3, #7
 *   0x082c8a4e  b #0x82c89ba
 *   0x082c8a50  movs r1, #8
 *   0x082c8a52  movs r0, #4
 *   0x082c8a54  bl #0x82abd14
 *   0x082c8a58  cmp r0, #0
 *   0x082c8a5a  beq #0x82c8adc
 *   0x082c8a5c  ldr r1, [r7]
 *   0x082c8a5e  ldrh r3, [r0]
 *   0x082c8a60  ldrb.w r2, [r1, #0x264]
 *   0x082c8a64  orr r2, r2, #2
 *   0x082c8a68  strb.w r2, [r1, #0x264]
 *   0x082c8a6c  ldrb.w r2, [r4, #0x1d4]
 *   0x082c8a70  add r3, r0
 *   0x082c8a72  cmp r2, #1
 *   0x082c8a74  ite ne
 *   0x082c8a76  ldrb.w r2, [r4, #0x1e8]
 *   0x082c8a7a  movs r2, #0
 *   0x082c8a7c  strb r2, [r3, #2]
 *   0x082c8a7e  ldr r2, [r7]
 *   0x082c8a80  ldr.w r2, [r2, #0x2a8]
 *   0x082c8a84  ldrh r2, [r2]
 *   0x082c8a86  strh.w r2, [r3, #3]
 *   0x082c8a8a  ldrb.w r2, [r4, #0x228]
 *   0x082c8a8e  ldr r1, [r7]
 *   0x082c8a90  cmp r2, #1
 *   0x082c8a92  ite eq
 *   0x082c8a94  movs r2, #2
 *   0x082c8a96  movs r2, #1
 *   0x082c8a98  strb r2, [r3, #5]
 *   0x082c8a9a  bl #0x82bba60
 *   0x082c8a9e  ldrb r3, [r4, #5]
 *   0x082c8aa0  clz r3, r3
 *   0x082c8aa4  lsrs r3, r3, #5
 *   0x082c8aa6  str r3, [sp]
 *   0x082c8aa8  movs r2, #0
 *   0x082c8aaa  movs r3, #0x44
 *   0x082c8aac  mov r1, r5
 *   0x082c8aae  mov r0, r6
 *   0x082c8ab0  bl #0x82d31c8
 *   0x082c8ab4  movs r3, #8
 *   0x082c8ab6  b #0x82c89ba
 *   0x082c8ab8  ldr r1, [pc, #0x30]
 *   0x082c8aba  ldr r0, [pc, #0x34]
 *   0x082c8abc  movw r2, #0x25d5
 *   0x082c8ac0  bl #0x8267dd4
 *   0x082c8ac4  b #0x82c89bc
 *   0x082c8ac6  ldrb r4, [r4, #5]
 *   0x082c8ac8  cbnz r4, #0x82c8ad8
 *   0x082c8aca  ldr r0, [r7]
 *   0x082c8acc  movs r2, #0xe
 *   0x082c8ace  movs r1, #2
 *   0x082c8ad0  add.w r0, r0, #0x324
 *   0x082c8ad4  bl #0x82cc2b8
 *   0x082c8ad8  movs r3, #0
 *   0x082c8ada  b #0x82c8964
 *   0x082c8adc  movs r3, #2
 *   0x082c8ade  b #0x82c8964
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bba60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cc2b8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2fdc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d3114(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d3134(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t fn_082c891c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c891c;
L082c891c:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r7 = 0x14242DCCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x060C8E59u;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5));
    r6 = r4 + 0x000002E8u;
    { int64_t _d = (int64_t)(r3) - (0x00000008u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000008u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082c8ab8;
L082c893c:
    switch (r3) {
    case 0: goto L082c894a;
    case 1: goto L082c896a;
    case 2: goto L082c89c0;
    case 3: goto L082c89d2;
    case 4: goto L082c89f2;
    case 5: goto L082c8a2c;
    case 6: goto L082c8a50;
    case 7: goto L082c8a9e;
    case 8: goto L082c8ac6;
    default: return r0; }
L082c894a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000043u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c8962:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L082c8964:
    r0 = r3;
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c896a:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r0 = 0x0000001Fu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r1 + 0x000002B0u;
    r0 = ext_082d2fdc(r0, r1, r2, r3);
    if (r0 == 0) goto L082c8996;
L082c8978:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0000001Fu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_082d3134(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x060C8E9Fu;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r2 = r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L082c8992:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c8964;
L082c8996:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000033u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c89b8;
L082c89b2:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c89b4:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r2;
    goto L082c8964;
L082c89b8:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c89ba:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L082c89bc:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c8964;
L082c89c0:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = 0x00000010u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_082d3114(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c8962;
L082c89d2:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = r2 ? (uint32_t)__builtin_clz(r2) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    /* itet: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = 0x00000000u;
    }
    if (fZ) {
        r3 = 0x00000034u;
    }
    if (!fZ) {
        r3 = 0x00000010u;
    }
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c89ba;
L082c89f2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 468));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c8aa0;
L082c89fc:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c8a14;
L082c8a00:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = 0x00000011u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_082d3114(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082c8992;
L082c8a14:
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000006u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c89ba;
L082c8a2c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000035u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c8a4c;
L082c8a48:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c89b4;
L082c8a4c:
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c89ba;
L082c8a50:
    r1 = 0x00000008u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000004u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c8adc;
L082c8a5c:
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 612));
    r2 = (r2 | 0x00000002u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r1 + 612)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 468));
    r3 = r3 + r0;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 488));
    }
    if (fZ) {
        r2 = 0x00000000u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2)) = (uint8_t)r2;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 680));
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r2));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3 + 3)) = (uint16_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 552));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (fZ) {
        r2 = 0x00000002u;
    }
    if (!fZ) {
        r2 = 0x00000001u;
    }
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5)) = (uint8_t)r2;
    r0 = ext_082bba60(r0, r1, r2, r3);
L082c8a9e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
L082c8aa0:
    r3 = r3 ? (uint32_t)__builtin_clz(r3) : 32u;
    r3 = sh_lsr(r3, 0x00000005u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000044u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r6;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c89ba;
L082c8ab8:
    r1 = 0x0832FF87u;
    r0 = 0x0832E881u;
    r2 = 0x25D5u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082c89bc;
L082c8ac6:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    if (r4 != 0) goto L082c8ad8;
L082c8aca:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = 0x0000000Eu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000324u;
    r0 = ext_082cc2b8(r0, r1, r2, r3);
L082c8ad8:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c8964;
L082c8adc:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c8964;
    return r0;
}
