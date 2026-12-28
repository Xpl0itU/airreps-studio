/*
 * func_082c5dec — S865 CM4 image, flash 0x082C5DEC, 528 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x082c5dec  push.w {r0, r1, r4, r5, r6, r7, r8, lr}
 *   0x082c5df0  ldr r4, [pc, #0x208]
 *   0x082c5df2  ldrb r3, [r0]
 *   0x082c5df4  ldr r6, [r4]
 *   0x082c5df6  mov r5, r0
 *   0x082c5df8  add.w r7, r6, #0x2e8
 *   0x082c5dfc  cmp r3, #0xe
 *   0x082c5dfe  bhi.w #0x82c5fee
 *   0x082c5e02  tbh [pc, r3, lsl #1]
 *   0x082c5e24  movs r3, #3
 *   0x082c5e26  strb.w r3, [r6, #0xd0]
 *   0x082c5e2a  ldrb r3, [r6, #5]
 *   0x082c5e2c  str r3, [sp]
 *   0x082c5e2e  mov r1, r0
 *   0x082c5e30  movs r3, #9
 *   0x082c5e32  movs r2, #0
 *   0x082c5e34  mov r0, r7
 *   0x082c5e36  bl #0x82d31c8
 *   0x082c5e3a  movs r3, #1
 *   0x082c5e3c  strb r3, [r5]
 *   0x082c5e3e  b #0x82c5e7a
 *   0x082c5e40  ldrb.w r4, [r6, #0x228]
 *   0x082c5e44  ldrb r3, [r6, #5]
 *   0x082c5e46  cmp r4, #1
 *   0x082c5e48  bne #0x82c5e62
 *   0x082c5e4a  movs r2, #6
 *   0x082c5e4c  strb.w r2, [r6, #0xd1]
 *   0x082c5e50  str r3, [sp]
 *   0x082c5e52  movs r2, #0
 *   0x082c5e54  movs r3, #0x50
 *   0x082c5e56  mov r1, r5
 *   0x082c5e58  mov r0, r7
 *   0x082c5e5a  bl #0x82d31c8
 *   0x082c5e5e  movs r3, #4
 *   0x082c5e60  b #0x82c5e76
 *   0x082c5e62  movs r2, #0
 *   0x082c5e64  strb.w r2, [r6, #0xd1]
 *   0x082c5e68  mov r1, r0
 *   0x082c5e6a  str r3, [sp]
 *   0x082c5e6c  mov r0, r7
 *   0x082c5e6e  movs r3, #7
 *   0x082c5e70  bl #0x82d31c8
 *   0x082c5e74  movs r3, #2
 *   0x082c5e76  strb r3, [r5]
 *   0x082c5e78  movs r3, #1
 *   0x082c5e7a  mov r0, r3
 *   0x082c5e7c  add sp, #8
 *   0x082c5e7e  pop.w {r4, r5, r6, r7, r8, pc}
 *   0x082c5e82  movs r2, #0
 *   0x082c5e84  movs r3, #2
 *   0x082c5e86  str r2, [sp]
 *   0x082c5e88  movs r1, #0xb
 *   0x082c5e8a  bl #0x82d3114
 *   0x082c5e8e  movs r3, #3
 *   0x082c5e90  b #0x82c5e3c
 *   0x082c5e92  ldrb r3, [r6, #5]
 *   0x082c5e94  str r3, [sp]
 *   0x082c5e96  movs r2, #1
 *   0x082c5e98  movs r3, #0x2e
 *   0x082c5e9a  b #0x82c5e56
 *   0x082c5e9c  ldrb.w r3, [r6, #0xce]
 *   0x082c5ea0  cbnz r3, #0x82c5f0e
 *   0x082c5ea2  movs r1, #0x18
 *   0x082c5ea4  movs r0, #0x17
 *   0x082c5ea6  bl #0x82abd14
 *   0x082c5eaa  mov r4, r0
 *   0x082c5eac  cbz r0, #0x82c5edc
 *   0x082c5eae  ldrh.w r8, [r0]
 *   0x082c5eb2  movs r2, #6
 *   0x082c5eb4  add r8, r0
 *   0x082c5eb6  adds r1, r6, r2
 *   0x082c5eb8  add.w r0, r8, #2
 *   0x082c5ebc  bl #0x8309de0
 *   0x082c5ec0  movs r2, #0x10
 *   0x082c5ec2  add.w r1, r6, #0xd4
 *   0x082c5ec6  add.w r0, r8, #8
 *   0x082c5eca  bl #0x8309de0
 *   0x082c5ece  ldrb.w r3, [r6, #0xd1]
 *   0x082c5ed2  strb.w r3, [r8, #0x18]
 *   0x082c5ed6  mov r0, r4
 *   0x082c5ed8  bl #0x82abc2c
 *   0x082c5edc  ldrb.w r3, [r6, #0x1d3]
 *   0x082c5ee0  cbz r3, #0x82c5f06
 *   0x082c5ee2  ldrb.w r3, [r6, #0x3a]
 *   0x082c5ee6  lsls r2, r3, #0x1d
 *   0x082c5ee8  bpl #0x82c5f06
 *   0x082c5eea  ldr r3, [pc, #0x114]
 *   0x082c5eec  ldrb r3, [r3, #5]
 *   0x082c5eee  lsls r3, r3, #0x1d
 *   0x082c5ef0  bpl #0x82c5f06
 *   0x082c5ef2  ldrb r3, [r6, #5]
 *   0x082c5ef4  str r3, [sp]
 *   0x082c5ef6  movs r2, #0
 *   0x082c5ef8  movs r3, #0x43
 *   0x082c5efa  mov r1, r5
 *   0x082c5efc  mov r0, r7
 *   0x082c5efe  bl #0x82d31c8
 *   0x082c5f02  movs r3, #5
 *   0x082c5f04  b #0x82c5e76
 *   0x082c5f06  movs r3, #0xc
 *   0x082c5f08  strb r3, [r5]
 *   0x082c5f0a  movs r3, #2
 *   0x082c5f0c  b #0x82c5e7a
 *   0x082c5f0e  movs r3, #0xe
 *   0x082c5f10  b #0x82c5e76
 *   0x082c5f12  ldrb r3, [r6, #5]
 *   0x082c5f14  str r3, [sp]
 *   0x082c5f16  movs r2, #0
 *   0x082c5f18  movs r3, #0x13
 *   0x082c5f1a  mov r1, r0
 *   0x082c5f1c  mov r0, r7
 *   0x082c5f1e  bl #0x82d31c8
 *   0x082c5f22  movs r3, #1
 *   0x082c5f24  movs r2, #6
 *   0x082c5f26  strb.w r3, [r6, #0x227]
 *   0x082c5f2a  strb r2, [r5]
 *   0x082c5f2c  b #0x82c5e7a
 *   0x082c5f2e  ldrb r2, [r6, #5]
 *   0x082c5f30  cbnz r2, #0x82c5f42
 *   0x082c5f32  str r2, [sp]
 *   0x082c5f34  movs r3, #0x12
 *   0x082c5f36  mov r1, r5
 *   0x082c5f38  mov r0, r7
 *   0x082c5f3a  bl #0x82d31c8
 *   0x082c5f3e  movs r3, #8
 *   0x082c5f40  b #0x82c5e76
 *   0x082c5f42  movs r2, #0
 *   0x082c5f44  movs r3, #2
 *   0x082c5f46  str r2, [sp]
 *   0x082c5f48  movs r1, #0x12
 *   0x082c5f4a  bl #0x82d3114
 *   0x082c5f4e  movs r3, #7
 *   0x082c5f50  strb r3, [r5]
 *   0x082c5f52  movs r3, #3
 *   0x082c5f54  b #0x82c5e7a
 *   0x082c5f56  ldrb r3, [r6, #5]
 *   0x082c5f58  str r3, [sp]
 *   0x082c5f5a  movs r2, #1
 *   0x082c5f5c  movs r3, #0x36
 *   0x082c5f5e  b #0x82c5f36
 *   0x082c5f60  ldrb r2, [r6, #5]
 *   0x082c5f62  str r2, [sp]
 *   0x082c5f64  cbnz r2, #0x82c5f74
 *   0x082c5f66  movs r3, #0x11
 *   0x082c5f68  mov r1, r5
 *   0x082c5f6a  mov r0, r7
 *   0x082c5f6c  bl #0x82d31c8
 *   0x082c5f70  movs r3, #0xb
 *   0x082c5f72  b #0x82c5e76
 *   0x082c5f74  movs r3, #0x14
 *   0x082c5f76  mov r1, r0
 *   0x082c5f78  movs r2, #0
 *   0x082c5f7a  mov r0, r7
 *   0x082c5f7c  bl #0x82d31c8
 *   0x082c5f80  movs r3, #9
 *   0x082c5f82  b #0x82c5e76
 *   0x082c5f84  movs r2, #0
 *   0x082c5f86  movs r3, #2
 *   0x082c5f88  str r2, [sp]
 *   0x082c5f8a  movs r1, #0x11
 *   0x082c5f8c  bl #0x82d3114
 *   0x082c5f90  movs r3, #0xa
 *   0x082c5f92  b #0x82c5f50
 *   0x082c5f94  ldrb r3, [r6, #5]
 *   0x082c5f96  str r3, [sp]
 *   0x082c5f98  movs r2, #1
 *   0x082c5f9a  movs r3, #0x35
 *   0x082c5f9c  b #0x82c5f68
 *   0x082c5f9e  ldrb r3, [r6, #5]
 *   0x082c5fa0  str r3, [sp]
 *   0x082c5fa2  mov r1, r0
 *   0x082c5fa4  movs r3, #0x44
 *   0x082c5fa6  movs r2, #0
 *   0x082c5fa8  mov r0, r7
 *   0x082c5faa  bl #0x82d31c8
 *   0x082c5fae  movs r3, #0xc
 *   0x082c5fb0  b #0x82c5e76
 *   0x082c5fb2  ldr.w r3, [r6, #0x2a8]
 *   0x082c5fb6  movs r0, #0
 *   0x082c5fb8  ldrh r1, [r3]
 *   0x082c5fba  bl #0x82ac00c
 *   0x082c5fbe  cmp r0, #0
 *   0x082c5fc0  beq #0x82c5f0a
 *   0x082c5fc2  movs r3, #0
 *   0x082c5fc4  strb.w r3, [r6, #0x227]
 *   0x082c5fc8  bl #0x82abc2c
 *   0x082c5fcc  movs r3, #0xd
 *   0x082c5fce  strb r3, [r5]
 *   0x082c5fd0  ldr r3, [r4]
 *   0x082c5fd2  ldr.w r3, [r3, #0x2a8]
 *   0x082c5fd6  movs r0, #0
 *   0x082c5fd8  ldrh r1, [r3]
 *   0x082c5fda  bl #0x82abfe4
 *   0x082c5fde  mov r3, r0
 *   0x082c5fe0  cmp r0, #0
 *   0x082c5fe2  beq.w #0x82c5e7a
 *   0x082c5fe6  bl #0x82abc2c
 *   0x082c5fea  movs r3, #0
 *   0x082c5fec  b #0x82c5e7a
 *   0x082c5fee  ldr r1, [pc, #0x14]
 *   0x082c5ff0  ldr r0, [pc, #0x14]
 *   0x082c5ff2  movw r2, #0x1691
 *   0x082c5ff6  bl #0x8267dd4
 *   0x082c5ffa  b #0x82c5e78
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08267dd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abc2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abd14(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082abfe4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082ac00c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d3114(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d31c8(uint32_t, uint32_t, uint32_t, uint32_t);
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
uint32_t func_082c5dec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L082c5dec;
L082c5dec:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r4;
    *(uint32_t *)(_frame + 1004) = r5;
    *(uint32_t *)(_frame + 1008) = r6;
    *(uint32_t *)(_frame + 1012) = r7;
    *(uint32_t *)(_frame + 1016) = r8;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x14242DCCu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r6 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r5 = r0;
    r7 = r6 + 0x000002E8u;
    { int64_t _d = (int64_t)(r3) - (0x0000000Eu);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x0000000Eu)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((fC && !fZ)) goto L082c5fee;
L082c5e02:
    switch (r3) {
    case 0: goto L082c5e24;
    case 1: goto L082c5e40;
    case 2: goto L082c5e82;
    case 3: goto L082c5e92;
    case 4: goto L082c5e9c;
    case 5: goto L082c5f12;
    case 6: goto L082c5f2e;
    case 7: goto L082c5f56;
    case 8: goto L082c5f60;
    case 9: goto L082c5f84;
    case 10: goto L082c5f94;
    case 11: goto L082c5f9e;
    case 12: goto L082c5fb2;
    case 13: goto L082c5fd0;
    case 14: goto L082c5fea;
    default: return r0; }
L082c5e24:
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 208)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = r0;
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c5e3c:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    goto L082c5e7a;
L082c5e40:
    r4 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 552));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    { int64_t _d = (int64_t)(r4) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r4) ^ (0x00000001u)) & ((r4) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L082c5e62;
L082c5e4a:
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 209)) = (uint8_t)r2;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000050u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c5e56:
    r1 = r5;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000004u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5e76;
L082c5e62:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 209)) = (uint8_t)r2;
    r1 = r0;
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r0 = r7;
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c5e76:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L082c5e78:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c5e7a:
    r0 = r3;
    r4 = *(uint32_t *)(_frame + 1000);
    r5 = *(uint32_t *)(_frame + 1004);
    r6 = *(uint32_t *)(_frame + 1008);
    r7 = *(uint32_t *)(_frame + 1012);
    r8 = *(uint32_t *)(_frame + 1016);
    return r0;
L082c5e82:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = 0x0000000Bu;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d3114(r0, r1, r2, r3);
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5e3c;
L082c5e92:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x0000002Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5e56;
L082c5e9c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 206));
    if (r3 != 0) goto L082c5f0e;
L082c5ea2:
    r1 = 0x00000018u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x00000017u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082abd14(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L082c5edc;
L082c5eae:
    r8 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r8 = r8 + r0;
    { uint64_t _s = (uint64_t)(r6) + (r2);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r6) ^ _res) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = _res;
    r0 = r8 + 0x00000002u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r2 = 0x00000010u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r6 + 0x000000D4u;
    r0 = r8 + 0x00000008u;
    r0 = ext_08309de0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 209));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r8 + 24)) = (uint8_t)r3;
    r0 = r4;
    r0 = ext_082abc2c(r0, r1, r2, r3);
L082c5edc:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 467));
    if (r3 == 0) goto L082c5f06;
L082c5ee2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 58));
    r2 = sh_lsl(r3, 0x0000001Du);
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082c5f06;
L082c5eea:
    r3 = 0x142423D0u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r3 + 5));
    r3 = sh_lsl(r3, 0x0000001Du);
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (_shc >= 0) fC = _shc;
    if (!fN) goto L082c5f06;
L082c5ef2:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000043u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r5;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5e76;
L082c5f06:
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L082c5f0a:
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5e7a;
L082c5f0e:
    r3 = 0x0000000Eu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5e76;
L082c5f12:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000013u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 551)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r2;
    goto L082c5e7a;
L082c5f2e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    if (r2 != 0) goto L082c5f42;
L082c5f32:
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r3 = 0x00000012u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c5f36:
    r1 = r5;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000008u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5e76;
L082c5f42:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    r1 = 0x00000012u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082d3114(r0, r1, r2, r3);
    r3 = 0x00000007u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c5f50:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
    r3 = 0x00000003u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5e7a;
L082c5f56:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000036u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5f36;
L082c5f60:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r2;
    if (r2 != 0) goto L082c5f74;
L082c5f66:
    r3 = 0x00000011u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L082c5f68:
    r1 = r5;
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x0000000Bu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5e76;
L082c5f74:
    r3 = 0x00000014u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r0;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x00000009u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5e76;
L082c5f84:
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
    r0 = ext_082d3114(r0, r1, r2, r3);
    r3 = 0x0000000Au;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5f50;
L082c5f94:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = 0x00000035u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5f68;
L082c5f9e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 5));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = r0;
    r3 = 0x00000044u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r7;
    r0 = ext_082d31c8(r0, r1, r2, r3);
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5e76;
L082c5fb2:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r6 + 680));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_082ac00c(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c5f0a;
L082c5fc2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 551)) = (uint8_t)r3;
    r0 = ext_082abc2c(r0, r1, r2, r3);
    r3 = 0x0000000Du;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5)) = (uint8_t)r3;
L082c5fd0:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 680));
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r3));
    r0 = ext_082abfe4(r0, r1, r2, r3);
    r3 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L082c5e7a;
L082c5fe6:
    r0 = ext_082abc2c(r0, r1, r2, r3);
L082c5fea:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L082c5e7a;
L082c5fee:
    r1 = 0x0832FF87u;
    r0 = 0x0832E881u;
    r2 = 0x1691u;
    r0 = ext_08267dd4(r0, r1, r2, r3);
    goto L082c5e78;
    return r0;
}
