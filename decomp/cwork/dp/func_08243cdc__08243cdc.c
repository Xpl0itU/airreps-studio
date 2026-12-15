/*
 * func_08243cdc — S865 CM4 image, flash 0x08243CDC, 554 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08243cdc  push {r4, r5, r6, r7, lr}
 *   0x08243cde  sub sp, #0x14
 *   0x08243ce0  bl #0x81fa5c8
 *   0x08243ce4  cmp r0, #1
 *   0x08243ce6  bne #0x8243cf8
 *   0x08243ce8  ldr r1, [pc, #0x21c]
 *   0x08243cea  ldr r0, [pc, #0x220]
 *   0x08243cec  movs r2, #0
 *   0x08243cee  add sp, #0x14
 *   0x08243cf0  pop.w {r4, r5, r6, r7, lr}
 *   0x08243cf4  b.w #0x8309260
 *   0x08243cf8  ldr r4, [pc, #0x214]
 *   0x08243cfa  ldr r1, [pc, #0x218]
 *   0x08243cfc  ldrb r3, [r4, #0x12]
 *   0x08243cfe  str r3, [sp]
 *   0x08243d00  ldr r0, [pc, #0x208]
 *   0x08243d02  ldrb r3, [r4, #0x10]
 *   0x08243d04  movs r2, #2
 *   0x08243d06  bl #0x8309260
 *   0x08243d0a  ldrb r5, [r4, #0x10]
 *   0x08243d0c  cmp r5, #1
 *   0x08243d0e  beq #0x8243d1a
 *   0x08243d10  cmp r5, #2
 *   0x08243d12  beq.w #0x8243e32
 *   0x08243d16  add sp, #0x14
 *   0x08243d18  pop {r4, r5, r6, r7, pc}
 *   0x08243d1a  ldrb r3, [r4, #0x12]
 *   0x08243d1c  cmp r3, #0
 *   0x08243d1e  bne #0x8243d9a
 *   0x08243d20  strb r3, [r4, #0x10]
 *   0x08243d22  ldrb r3, [r4, #0x11]
 *   0x08243d24  cbz r3, #0x8243d68
 *   0x08243d26  bl #0x82186b0
 *   0x08243d2a  mov r5, r0
 *   0x08243d2c  cbz r0, #0x8243d8c
 *   0x08243d2e  ldrb r3, [r4, #0x11]
 *   0x08243d30  cbz r3, #0x8243d8c
 *   0x08243d32  ldrb r2, [r0, #0xa]
 *   0x08243d34  ldrb r1, [r4, #0x13]
 *   0x08243d36  ldrb r3, [r4, #0x10]
 *   0x08243d38  cmp r2, r1
 *   0x08243d3a  beq #0x8243d40
 *   0x08243d3c  cmp r2, #5
 *   0x08243d3e  bls #0x8243d78
 *   0x08243d40  movs r2, #0
 *   0x08243d42  strb r2, [r4, #0x15]
 *   0x08243d44  ldrb r2, [r5, #0xb]
 *   0x08243d46  ldr r0, [pc, #0x1c4]
 *   0x08243d48  strd r1, r2, [sp, #4]
 *   0x08243d4c  ldrb r2, [r5, #0xa]
 *   0x08243d4e  ldr r1, [pc, #0x1c8]
 *   0x08243d50  str r2, [sp]
 *   0x08243d52  movs r2, #4
 *   0x08243d54  bl #0x8309260
 *   0x08243d58  ldrb r1, [r5, #0xa]
 *   0x08243d5a  ldrb r0, [r5, #0xb]
 *   0x08243d5c  bl #0x8243b20
 *   0x08243d60  bl #0x8243a9c
 *   0x08243d64  movs r3, #0
 *   0x08243d66  strb r3, [r4, #0x11]
 *   0x08243d68  ldrb r3, [r4, #0x14]
 *   0x08243d6a  cbz r3, #0x8243d72
 *   0x08243d6c  movs r0, #1
 *   0x08243d6e  bl #0x825e6e0
 *   0x08243d72  movs r3, #0
 *   0x08243d74  strb r3, [r4, #0x14]
 *   0x08243d76  b #0x8243d16
 *   0x08243d78  str r1, [sp, #8]
 *   0x08243d7a  ldrb r1, [r0, #0xb]
 *   0x08243d7c  ldr r0, [pc, #0x18c]
 *   0x08243d7e  strd r2, r1, [sp]
 *   0x08243d82  ldr r1, [pc, #0x198]
 *   0x08243d84  movs r2, #4
 *   0x08243d86  bl #0x8309260
 *   0x08243d8a  b #0x8243d64
 *   0x08243d8c  ldrb r3, [r4, #0x10]
 *   0x08243d8e  ldr r1, [pc, #0x190]
 *   0x08243d90  ldr r0, [pc, #0x178]
 *   0x08243d92  movs r2, #1
 *   0x08243d94  bl #0x8309260
 *   0x08243d98  b #0x8243d64
 *   0x08243d9a  movs r3, #0
 *   0x08243d9c  strb r3, [r4, #0x12]
 *   0x08243d9e  bl #0x82536ec
 *   0x08243da2  cmp r0, #0x18
 *   0x08243da4  bne #0x8243dd8
 *   0x08243da6  bl #0x82186b0
 *   0x08243daa  mov r2, r0
 *   0x08243dac  cmp r0, #0
 *   0x08243dae  beq #0x8243e28
 *   0x08243db0  ldrb r3, [r0, #0xa]
 *   0x08243db2  strb r3, [r4, #0x13]
 *   0x08243db4  cmp r3, #5
 *   0x08243db6  bls #0x8243e02
 *   0x08243db8  bl #0x8243cb8
 *   0x08243dbc  movs r0, #5
 *   0x08243dbe  strb r5, [r4, #0x11]
 *   0x08243dc0  strb r5, [r4, #0x15]
 *   0x08243dc2  bl #0x8243a78
 *   0x08243dc6  movs r0, #5
 *   0x08243dc8  bl #0x8219d98
 *   0x08243dcc  ldr r1, [pc, #0x154]
 *   0x08243dce  movs r3, #5
 *   0x08243dd0  mov r2, r5
 *   0x08243dd2  ldr r0, [pc, #0x138]
 *   0x08243dd4  bl #0x8309260
 *   0x08243dd8  bl #0x825c484
 *   0x08243ddc  cbz r0, #0x8243dec
 *   0x08243dde  bl #0x825c494
 *   0x08243de2  cbz r0, #0x8243dec
 *   0x08243de4  movs r0, #1
 *   0x08243de6  bl #0x825e78c
 *   0x08243dea  strb r0, [r4, #0x14]
 *   0x08243dec  ldr r0, [r4, #0xc]
 *   0x08243dee  cmp r0, #0
 *   0x08243df0  beq #0x8243d16
 *   0x08243df2  movs r3, #0
 *   0x08243df4  str r3, [sp]
 *   0x08243df6  movw r2, #0x1388
 *   0x08243dfa  movs r1, #9
 *   0x08243dfc  bl #0x8309850
 *   0x08243e00  b #0x8243d16
 *   0x08243e02  cmp r3, #1
 *   0x08243e04  bls #0x8243e22
 *   0x08243e06  bl #0x8243cb8
 *   0x08243e0a  mov r0, r5
 *   0x08243e0c  strb r5, [r4, #0x11]
 *   0x08243e0e  strb r5, [r4, #0x15]
 *   0x08243e10  bl #0x8243a78
 *   0x08243e14  mov r0, r5
 *   0x08243e16  bl #0x8219d98
 *   0x08243e1a  ldr r1, [pc, #0x10c]
 *   0x08243e1c  mov r3, r5
 *   0x08243e1e  mov r2, r5
 *   0x08243e20  b #0x8243dd2
 *   0x08243e22  ldr r1, [pc, #0x108]
 *   0x08243e24  mov r2, r5
 *   0x08243e26  b #0x8243dd2
 *   0x08243e28  ldr r1, [pc, #0x104]
 *   0x08243e2a  ldr r0, [pc, #0xe0]
 *   0x08243e2c  bl #0x8309e10
 *   0x08243e30  b #0x8243dd8
 *   0x08243e32  ldrb r3, [r4, #0x12]
 *   0x08243e34  cbnz r3, #0x8243e9a
 *   0x08243e36  movs r7, #1
 *   0x08243e38  strb r7, [r4, #0x10]
 *   0x08243e3a  bl #0x82536ec
 *   0x08243e3e  cmp r0, #0x18
 *   0x08243e40  bne #0x8243e6c
 *   0x08243e42  ldrb r3, [r4, #0x11]
 *   0x08243e44  cbz r3, #0x8243e6c
 *   0x08243e46  bl #0x82186b0
 *   0x08243e4a  mov r6, r0
 *   0x08243e4c  cbz r0, #0x8243e8e
 *   0x08243e4e  ldrb r3, [r0, #0xa]
 *   0x08243e50  cmp r3, #5
 *   0x08243e52  bls #0x8243e7e
 *   0x08243e54  ldr r1, [pc, #0xdc]
 *   0x08243e56  ldr r0, [pc, #0xb4]
 *   0x08243e58  movs r3, #5
 *   0x08243e5a  mov r2, r7
 *   0x08243e5c  bl #0x8309260
 *   0x08243e60  ldrb r0, [r6, #0xb]
 *   0x08243e62  movs r1, #5
 *   0x08243e64  bl #0x8243b20
 *   0x08243e68  bl #0x8243a9c
 *   0x08243e6c  ldr r0, [r4, #0xc]
 *   0x08243e6e  cmp r0, #0
 *   0x08243e70  beq.w #0x8243d16
 *   0x08243e74  movs r3, #0
 *   0x08243e76  str r3, [sp]
 *   0x08243e78  mov.w r2, #0xfa0
 *   0x08243e7c  b #0x8243dfa
 *   0x08243e7e  ldrb r2, [r4, #0x13]
 *   0x08243e80  str r2, [sp]
 *   0x08243e82  ldr r1, [pc, #0xb4]
 *   0x08243e84  ldr r0, [pc, #0x84]
 *   0x08243e86  mov r2, r5
 *   0x08243e88  bl #0x8309260
 *   0x08243e8c  b #0x8243e6c
 *   0x08243e8e  mov r2, r0
 *   0x08243e90  ldr r1, [pc, #0xa8]
 *   0x08243e92  ldr r0, [pc, #0x78]
 *   0x08243e94  bl #0x8309e10
 *   0x08243e98  b #0x8243e6c
 *   0x08243e9a  movs r3, #0
 *   0x08243e9c  strb r3, [r4, #0x12]
 *   0x08243e9e  bl #0x82536ec
 *   0x08243ea2  cmp r0, #0x18
 *   0x08243ea4  bne #0x8243ed6
 *   0x08243ea6  bl #0x82186b0
 *   0x08243eaa  mov r2, r0
 *   0x08243eac  cbz r0, #0x8243efc
 *   0x08243eae  ldrb r3, [r0, #0xa]
 *   0x08243eb0  cmp r3, #1
 *   0x08243eb2  bls #0x8243ef6
 *   0x08243eb4  movs r5, #1
 *   0x08243eb6  bl #0x8243cb8
 *   0x08243eba  mov r0, r5
 *   0x08243ebc  strb r5, [r4, #0x11]
 *   0x08243ebe  strb r5, [r4, #0x15]
 *   0x08243ec0  bl #0x8243a78
 *   0x08243ec4  mov r0, r5
 *   0x08243ec6  bl #0x8219d98
 *   0x08243eca  ldr r1, [pc, #0x74]
 *   0x08243ecc  mov r3, r5
 *   0x08243ece  mov r2, r5
 *   0x08243ed0  ldr r0, [pc, #0x38]
 *   0x08243ed2  bl #0x8309260
 *   0x08243ed6  bl #0x825c484
 *   0x08243eda  cmp r0, #0
 *   0x08243edc  beq #0x8243e6c
 *   0x08243ede  bl #0x825c494
 *   0x08243ee2  cmp r0, #0
 *   0x08243ee4  beq #0x8243e6c
 *   0x08243ee6  ldrb r3, [r4, #0x14]
 *   0x08243ee8  cmp r3, #0
 *   0x08243eea  bne #0x8243e6c
 *   0x08243eec  movs r0, #1
 *   0x08243eee  bl #0x825e78c
 *   0x08243ef2  strb r0, [r4, #0x14]
 *   0x08243ef4  b #0x8243e6c
 *   0x08243ef6  ldr r1, [pc, #0x4c]
 *   0x08243ef8  movs r2, #1
 *   0x08243efa  b #0x8243ed0
 *   0x08243efc  ldr r1, [pc, #0x48]
 *   0x08243efe  ldr r0, [pc, #0xc]
 *   0x08243f00  bl #0x8309e10
 *   0x08243f04  b #0x8243ed6
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fa5c8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082186b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08219d98(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08243a78(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08243a9c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08243b20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08243cb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082536ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c484(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825c494(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e6e0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825e78c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309850(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08243cdc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08243cdc;
L08243cdc:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r0 = ext_081fa5c8(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08243cf8;
L08243ce8:
    r1 = 0x060A182Eu;
    r0 = 0x08339008u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return ext_08309260(r0, r1, r2, r3);
L08243cf8:
    r4 = 0x1423A530u;
    r1 = 0x060A187Bu;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r0 = 0x08339008u;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r5 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    { int64_t _d = (int64_t)(r5) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000001u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08243d1a;
L08243d10:
    { int64_t _d = (int64_t)(r5) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r5) ^ (0x00000002u)) & ((r5) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08243e32;
L08243d16:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L08243d1a:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08243d9a;
L08243d20:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    if (r3 == 0) goto L08243d68;
L08243d26:
    r0 = ext_082186b0(r0, r1, r2, r3);
    r5 = r0;
    if (r0 == 0) goto L08243d8c;
L08243d2e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    if (r3 == 0) goto L08243d8c;
L08243d32:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 10));
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    { int64_t _d = (int64_t)(r2) - (r1);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (r1)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08243d40;
L08243d3c:
    { int64_t _d = (int64_t)(r2) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000005u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08243d78;
L08243d40:
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21)) = (uint8_t)r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 988)) = r1;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r2;
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    r1 = 0x060A18D4u;
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 10));
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r5 + 11));
    r0 = ext_08243b20(r0, r1, r2, r3);
    r0 = ext_08243a9c(r0, r1, r2, r3);
L08243d64:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r3;
L08243d68:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    if (r3 == 0) goto L08243d72;
L08243d6c:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825e6e0(r0, r1, r2, r3);
L08243d72:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint8_t)r3;
    goto L08243d16;
L08243d78:
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r1;
    r1 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 11));
    r0 = 0x08339008u;
    *(volatile uint32_t *)((_frame + 984)) = r2;
    *(volatile uint32_t *)((uint8_t *)((_frame + 984)) + 4) = r1;
    r1 = 0x060A1937u;
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08243d64;
L08243d8c:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16));
    r1 = 0x060A19ACu;
    r0 = 0x08339008u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08243d64;
L08243d9a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r3;
    r0 = ext_082536ec(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000018u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08243dd8;
L08243da6:
    r0 = ext_082186b0(r0, r1, r2, r3);
    r2 = r0;
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08243e28;
L08243db0:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 10));
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19)) = (uint8_t)r3;
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08243e02;
L08243db8:
    r0 = ext_08243cb8(r0, r1, r2, r3);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21)) = (uint8_t)r5;
    r0 = ext_08243a78(r0, r1, r2, r3);
    r0 = 0x00000005u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08219d98(r0, r1, r2, r3);
    r1 = 0x060A19FDu;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r5;
L08243dd2:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
L08243dd8:
    r0 = ext_0825c484(r0, r1, r2, r3);
    if (r0 == 0) goto L08243dec;
L08243dde:
    r0 = ext_0825c494(r0, r1, r2, r3);
    if (r0 == 0) goto L08243dec;
L08243de4:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825e78c(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint8_t)r0;
L08243dec:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08243d16;
L08243df2:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r2 = 0x1388u;
L08243dfa:
    r1 = 0x00000009u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309850(r0, r1, r2, r3);
    goto L08243d16;
L08243e02:
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08243e22;
L08243e06:
    r0 = ext_08243cb8(r0, r1, r2, r3);
    r0 = r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21)) = (uint8_t)r5;
    r0 = ext_08243a78(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08219d98(r0, r1, r2, r3);
    r1 = 0x060A1A4Du;
    r3 = r5;
    r2 = r5;
    goto L08243dd2;
L08243e22:
    r1 = 0x060A1A9Du;
    r2 = r5;
    goto L08243dd2;
L08243e28:
    r1 = 0x060A1AF3u;
    r0 = 0x08339008u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L08243dd8;
L08243e32:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18));
    if (r3 != 0) goto L08243e9a;
L08243e36:
    r7 = 0x00000001u;
    _res = r7;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 16)) = (uint8_t)r7;
    r0 = ext_082536ec(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000018u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08243e6c;
L08243e42:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    if (r3 == 0) goto L08243e6c;
L08243e46:
    r0 = ext_082186b0(r0, r1, r2, r3);
    r6 = r0;
    if (r0 == 0) goto L08243e8e;
L08243e4e:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000005u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000005u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08243e7e;
L08243e54:
    r1 = 0x060A1B4Au;
    r0 = 0x08339008u;
    r3 = 0x00000005u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r7;
    r0 = ext_08309260(r0, r1, r2, r3);
    r0 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 11));
    r1 = 0x00000005u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08243b20(r0, r1, r2, r3);
    r0 = ext_08243a9c(r0, r1, r2, r3);
L08243e6c:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08243d16;
L08243e74:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r2 = 0x00000FA0u;
    goto L08243dfa;
L08243e7e:
    r2 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 19));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r2;
    r1 = 0x060A1BA2u;
    r0 = 0x08339008u;
    r2 = r5;
    r0 = ext_08309260(r0, r1, r2, r3);
    goto L08243e6c;
L08243e8e:
    r2 = r0;
    r1 = 0x060A1C04u;
    r0 = 0x08339008u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L08243e6c;
L08243e9a:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 18)) = (uint8_t)r3;
    r0 = ext_082536ec(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000018u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000018u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08243ed6;
L08243ea6:
    r0 = ext_082186b0(r0, r1, r2, r3);
    r2 = r0;
    if (r0 == 0) goto L08243efc;
L08243eae:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 10));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if ((!fC || fZ)) goto L08243ef6;
L08243eb4:
    r5 = 0x00000001u;
    _res = r5;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08243cb8(r0, r1, r2, r3);
    r0 = r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17)) = (uint8_t)r5;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 21)) = (uint8_t)r5;
    r0 = ext_08243a78(r0, r1, r2, r3);
    r0 = r5;
    r0 = ext_08219d98(r0, r1, r2, r3);
    r1 = 0x060A1C5Bu;
    r3 = r5;
    r2 = r5;
L08243ed0:
    r0 = 0x08339008u;
    r0 = ext_08309260(r0, r1, r2, r3);
L08243ed6:
    r0 = ext_0825c484(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08243e6c;
L08243ede:
    r0 = ext_0825c494(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000000u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08243e6c;
L08243ee6:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20));
    { int64_t _d = (int64_t)(r3) - (0x00000000u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000000u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08243e6c;
L08243eec:
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0825e78c(r0, r1, r2, r3);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint8_t)r0;
    goto L08243e6c;
L08243ef6:
    r1 = 0x060A1CA2u;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08243ed0;
L08243efc:
    r1 = 0x060A1CF8u;
    r0 = 0x08339008u;
    r0 = ext_08309e10(r0, r1, r2, r3);
    goto L08243ed6;
    return r0;
}
