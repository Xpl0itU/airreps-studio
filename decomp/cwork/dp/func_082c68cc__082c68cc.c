/*
 * func_082c68cc — S865 CM4 image, flash 0x082C68CC, 562 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082c68cc  push.w {r0, r1, r2, r3, r4, r5, r6, r7, r8, lr}
 *   0x082c68d0  ldr r6, [pc, #0x22c]
 *   0x082c68d2  ldr r5, [r6]
 *   0x082c68d4  mov r4, r0
 *   0x082c68d6  mov r1, r0
 *   0x082c68d8  ldrb r0, [r5, #4]
 *   0x082c68da  bl #0x82d2d38
 *   0x082c68de  cbnz r0, #0x82c68e4
 *   0x082c68e0  movs r0, #1
 *   0x082c68e2  b #0x82c6950
 *   0x082c68e4  ldrb r3, [r4]
 *   0x082c68e6  ldr r1, [pc, #0x21c]
 *   0x082c68e8  movs r2, #1
 *   0x082c68ea  movs r0, #0
 *   0x082c68ec  bl #0x81fd344
 *   0x082c68f0  ldrb r3, [r4]
 *   0x082c68f2  cmp r3, #5
 *   0x082c68f4  bhi.w #0x82c6af0
 *   0x082c68f8  tbh [pc, r3, lsl #1]
 *   0x082c6908  ldrb r1, [r4, #1]
 *   0x082c690a  ldr r0, [r6]
 *   0x082c690c  movs r3, #1
 *   0x082c690e  movs r2, #0x19
 *   0x082c6910  orr r1, r1, #0xfe
 *   0x082c6914  add.w r0, r0, #0x334
 *   0x082c6918  bl #0x82d261e
 *   0x082c691c  mov r3, r0
 *   0x082c691e  cmp r0, #0
 *   0x082c6920  beq #0x82c68e0
 *   0x082c6922  ldrh r2, [r0]
 *   0x082c6924  add r3, r2
 *   0x082c6926  ldrb r2, [r3, #2]
 *   0x082c6928  strb.w r2, [r5, #0x1cf]
 *   0x082c692c  ldrb r2, [r3, #3]
 *   0x082c692e  strb.w r2, [r5, #0x1d0]
 *   0x082c6932  ldrb r3, [r3, #4]
 *   0x082c6934  strb.w r3, [r5, #0x1d1]
 *   0x082c6938  bl #0x8309150
 *   0x082c693c  ldr r3, [pc, #0x1c8]
 *   0x082c693e  ldrb r3, [r3, #8]
 *   0x082c6940  lsls r3, r3, #0x1f
 *   0x082c6942  bpl #0x82c6956
 *   0x082c6944  movs r0, #9
 *   0x082c6946  bl #0x82abd62
 *   0x082c694a  strh r0, [r4, #8]
 *   0x082c694c  movs r0, #1
 *   0x082c694e  strb r0, [r4]
 *   0x082c6950  add sp, #0x10
 *   0x082c6952  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082c6956  movs r0, #5
 *   0x082c6958  bl #0x82cf654
 *   0x082c695c  movs r3, #5
 *   0x082c695e  strh r0, [r4, #8]
 *   0x082c6960  strb r3, [r4]
 *   0x082c6962  b #0x82c68e0
 *   0x082c6964  ldr r2, [r4, #0xc]
 *   0x082c6966  movs r1, #0x32
 *   0x082c6968  movs r0, #9
 *   0x082c696a  bl #0x82abd52
 *   0x082c696e  ldr r6, [r4, #0xc]
 *   0x082c6970  ldrh r3, [r6]
 *   0x082c6972  movs r2, #6
 *   0x082c6974  add r6, r3
 *   0x082c6976  adds r1, r5, r2
 *   0x082c6978  adds r0, r6, #2
 *   0x082c697a  bl #0x8309de0
 *   0x082c697e  ldrb.w r3, [r5, #0x1cf]
 *   0x082c6982  strb r3, [r6, #8]
 *   0x082c6984  ldrb.w r3, [r5, #0x1d0]
 *   0x082c6988  strb r3, [r6, #9]
 *   0x082c698a  ldrb.w r3, [r5, #0x1d1]
 *   0x082c698e  strb r3, [r6, #0xa]
 *   0x082c6990  mov r0, r4
 *   0x082c6992  bl #0x82d2e18
 *   0x082c6996  bl #0x82abc2c
 *   0x082c699a  movs r0, #5
 *   0x082c699c  bl #0x82cf654
 *   0x082c69a0  movs r3, #2
 *   0x082c69a2  strh r0, [r4, #8]
 *   0x082c69a4  b #0x82c6960
 *   0x082c69a6  ldr r2, [r4, #0xc]
 *   0x082c69a8  movs r1, #0x31
 *   0x082c69aa  movs r0, #6
 *   0x082c69ac  bl #0x82abd52
 *   0x082c69b0  ldr r0, [r4, #0xc]
 *   0x082c69b2  ldrh r3, [r0]
 *   0x082c69b4  movs r2, #6
 *   0x082c69b6  add r0, r3
 *   0x082c69b8  adds r1, r5, r2
 *   0x082c69ba  adds r0, #2
 *   0x082c69bc  bl #0x8309de0
 *   0x082c69c0  mov r0, r4
 *   0x082c69c2  bl #0x82d2e18
 *   0x082c69c6  bl #0x82abc2c
 *   0x082c69ca  movs r0, #5
 *   0x082c69cc  bl #0x82cf654
 *   0x082c69d0  movs r0, #5
 *   0x082c69d2  bl #0x82cf654
 *   0x082c69d6  movs r0, #5
 *   0x082c69d8  bl #0x82cf654
 *   0x082c69dc  movs r3, #3
 *   0x082c69de  strh r0, [r4, #8]
 *   0x082c69e0  strb r3, [r4]
 *   0x082c69e2  movs r0, #0
 *   0x082c69e4  b #0x82c6950
 *   0x082c69e6  ldr r0, [r6]
 *   0x082c69e8  movw r1, #0x42b
 *   0x082c69ec  add.w r0, r0, #0x334
 *   0x082c69f0  bl #0x82d2ac4
 *   0x082c69f4  mov r8, r0
 *   0x082c69f6  cbz r0, #0x82c6a30
 *   0x082c69f8  ldr r3, [r4, #0xc]
 *   0x082c69fa  ldrb r0, [r5, #4]
 *   0x082c69fc  movs r2, #5
 *   0x082c69fe  movs r1, #0
 *   0x082c6a00  bl #0x82cf614
 *   0x082c6a04  ldrb r1, [r4, #1]
 *   0x082c6a06  str r1, [sp, #4]
 *   0x082c6a08  mov r0, r4
 *   0x082c6a0a  bl #0x82d2e18
 *   0x082c6a0e  ldr r1, [sp, #4]
 *   0x082c6a10  mov r2, r0
 *   0x082c6a12  add.w r0, r5, #0xcc
 *   0x082c6a16  bl #0x82c3f60
 *   0x082c6a1a  ldrb.w r3, [r5, #0x1d2]
 *   0x082c6a1e  orr r3, r3, #4
 *   0x082c6a22  strb.w r3, [r5, #0x1d2]
 *   0x082c6a26  mov r0, r8
 *   0x082c6a28  bl #0x8309150
 *   0x082c6a2c  movs r0, #2
 *   0x082c6a2e  b #0x82c6950
 *   0x082c6a30  ldr r0, [r6]
 *   0x082c6a32  movw r1, #0x434
 *   0x082c6a36  add.w r0, r0, #0x334
 *   0x082c6a3a  bl #0x82d2ac4
 *   0x082c6a3e  mov r7, r0
 *   0x082c6a40  cmp r0, #0
 *   0x082c6a42  beq #0x82c69e2
 *   0x082c6a44  ldrh r3, [r0]
 *   0x082c6a46  ldrb.w r2, [r5, #0x1d2]
 *   0x082c6a4a  add r3, r0
 *   0x082c6a4c  bfi r2, r8, #2, #1
 *   0x082c6a50  strb.w r2, [r5, #0x1d2]
 *   0x082c6a54  ldrb r3, [r3, #9]
 *   0x082c6a56  strb.w r3, [r5, #0xcf]
 *   0x082c6a5a  ldrb r2, [r4, #1]
 *   0x082c6a5c  strb.w r2, [sp, #0xc]
 *   0x082c6a60  movs r2, #0x7f
 *   0x082c6a62  strb.w r2, [sp, #0xd]
 *   0x082c6a66  ldr r0, [r6]
 *   0x082c6a68  strb.w r3, [sp, #0xf]
 *   0x082c6a6c  movs r2, #0x19
 *   0x082c6a6e  strb.w r2, [sp, #0xe]
 *   0x082c6a72  ldr r3, [r4, #0xc]
 *   0x082c6a74  ldrb r0, [r0, #4]
 *   0x082c6a76  movs r2, #5
 *   0x082c6a78  mov r1, r8
 *   0x082c6a7a  bl #0x82cf614
 *   0x082c6a7e  mov r0, r4
 *   0x082c6a80  bl #0x82d2e18
 *   0x082c6a84  mov r1, r0
 *   0x082c6a86  add r0, sp, #0xc
 *   0x082c6a88  bl #0x82bb66a
 *   0x082c6a8c  mov r0, r7
 *   0x082c6a8e  b #0x82c6a28
 *   0x082c6a90  ldrb r1, [r4, #1]
 *   0x082c6a92  ldr r0, [r6]
 *   0x082c6a94  movs r3, #4
 *   0x082c6a96  movs r2, #0x1a
 *   0x082c6a98  orr r1, r1, #0xfe
 *   0x082c6a9c  add.w r0, r0, #0x334
 *   0x082c6aa0  bl #0x82d261e
 *   0x082c6aa4  cmp r0, #0
 *   0x082c6aa6  bne #0x82c6a28
 *   0x082c6aa8  ldr r0, [r6]
 *   0x082c6aaa  ldrb r1, [r4, #1]
 *   0x082c6aac  movs r3, #4
 *   0x082c6aae  movs r2, #0x19
 *   0x082c6ab0  add.w r0, r0, #0x334
 *   0x082c6ab4  bl #0x82d26d0
 *   0x082c6ab8  cmp r0, #0
 *   0x082c6aba  bne #0x82c6a28
 *   0x082c6abc  b #0x82c69e2
 *   0x082c6abe  ldrb r3, [r4, #1]
 *   0x082c6ac0  strb.w r3, [sp, #0xc]
 *   0x082c6ac4  movs r3, #0x7f
 *   0x082c6ac6  strb.w r3, [sp, #0xd]
 *   0x082c6aca  ldr r0, [r6]
 *   0x082c6acc  movw r3, #0x3719
 *   0x082c6ad0  strh.w r3, [sp, #0xe]
 *   0x082c6ad4  movs r2, #5
 *   0x082c6ad6  ldr r3, [r4, #0xc]
 *   0x082c6ad8  ldrb r0, [r0, #4]
 *   0x082c6ada  movs r1, #0
 *   0x082c6adc  bl #0x82cf614
 *   0x082c6ae0  mov r0, r4
 *   0x082c6ae2  bl #0x82d2e18
 *   0x082c6ae6  mov r1, r0
 *   0x082c6ae8  add r0, sp, #0xc
 *   0x082c6aea  bl #0x82bb66a
 *   0x082c6aee  b #0x82c6a2c
 *   0x082c6af0  ldr r1, [pc, #0x18]
 *   0x082c6af2  ldr r0, [pc, #0x1c]
 *   0x082c6af4  movw r2, #0x1b1c
 *   0x082c6af8  bl #0x8267dd4
 *   0x082c6afc  b #0x82c69e2
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd52(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd62(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082bb66a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082c3f60(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf614(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082cf654(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d261e(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d26d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2ac4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2d38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2e18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309150(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);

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
uint32_t func_082c68cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c68cc;
L082c68cc:
    *(uint32_t *)(_frame + 984) = r0;
    *(uint32_t *)(_frame + 988) = r1;
    *(uint32_t *)(_frame + 992) = r2;
    *(uint32_t *)(_frame + 996) = r3;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = 0x14242DCCu;
    r5 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r4 = r0;
    r1 = r0;
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r0 = ext_082d2d38(r0, r1, r2, r3);
    if (r0 != 0) goto L082c68e4;
L082c68e0:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c6950;
L082c68e4:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    r1 = 0x060C8807u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fd344(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082c6af0;
L082c68f8:
    switch (r3) {
    case 0: goto L082c6908;
    case 1: goto L082c6964;
    case 2: goto L082c69a6;
    case 3: goto L082c69e6;
    case 4: goto L082c6a90;
    case 5: goto L082c6abe;
    default: return r0; }
L082c6908:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000019u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x000000FEu);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d261e(r0, r1, r2, r3);
    r3 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c68e0;
L082c6922:
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r3 = r3 + r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 2));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 463)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 464)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 4));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 465)) = (uint8_t)r3;
    r0 = ext_08309150(r0, r1, r2, r3);
    r3 = 0x142423D0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 8));
    r3 = sh_lsl(r3, 0x0000001Fu);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082c6956;
L082c6944:
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd62(r0, r1, r2, r3);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r0;
L082c6950:
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c6956:
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
L082c6960:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
    goto L082c68e0;
L082c6964:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r1 = 0x00000032u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000009u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd52(r0, r1, r2, r3);
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = r6 + r3;
    { uint64_t _s = (uint64_t)(r5) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r6) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 463));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 464));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 9)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 465));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 10)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    goto L082c6960;
L082c69a6:
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r1 = 0x00000031u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000006u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd52(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + r3;
    { uint64_t _s = (uint64_t)(r5) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r5) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    { uint64_t _s = (uint64_t)(r0) + (0x00000002u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000002u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf654(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint16_t)r0;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4)) = (uint8_t)r3;
L082c69e2:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c6950;
L082c69e6:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x042Bu;
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r8 = r0;
    if (r0 == 0) goto L082c6a30;
L082c69f8:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf614(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r1;
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = *(volatile uint32_t *)((_frame + 988));
    r2 = r0;
    r0 = r5 + 0x000000CCu;
    r0 = ext_082c3f60(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 466));
    r3 = (r3 | 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 466)) = (uint8_t)r3;
    r0 = r8;
L082c6a28:
    r0 = ext_08309150(r0, r1, r2, r3);
L082c6a2c:
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c6950;
L082c6a30:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = 0x0434u;
    r0 = r0 + 0x00000334u;
    r0 = ext_082d2ac4(r0, r1, r2, r3);
    r7 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c69e2;
L082c6a44:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 466));
    r3 = r3 + r0;
    r2 = (r2 & ~0x00000004u) | ((r8 << 2) & 0x00000004u);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 466)) = (uint8_t)r2;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 9));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 207)) = (uint8_t)r3;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r2;
    r2 = 0x0000007Fu;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 997)) = (uint8_t)r2;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    *(volatile uint8_t *)((_frame + 999)) = (uint8_t)r3;
    r2 = 0x00000019u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 998)) = (uint8_t)r2;
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r8;
    r0 = ext_082cf614(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    r0 = ext_082bb66a(r0, r1, r2, r3);
    r0 = r7;
    goto L082c6a28;
L082c6a90:
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x0000001Au;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (r1 | 0x000000FEu);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d261e(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c6a28;
L082c6aa8:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000019u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r0 + 0x00000334u;
    r0 = ext_082d26d0(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c6a28;
L082c6abc:
    goto L082c69e2;
L082c6abe:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1));
    *(volatile uint8_t *)((_frame + 996)) = (uint8_t)r3;
    r3 = 0x0000007Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)((_frame + 997)) = (uint8_t)r3;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6));
    r3 = 0x3719u;
    *(volatile uint16_t *)((_frame + 998)) = (uint16_t)r3;
    r2 = 0x00000005u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082cf614(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082d2e18(r0, r1, r2, r3);
    r1 = r0;
    r0 = (uint32_t)(uintptr_t)(_frame + 984) + 0x0000000Cu;
    r0 = ext_082bb66a(r0, r1, r2, r3);
    goto L082c6a2c;
L082c6af0:
    r1 = 0x0832FF87u;
    r0 = 0x0832E881u;
    r2 = 0x1B1Cu;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082c69e2;
    return r0;
}
