/*
 * func_08285900 — S865 CM4 image, flash 0x08285900, 98 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08285900  push {r4, r5, lr}
 *   0x08285902  sub sp, #0x1c
 *   0x08285904  mov r4, r0
 *   0x08285906  str r1, [sp, #0x14]
 *   0x08285908  ldrb r3, [r0, #5]
 *   0x0828590a  str r3, [sp, #0x10]
 *   0x0828590c  ldrb r3, [r0, #4]
 *   0x0828590e  str r3, [sp, #0xc]
 *   0x08285910  ldrb r3, [r0, #3]
 *   0x08285912  str r3, [sp, #8]
 *   0x08285914  ldrb r3, [r0, #2]
 *   0x08285916  str r3, [sp, #4]
 *   0x08285918  ldrb r3, [r0, #1]
 *   0x0828591a  str r3, [sp]
 *   0x0828591c  ldrb r3, [r0]
 *   0x0828591e  ldr r0, [pc, #0x44]
 *   0x08285920  mov r5, r1
 *   0x08285922  movs r2, #7
 *   0x08285924  ldr r1, [pc, #0x40]
 *   0x08285926  bl #0x81fc2e4
 *   0x0828592a  mov r0, r4
 *   0x0828592c  bl #0x8286ad4
 *   0x08285930  cbz r0, #0x828595e
 *   0x08285932  ldr r4, [r0, #0x2c]
 *   0x08285934  cbnz r4, #0x8285942
 *   0x08285936  ldr r1, [pc, #0x34]
 *   0x08285938  ldr r0, [pc, #0x28]
 *   0x0828593a  mov r2, r4
 *   0x0828593c  bl #0x81fc310
 *   0x08285940  b #0x8285954
 *   0x08285942  ldr r3, [r4, #0xc]
 *   0x08285944  cmp r3, r5
 *   0x08285946  bne #0x828595a
 *   0x08285948  ldr r1, [pc, #0x24]
 *   0x0828594a  ldr r0, [pc, #0x18]
 *   0x0828594c  mov r3, r4
 *   0x0828594e  movs r2, #1
 *   0x08285950  bl #0x81fc2e4
 *   0x08285954  mov r0, r4
 *   0x08285956  add sp, #0x1c
 *   0x08285958  pop {r4, r5, pc}
 *   0x0828595a  ldr r4, [r4]
 *   0x0828595c  b #0x8285934
 *   0x0828595e  mov r4, r0
 *   0x08285960  b #0x8285954
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08286ad4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08285900(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08285900;
L08285900:
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    *(volatile uint32_t *)((_frame + 1004)) = (uint32_t)r1;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 5));
    *(volatile uint32_t *)((_frame + 1000)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 4));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 3));
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 2));
    *(volatile uint32_t *)((_frame + 988)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 1));
    *(volatile uint32_t *)((_frame + 984)) = (uint32_t)r3;
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0));
    r0 = 0x0830F7BFu;
    r5 = r1;
    r2 = 0x00000007u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0603B7F5u;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_08286ad4(r0, r1, r2, r3);
    if (r0 == 0) goto L0828595e;
L08285932:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0 + 44));
L08285934:
    if (r4 != 0) goto L08285942;
L08285936:
    r1 = 0x0603B77Bu;
    r0 = 0x0830F7BFu;
    r2 = r4;
    r0 = ext_081fc310(r0, r1, r2, r3);
    goto L08285954;
L08285942:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 12));
    { int64_t _d = (int64_t)(r3) - (r5);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (r5)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L0828595a;
L08285948:
    r1 = 0x0603B7BDu;
    r0 = 0x0830F7BFu;
    r3 = r4;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc2e4(r0, r1, r2, r3);
L08285954:
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828595a:
    r4 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4));
    goto L08285934;
L0828595e:
    r4 = r0;
    goto L08285954;
    return r0;
}
