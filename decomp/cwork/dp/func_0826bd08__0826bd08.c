/*
 * func_0826bd08 — S865 CM4 image, flash 0x0826BD08, 160 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0826bd08  push {r3, r4, r5, r6, r7, lr}
 *   0x0826bd0a  mov r5, r0
 *   0x0826bd0c  mov r6, r1
 *   0x0826bd0e  bl #0x829688c
 *   0x0826bd12  bl #0x829728c
 *   0x0826bd16  ldr r7, [pc, #0x90]
 *   0x0826bd18  cbz r0, #0x826bd4e
 *   0x0826bd1a  ldr r0, [r7]
 *   0x0826bd1c  mov r1, r5
 *   0x0826bd1e  adds r0, #0x24
 *   0x0826bd20  bl #0x8281a08
 *   0x0826bd24  bl #0x82968cc
 *   0x0826bd28  mov r0, r6
 *   0x0826bd2a  ldr r4, [r5, #4]
 *   0x0826bd2c  ldr r6, [pc, #0x7c]
 *   0x0826bd2e  ldr r7, [pc, #0x80]
 *   0x0826bd30  bl #0x826b9e4
 *   0x0826bd34  ldrh r2, [r5, #8]
 *   0x0826bd36  ldrh r3, [r0]
 *   0x0826bd38  ldr r1, [pc, #0x78]
 *   0x0826bd3a  ldr r5, [pc, #0x7c]
 *   0x0826bd3c  add r3, r2
 *   0x0826bd3e  uxth r3, r3
 *   0x0826bd40  strh r3, [r0]
 *   0x0826bd42  movs r2, #1
 *   0x0826bd44  ldr r0, [pc, #0x74]
 *   0x0826bd46  bl #0x81fc2e4
 *   0x0826bd4a  cbnz r4, #0x826bd60
 *   0x0826bd4c  pop {r3, r4, r5, r6, r7, pc}
 *   0x0826bd4e  ldr r4, [pc, #0x70]
 *   0x0826bd50  mov r1, r5
 *   0x0826bd52  ldr r0, [r4]
 *   0x0826bd54  bl #0x8281a08
 *   0x0826bd58  ldr r3, [r7]
 *   0x0826bd5a  ldr r2, [r4]
 *   0x0826bd5c  str r2, [r3, #0x24]
 *   0x0826bd5e  b #0x826bd24
 *   0x0826bd60  ldrb r3, [r4, #0x11]
 *   0x0826bd62  cmp r3, #1
 *   0x0826bd64  bne #0x826bd8e
 *   0x0826bd66  ldr r0, [pc, #0x54]
 *   0x0826bd68  movs r2, #0
 *   0x0826bd6a  mov r1, r7
 *   0x0826bd6c  bl #0x81fc310
 *   0x0826bd70  ldr r0, [r4, #8]
 *   0x0826bd72  cbnz r0, #0x826bd82
 *   0x0826bd74  ldr r2, [pc, #0x4c]
 *   0x0826bd76  movw r3, #0x29b
 *   0x0826bd7a  add.w r1, r2, #0x46
 *   0x0826bd7e  bl #0x81fc7fc
 *   0x0826bd82  ldr r3, [r4, #8]
 *   0x0826bd84  mov r1, r5
 *   0x0826bd86  mov r0, r4
 *   0x0826bd88  blx r3
 *   0x0826bd8a  ldr r4, [r4]
 *   0x0826bd8c  b #0x826bd4a
 *   0x0826bd8e  ldr r3, [r4, #8]
 *   0x0826bd90  cbz r3, #0x826bd98
 *   0x0826bd92  mov r1, r5
 *   0x0826bd94  mov r0, r4
 *   0x0826bd96  blx r3
 *   0x0826bd98  movw r3, #0x2a5
 *   0x0826bd9c  mov r2, r6
 *   0x0826bd9e  mov r1, r4
 *   0x0826bda0  movs r0, #0
 *   0x0826bda2  bl #0x82824b0
 *   0x0826bda6  b #0x826bd8a
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826b9e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281a08(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082824b0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829688c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082968cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0829728c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0826bd08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0826bd08;
L0826bd08:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r0;
    r6 = r1;
    r0 = ext_0829688c(r0, r1, r2, r3);
    r0 = ext_0829728c(r0, r1, r2, r3);
    r7 = 0x142416FCu;
    if (r0 == 0) goto L0826bd4e;
L0826bd1a:
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r1 = r5;
    { uint64_t _s = (uint64_t)(r0) + (0x00000024u);
      _res = (uint32_t)_s; fC = (int)((_s >> 32) & 1u);
      fV = (int)((((r0) ^ _res) & ((0x00000024u) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = _res;
    r0 = ext_08281a08(r0, r1, r2, r3);
L0826bd24:
    r0 = ext_082968cc(r0, r1, r2, r3);
    r0 = r6;
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r5 + 4));
    r6 = 0x0832BCFCu;
    r7 = 0x06042D33u;
    r0 = ext_0826b9e4(r0, r1, r2, r3);
    r2 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r5 + 8));
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0));
    r1 = 0x06042D6Cu;
    r5 = 0x03FFFFF1u;
    r3 = r3 + r2;
    r3 = r3 & 0xFFFFu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0)) = (uint16_t)r3;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0830F7B1u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L0826bd4a:
    if (r4 != 0) goto L0826bd60;
L0826bd4c:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0826bd4e:
    r4 = 0x14241898u;
    r1 = r5;
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    r0 = ext_08281a08(r0, r1, r2, r3);
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r7));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 36)) = (uint32_t)r2;
    goto L0826bd24;
L0826bd60:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 17));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0826bd8e;
L0826bd66:
    r0 = 0x0830F7B1u;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r7;
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (r0 != 0) goto L0826bd82;
L0826bd74:
    r2 = 0x060D3C5Bu;
    r3 = 0x029Bu;
    r1 = r2 + 0x00000046u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L0826bd82:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    r1 = r5;
    r0 = r4;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L0826bd8a:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    goto L0826bd4a;
L0826bd8e:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8));
    if (r3 == 0) goto L0826bd98;
L0826bd92:
    r1 = r5;
    r0 = r4;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r3)(r0, r1, r2, r3);
L0826bd98:
    r3 = 0x02A5u;
    r2 = r6;
    r1 = r4;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082824b0(r0, r1, r2, r3);
    goto L0826bd8a;
    return r0;
}
