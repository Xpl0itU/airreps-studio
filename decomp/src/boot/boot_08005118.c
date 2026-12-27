/*
 * boot_08005118 — boot region, flash 0x08005118, entry of shared-body
 * unit span [0x08005118, 0x08005170).
 * GENERATED candidate (Task HO, gen_band.py sim backend with the
 * descent floor at the unit base) from the original:
 *   0x08005118  push {r0, r1, r2, lr}
 *   0x0800511a  movs r2, #0
 *   0x0800511c  add r0, sp, #4
 *   0x0800511e  str r2, [sp]
 *   0x08005120  bl #0x800b818
 *   0x08005124  mov r1, sp
 *   0x08005126  mov r0, r2
 *   0x08005128  bl #0x800c0e0
 *   0x0800512c  ldr r3, [pc, #0x34]
 *   0x0800512e  ldr r1, [sp]
 *   0x08005130  ldr.w r2, [r3, #0x4bc]
 *   0x08005134  subs r2, r1, r2
 *   0x08005136  cmp r2, #7
 *   0x08005138  mov r2, r3
 *   0x0800513a  bhi #0x8005144
 *   0x0800513c  ldr.w r3, [r3, #0x4c4]
 *   0x08005140  cmp r3, #1
 *   0x08005142  beq #0x8005150
 *   0x08005144  movs r3, #1
 *   0x08005146  str.w r3, [r2, #0x4c4]
 *   0x0800514a  str.w r1, [r2, #0x4bc]
 *   0x0800514e  movs r3, #0
 *   0x08005150  ldr r0, [sp, #4]
 *   0x08005152  bl #0x800b808
 *   0x08005156  cbnz r3, #0x800515e
 *   0x08005158  ldr r3, [pc, #0xc]
 *   0x0800515a  ldr r2, [pc, #0x10]
 *   0x0800515c  str r2, [r3, #0xc]
 *   0x0800515e  add sp, #0xc
 *   0x08005160  ldr pc, [sp], #4
 * Proof decides: this file converts nothing until
 * bootregion_probe.py records C-semantic for the entry.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800b808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b818(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800c0e0(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08005118"), used))
uint32_t boot_08005118(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08005118;
L08005118:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r2;
    *(uint32_t *)(_frame + 1020) = lr_;
    r2 = 0x00000000u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r2;
    r0 = ext_0800b818(r0, r1, r2, r3);
    r1 = (uint32_t)(uintptr_t)(_frame + 1008);
    r0 = r2;
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    r3 = 0x04015000u;
    r1 = *(volatile uint32_t *)((_frame + 1008));
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1212));
    { int64_t _d = (int64_t)(r1) - (r2);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (r2)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = _res;
    { int64_t _d = (int64_t)(r2) - (0x00000007u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r2) ^ (0x00000007u)) & ((r2) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = r3;
    if ((fC && !fZ)) goto L08005144;
L0800513c:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 1220));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08005150;
L08005144:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1220)) = (uint32_t)r3;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r2 + 1212)) = (uint32_t)r1;
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08005150:
    r0 = *(volatile uint32_t *)((_frame + 1012));
    r0 = ext_0800b808(r0, r1, r2, r3);
    if (r3 != 0) goto L0800515e;
L08005158:
    r3 = 0xA2090000u;
    r2 = 0x1456789Au;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 12)) = (uint32_t)r2;
L0800515e:
    return r0; /* ldr pc, [sp..] */
    return r0;
}
