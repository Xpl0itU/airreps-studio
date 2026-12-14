/*
 * boot_0800c0e0 — boot region, flash 0x0800C0E0, 96 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x0800c0e0  push {r3, r4, r5, r6, r7, lr}
 *   0x0800c0e2  mov r5, r1
 *   0x0800c0e4  mov r4, r0
 *   0x0800c0e6  cbnz r0, #0x800c10c
 *   0x0800c0e8  ldr r6, [pc, #0x48]
 *   0x0800c0ea  ldr r4, [pc, #0x4c]
 *   0x0800c0ec  ldrb r3, [r6]
 *   0x0800c0ee  cmp r3, #1
 *   0x0800c0f0  beq #0x800c104
 *   0x0800c0f2  bl #0x800b8c0
 *   0x0800c0f6  movs r3, #0x10
 *   0x0800c0f8  str r3, [r4, #8]
 *   0x0800c0fa  movw r3, #0x301
 *   0x0800c0fe  str r3, [r4]
 *   0x0800c100  movs r3, #1
 *   0x0800c102  strb r3, [r6]
 *   0x0800c104  ldr r3, [r4, #0x18]
 *   0x0800c106  str r3, [r5]
 *   0x0800c108  movs r0, #0
 *   0x0800c10a  pop {r3, r4, r5, r6, r7, pc}
 *   0x0800c10c  cmp r0, #1
 *   0x0800c10e  bne #0x800c12e
 *   0x0800c110  ldr r7, [pc, #0x20]
 *   0x0800c112  ldr r6, [pc, #0x28]
 *   0x0800c114  ldrb r3, [r7, #1]
 *   0x0800c116  cmp r3, #1
 *   0x0800c118  beq #0x800c12a
 *   0x0800c11a  bl #0x800b8c0
 *   0x0800c11e  movs r3, #0xc
 *   0x0800c120  str r3, [r6, #8]
 *   0x0800c122  movw r3, #0x301
 *   0x0800c126  str r3, [r6]
 *   0x0800c128  strb r4, [r7, #1]
 *   0x0800c12a  ldr r3, [r6, #0x18]
 *   0x0800c12c  b #0x800c106
 *   0x0800c12e  mov.w r0, #-1
 *   0x0800c132  b #0x800c10a
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800b8c0(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800c0e0"), used))
uint32_t boot_0800c0e0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    (void)_frame; (void)lr_;
    goto L0800c0e0;
L0800c0e0:
    *(uint32_t *)(_frame + 1000) = r3;
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r4 = r0;
    if (r0 != 0) goto L0800c10c;
L0800c0e8:
    r6 = 0x04021D30u;
    r4 = 0xA2130400u;
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r6));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c104;
L0800c0f2:
    r0 = ext_0800b8c0(r0, r1, r2, r3);
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 8)) = (uint32_t)r3;
    r3 = 0x0301u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4)) = (uint32_t)r3;
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r6)) = (uint8_t)r3;
L0800c104:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 24));
L0800c106:
    *(uint32_t *)(((uint8_t *)(uintptr_t)r5)) = (uint32_t)r3;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L0800c10a:
    r3 = *(uint32_t *)(_frame + 1000);
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800c10c:
    { int64_t _d = (int64_t)(r0) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000001u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0800c12e;
L0800c110:
    r7 = 0x04021D30u;
    r6 = 0xA2130200u;
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L0800c12a;
L0800c11a:
    r0 = ext_0800b8c0(r0, r1, r2, r3);
    r3 = 0x0000000Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 8)) = (uint32_t)r3;
    r3 = 0x0301u;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r6)) = (uint32_t)r3;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r7 + 1)) = (uint8_t)r4;
L0800c12a:
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r6 + 24));
    goto L0800c106;
L0800c12e:
    r0 = 0xFFFFFFFFu;
    goto L0800c10a;
    return r0;
}
