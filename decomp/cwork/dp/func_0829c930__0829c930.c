/*
 * func_0829c930 — S865 CM4 image, flash 0x0829C930, 654 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0829c930  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, sb, sl, lr}
 *   0x0829c934  mov r8, r0
 *   0x0829c936  mov r6, r1
 *   0x0829c938  movs r2, #0x1a
 *   0x0829c93a  movs r1, #2
 *   0x0829c93c  movs r0, #0xff
 *   0x0829c93e  bl #0x829b5b2
 *   0x0829c942  mov.w sb, #0
 *   0x0829c946  mov r7, r0
 *   0x0829c948  cmp r0, #0
 *   0x0829c94a  beq #0x829ca00
 *   0x0829c94c  ldrh r3, [r0]
 *   0x0829c94e  ldr r5, [pc, #0x270]
 *   0x0829c950  mov.w sl, #1
 *   0x0829c954  movs r2, #3
 *   0x0829c956  strb.w sl, [r5, #0x6d8]
 *   0x0829c95a  adds r4, r0, r3
 *   0x0829c95c  strb r2, [r0, r3]
 *   0x0829c95e  cmp.w r8, #0
 *   0x0829c962  beq #0x829c96a
 *   0x0829c964  cmp.w r8, #0x81
 *   0x0829c968  bne #0x829ca1e
 *   0x0829c96a  movs r2, #0x10
 *   0x0829c96c  movs r1, #0
 *   0x0829c96e  adds r0, r4, #2
 *   0x0829c970  bl #0x82665c0
 *   0x0829c974  movs r2, #0
 *   0x0829c976  cmp.w r8, #0x81
 *   0x0829c97a  strb r2, [r4, #1]
 *   0x0829c97c  bne #0x829ca18
 *   0x0829c97e  ldrb.w r3, [r5, #0x6e8]
 *   0x0829c982  strb r3, [r4, #2]
 *   0x0829c984  ldrb.w r3, [r5, #0x6e1]
 *   0x0829c988  strb r3, [r4, #7]
 *   0x0829c98a  ldrb.w r3, [r5, #0x6df]
 *   0x0829c98e  strb r3, [r4, #6]
 *   0x0829c990  ldrb.w r3, [r5, #0x6ec]
 *   0x0829c994  strb r3, [r4, #0xa]
 *   0x0829c996  ldrb.w r1, [r5, #0x6ee]
 *   0x0829c99a  strb r1, [r4, #0xb]
 *   0x0829c99c  ldrb.w r1, [r5, #0x6ec]
 *   0x0829c9a0  cbz r1, #0x829c9a8
 *   0x0829c9a2  movs r1, #4
 *   0x0829c9a4  strb r1, [r4, #5]
 *   0x0829c9a6  strb r2, [r4, #8]
 *   0x0829c9a8  ldr.w r2, [r5, #0x6e4]
 *   0x0829c9ac  str.w r2, [r4, #0xe]
 *   0x0829c9b0  ldrb.w r2, [r5, #0x6ec]
 *   0x0829c9b4  subs r2, #2
 *   0x0829c9b6  cmp r2, #1
 *   0x0829c9b8  bhi #0x829c9da
 *   0x0829c9ba  ldrb.w r1, [r5, #0x6ed]
 *   0x0829c9be  strb r1, [r4, #8]
 *   0x0829c9c0  ldrb.w r2, [r5, #0x6ec]
 *   0x0829c9c4  cmp r2, #2
 *   0x0829c9c6  bne #0x829c9da
 *   0x0829c9c8  movs r2, #1
 *   0x0829c9ca  cmp r1, #3
 *   0x0829c9cc  bhi #0x829c9da
 *   0x0829c9ce  tbb [pc, r1]
 *   0x0829c9d6  strb r2, [r4, #5]
 *   0x0829c9d8  strb r2, [r4, #6]
 *   0x0829c9da  ldrb r2, [r4, #6]
 *   0x0829c9dc  str r2, [sp, #8]
 *   0x0829c9de  ldrb r2, [r4, #5]
 *   0x0829c9e0  str r2, [sp, #4]
 *   0x0829c9e2  ldrb r2, [r4, #8]
 *   0x0829c9e4  str r2, [sp]
 *   0x0829c9e6  ldr r1, [pc, #0x1dc]
 *   0x0829c9e8  movs r2, #4
 *   0x0829c9ea  movs r0, #0
 *   0x0829c9ec  bl #0x81fd344
 *   0x0829c9f0  movs r3, #0
 *   0x0829c9f2  strb r3, [r4, #3]
 *   0x0829c9f4  strb r3, [r4, #4]
 *   0x0829c9f6  mov r0, r7
 *   0x0829c9f8  movs r1, #0
 *   0x0829c9fa  bl #0x82d11a0
 *   0x0829c9fe  movs r0, #1
 *   0x0829ca00  add sp, #0x10
 *   0x0829ca02  pop.w {r4, r5, r6, r7, r8, sb, sl, pc}
 *   0x0829ca06  movs r1, #2
 *   0x0829ca08  strb r1, [r4, #5]
 *   0x0829ca0a  b #0x829c9d8
 *   0x0829ca0c  movs r2, #3
 *   0x0829ca0e  strb r2, [r4, #5]
 *   0x0829ca10  movs r2, #2
 *   0x0829ca12  b #0x829c9d8
 *   0x0829ca14  movs r2, #5
 *   0x0829ca16  b #0x829ca0e
 *   0x0829ca18  ldrb r3, [r6]
 *   0x0829ca1a  strb r3, [r4, #2]
 *   0x0829ca1c  b #0x829c9f0
 *   0x0829ca1e  cmp.w r8, #1
 *   0x0829ca22  bne #0x829ca44
 *   0x0829ca24  mov r1, sb
 *   0x0829ca26  movs r2, #0x10
 *   0x0829ca28  adds r0, r4, #2
 *   0x0829ca2a  bl #0x82665c0
 *   0x0829ca2e  strb.w sb, [r4, #1]
 *   0x0829ca32  ldrb r3, [r6]
 *   0x0829ca34  strb r3, [r4, #2]
 *   0x0829ca36  ldrb r3, [r6, #1]
 *   0x0829ca38  subs r1, r3, #2
 *   0x0829ca3a  rsbs r3, r1, #0
 *   0x0829ca3c  adcs r3, r1
 *   0x0829ca3e  strb r3, [r4, #3]
 *   0x0829ca40  ldrb r3, [r6, #2]
 *   0x0829ca42  b #0x829c9f4
 *   0x0829ca44  cmp.w r8, #2
 *   0x0829ca48  beq #0x829ca52
 *   0x0829ca4a  cmp.w r8, #0x80
 *   0x0829ca4e  bne.w #0x829cb70
 *   0x0829ca52  movs r2, #0x18
 *   0x0829ca54  movs r1, #0
 *   0x0829ca56  adds r0, r4, #2
 *   0x0829ca58  bl #0x82665c0
 *   0x0829ca5c  movs r3, #1
 *   0x0829ca5e  cmp.w r8, #0x80
 *   0x0829ca62  strb r3, [r4, #1]
 *   0x0829ca64  bne #0x829cb5a
 *   0x0829ca66  ldrb.w r3, [r5, #0x6e8]
 *   0x0829ca6a  strb r3, [r4, #2]
 *   0x0829ca6c  ldrb.w r3, [r5, #0x6e9]
 *   0x0829ca70  strb r3, [r4, #0xc]
 *   0x0829ca72  ldrh.w r3, [r5, #0x6dc]
 *   0x0829ca76  strh r3, [r4, #4]
 *   0x0829ca78  ldrb.w r3, [r5, #0x6de]
 *   0x0829ca7c  strb r3, [r4, #0x16]
 *   0x0829ca7e  ldrb.w r3, [r5, #0x6e0]
 *   0x0829ca82  strb r3, [r4, #0xa]
 *   0x0829ca84  ldrb.w r3, [r5, #0x6df]
 *   0x0829ca88  strb r3, [r4, #9]
 *   0x0829ca8a  ldrh.w r3, [r5, #0x6f0]
 *   0x0829ca8e  strh r3, [r4, #6]
 *   0x0829ca90  ldrh.w r3, [r5, #0x6ea]
 *   0x0829ca94  strh r3, [r4, #0x10]
 *   0x0829ca96  ldrb.w r3, [r5, #0x6ec]
 *   0x0829ca9a  strb r3, [r4, #0xd]
 *   0x0829ca9c  ldrb.w r3, [r5, #0x6ee]
 *   0x0829caa0  strb r3, [r4, #0xe]
 *   0x0829caa2  ldr.w r3, [r5, #0x6e4]
 *   0x0829caa6  str.w r3, [r4, #0x12]
 *   0x0829caaa  ldrb.w r3, [r5, #0x6ec]
 *   0x0829caae  cbz r3, #0x829cab4
 *   0x0829cab0  movs r3, #4
 *   0x0829cab2  strb r3, [r4, #8]
 *   0x0829cab4  ldrb.w r3, [r5, #0x6ec]
 *   0x0829cab8  subs r3, #2
 *   0x0829caba  cmp r3, #1
 *   0x0829cabc  bhi #0x829cb66
 *   0x0829cabe  ldrb.w r2, [r5, #0x6ed]
 *   0x0829cac2  strb r2, [r4, #0xb]
 *   0x0829cac4  ldrb.w r3, [r5, #0x6ec]
 *   0x0829cac8  cmp r3, #2
 *   0x0829caca  bne #0x829cade
 *   0x0829cacc  movs r3, #1
 *   0x0829cace  cmp r2, #3
 *   0x0829cad0  bhi #0x829cade
 *   0x0829cad2  tbb [pc, r2]
 *   0x0829cada  strb r3, [r4, #8]
 *   0x0829cadc  strb r3, [r4, #9]
 *   0x0829cade  mov r1, r4
 *   0x0829cae0  ldr.w ip, [r4, #2]
 *   0x0829cae4  ldr r0, [r1, #0x12]!
 *   0x0829cae8  ldr.w r6, [r4, #6]
 *   0x0829caec  ldr r1, [r1, #4]
 *   0x0829caee  ldr.w r3, [r4, #0xe]
 *   0x0829caf2  ldr.w r2, [r4, #0xa]
 *   0x0829caf6  mov r5, sp
 *   0x0829caf8  stm r5!, {r0, r1}
 *   0x0829cafa  mov r0, ip
 *   0x0829cafc  mov r1, r6
 *   0x0829cafe  bl #0x829c820
 *   0x0829cb02  movs r3, #1
 *   0x0829cb04  mov sb, r0
 *   0x0829cb06  movs r2, #0
 *   0x0829cb08  strb r2, [r4, #0x17]
 *   0x0829cb0a  strb r2, [r4, #0x18]
 *   0x0829cb0c  ldrh r2, [r4, #4]
 *   0x0829cb0e  cbnz r3, #0x829cb6a
 *   0x0829cb10  lsls r3, r2, #3
 *   0x0829cb12  addw r3, r3, #0x3b9
 *   0x0829cb16  movw r1, #0x271
 *   0x0829cb1a  sdiv r3, r3, r1
 *   0x0829cb1e  strb r3, [r4, #0x19]
 *   0x0829cb20  ldrb r3, [r4, #0x19]
 *   0x0829cb22  ldr r1, [pc, #0xa4]
 *   0x0829cb24  str r2, [sp]
 *   0x0829cb26  movs r0, #0
 *   0x0829cb28  movs r2, #2
 *   0x0829cb2a  bl #0x81fd344
 *   0x0829cb2e  ldrb r2, [r4, #9]
 *   0x0829cb30  ldrb r3, [r4, #0xd]
 *   0x0829cb32  str r2, [sp, #8]
 *   0x0829cb34  ldrb r2, [r4, #8]
 *   0x0829cb36  str r2, [sp, #4]
 *   0x0829cb38  ldrb r2, [r4, #0xb]
 *   0x0829cb3a  ldr r1, [pc, #0x90]
 *   0x0829cb3c  str r2, [sp]
 *   0x0829cb3e  movs r0, #0
 *   0x0829cb40  movs r2, #4
 *   0x0829cb42  bl #0x81fd344
 *   0x0829cb46  b #0x829c9f6
 *   0x0829cb48  movs r2, #2
 *   0x0829cb4a  strb r2, [r4, #8]
 *   0x0829cb4c  b #0x829cadc
 *   0x0829cb4e  movs r3, #3
 *   0x0829cb50  strb r3, [r4, #8]
 *   0x0829cb52  movs r3, #2
 *   0x0829cb54  b #0x829cadc
 *   0x0829cb56  movs r3, #5
 *   0x0829cb58  b #0x829cb50
 *   0x0829cb5a  ldrb r3, [r6]
 *   0x0829cb5c  strb r3, [r4, #2]
 *   0x0829cb5e  ldrb r3, [r6, #1]
 *   0x0829cb60  strh r3, [r4, #4]
 *   0x0829cb62  ldrb r3, [r6, #2]
 *   0x0829cb64  strb r3, [r4, #0x16]
 *   0x0829cb66  movs r3, #0
 *   0x0829cb68  b #0x829cb06
 *   0x0829cb6a  strb.w sb, [r4, #0x19]
 *   0x0829cb6e  b #0x829cb20
 *   0x0829cb70  cmp.w r8, #3
 *   0x0829cb74  bne.w #0x829c9f6
 *   0x0829cb78  movs r2, #0x18
 *   0x0829cb7a  mov r1, sb
 *   0x0829cb7c  adds r0, r4, #2
 *   0x0829cb7e  bl #0x82665c0
 *   0x0829cb82  strb.w sl, [r4, #1]
 *   0x0829cb86  ldrb r3, [r6]
 *   0x0829cb88  strb r3, [r4, #2]
 *   0x0829cb8a  ldrb r0, [r6, #1]
 *   0x0829cb8c  strh r0, [r4, #4]
 *   0x0829cb8e  ldrb r3, [r6, #2]
 *   0x0829cb90  strb r3, [r4, #0x16]
 *   0x0829cb92  ldrb r3, [r6, #3]
 *   0x0829cb94  strb.w sb, [r4, #0x18]
 *   0x0829cb98  subs r2, r3, #2
 *   0x0829cb9a  rsbs r3, r2, #0
 *   0x0829cb9c  adcs r3, r2
 *   0x0829cb9e  strb r3, [r4, #0x17]
 *   0x0829cba0  ldrb r1, [r6, #3]
 *   0x0829cba2  bl #0x829c8f0
 *   0x0829cba6  ldrb r2, [r4, #9]
 *   0x0829cba8  strb r0, [r4, #0x19]
 *   0x0829cbaa  ldrb r3, [r4, #0xd]
 *   0x0829cbac  str r2, [sp, #8]
 *   0x0829cbae  ldrb r2, [r4, #8]
 *   0x0829cbb0  str r2, [sp, #4]
 *   0x0829cbb2  ldrb r2, [r4, #0xb]
 *   0x0829cbb4  str r2, [sp]
 *   0x0829cbb6  ldr r1, [pc, #0x18]
 *   0x0829cbb8  movs r2, #4
 *   0x0829cbba  mov r0, sb
 *   0x0829cbbc  b #0x829cb42
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829b5b2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829c820(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829c8f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d11a0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_0829c930(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0829c930;
L0829c930:
    *(uint32_t *)(_frame + 976) = r0;
    *(uint32_t *)(_frame + 980) = r1;
    *(uint32_t *)(_frame + 984) = r2;
    *(uint32_t *)(_frame + 988) = r3;
    *(uint32_t *)(_frame + 992) = r4;
    *(uint32_t *)(_frame + 996) = r5;
    *(uint32_t *)(_frame + 1000) = r6;
    *(uint32_t *)(_frame + 1004) = r7;
    *(uint32_t *)(_frame + 1008) = r8;
    *(uint32_t *)(_frame + 1012) = r9;
    *(uint32_t *)(_frame + 1016) = r10;
    *(uint32_t *)(_frame + 1020) = lr_;
    r8 = r0;
    r6 = r1;
    r2 = 0x0000001Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x000000FFu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0829b5b2(r0, r1, r2, r3);
    r9 = 0x00000000u;
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829ca00;
L0829c94c:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r5 = 0x14242404u;
    r10 = 0x00000001u;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1752)) = (uint8_t)r10;
    { uint64_t _s = (uint64_t)(r0) + (r3);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + r3)) = (uint8_t)r2;
    { int64_t _d = (int64_t)(r8) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000000u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829c96a;
L0829c964:
    { int64_t _d = (int64_t)(r8) - (0x00000081u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000081u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829ca1e;
L0829c96a:
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r8) - (0x00000081u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000081u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r2;
    if (!fZ) goto L0829ca18;
L0829c97e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1768));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1761));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 7)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1759));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1772));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint8_t)r3;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1774));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11)) = (uint8_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1772));
    if (r1 == 0) goto L0829c9a8;
L0829c9a2:
    r1 = 0x00000004u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r1;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r2;
L0829c9a8:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1764));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1772));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000001u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0829c9da;
L0829c9ba:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1773));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r1;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1772));
    { int64_t _d = (int64_t)(r2) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000002u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829c9da;
L0829c9c8:
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r1) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000003u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0829c9da;
L0829c9ce:
    switch (r1) {
    case 0: goto L0829c9d6;
    case 1: goto L0829ca06;
    case 2: goto L0829ca0c;
    case 3: goto L0829ca14;
    default: return r0; }
L0829c9d6:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r2;
L0829c9d8:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint8_t)r2;
L0829c9da:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r1 = 0x060C328Eu;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
L0829c9f0:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
L0829c9f4:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint8_t)r3;
L0829c9f6:
    r0 = r7;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d11a0(r0, r1, r2, r3);
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829ca00:
    r4 = *(uint32_t *)(_frame + 992);
    r5 = *(uint32_t *)(_frame + 996);
    r6 = *(uint32_t *)(_frame + 1000);
    r7 = *(uint32_t *)(_frame + 1004);
    r8 = *(uint32_t *)(_frame + 1008);
    r9 = *(uint32_t *)(_frame + 1012);
    r10 = *(uint32_t *)(_frame + 1016);
    return r0;
L0829ca06:
    r1 = 0x00000002u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r1;
    goto L0829c9d8;
L0829ca0c:
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829ca0e:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 5)) = (uint8_t)r2;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829c9d8;
L0829ca14:
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829ca0e;
L0829ca18:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    goto L0829c9f0;
L0829ca1e:
    { int64_t _d = (int64_t)(r8) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000001u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829ca44;
L0829ca24:
    r1 = r9;
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082665c0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r9;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { int64_t _d = (int64_t)(0x00000000u) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((0x00000000u) ^ (r1)) & ((0x00000000u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { uint64_t _s = (uint64_t)(r3) + (r1) + fC;
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r3) ^ _res) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 3)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    goto L0829c9f4;
L0829ca44:
    { int64_t _d = (int64_t)(r8) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000002u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0829ca52;
L0829ca4a:
    { int64_t _d = (int64_t)(r8) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000080u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829cb70;
L0829ca52:
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082665c0(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r8) - (0x00000080u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000080u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r3;
    if (!fZ) goto L0829cb5a;
L0829ca66:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1768));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1769));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 12)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1756));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1758));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1760));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 10)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1759));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1776));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 6)) = (uint16_t)r3;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 1770));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1772));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1774));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 14)) = (uint8_t)r3;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 1764));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1772));
    if (r3 == 0) goto L0829cab4;
L0829cab0:
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
L0829cab4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1772));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0829cb66;
L0829cabe:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1773));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 1772));
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829cade;
L0829cacc:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    { int64_t _d = (int64_t)(r2) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000003u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L0829cade;
L0829cad2:
    switch (r2) {
    case 0: goto L0829cada;
    case 1: goto L0829cb48;
    case 2: goto L0829cb4e;
    case 3: goto L0829cb56;
    default: return r0; }
L0829cada:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
L0829cadc:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9)) = (uint8_t)r3;
L0829cade:
    r1 = r4;
    r12 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 2));
    _ea = (uintptr_t)(((uint8_t *)(uintptr_t)r1 + 18));
    r0 = *(volatile uint32_t *)(((uint8_t *)_ea));
    r1 = (uint32_t)_ea;
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 6));
    r1 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r1 + 4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 14));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    r5 = (uint32_t)(uintptr_t)(_frame + 976);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 0) = r0;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)r5 + 4) = r1;
    r5 += 8;
    r0 = r12;
    r1 = r6;
    r0 = ext_0829c820(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r9 = r0;
L0829cb06:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 23)) = (uint8_t)r2;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint8_t)r2;
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4));
    if (r3 != 0) goto L0829cb6a;
L0829cb10:
    r3 = sh_lsl(r2, 0x00000003u);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    r3 = r3 + 0x000003B9u;
    r1 = 0x0271u;
    r3 = (uint32_t)(r1 == 0 ? 0 : ((int32_t)r3 == (-2147483647 - 1) && (int32_t)r1 == -1) ? (-2147483647 - 1) : (int32_t)r3 / (int32_t)r1);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25)) = (uint8_t)r3;
L0829cb20:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25));
    r1 = 0x060C32ECu;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    r1 = 0x060C333Au;
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829cb42:
    r0 = ext_081fd344(r0, r1, r2, r3);
    goto L0829c9f6;
L0829cb48:
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r2;
    goto L0829cadc;
L0829cb4e:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0829cb50:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint8_t)r3;
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829cadc;
L0829cb56:
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829cb50;
L0829cb5a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint16_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint8_t)r3;
L0829cb66:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L0829cb06;
L0829cb6a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25)) = (uint8_t)r9;
    goto L0829cb20;
L0829cb70:
    { int64_t _d = (int64_t)(r8) - (0x00000003u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r8) ^ (0x00000003u)) & ((r8) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0829c9f6;
L0829cb78:
    r2 = 0x00000018u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r9;
    { uint64_t _s = (uint64_t)(r4) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r4) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_082665c0(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1)) = (uint8_t)r10;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 2)) = (uint8_t)r3;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 1));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 4)) = (uint16_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 22)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 24)) = (uint8_t)r9;
    { int64_t _d = (int64_t)(r3) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000002u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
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
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 23)) = (uint8_t)r3;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 3));
    r0 = ext_0829c8f0(r0, r1, r2, r3);
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 25)) = (uint8_t)r0;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 13));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    *(volatile uint32_t *)((_frame + 980)) = (uint32_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 11));
    *(volatile uint32_t *)((_frame + 976)) = (uint32_t)r2;
    r1 = 0x060C3398u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r9;
    goto L0829cb42;
    return r0;
}
