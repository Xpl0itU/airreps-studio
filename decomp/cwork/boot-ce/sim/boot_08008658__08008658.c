/*
 * boot_08008658 — boot region, flash 0x08008658, 92 bytes.
 * GENERATED candidate (Task CE, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x08008658  push {r3, r4, r5, lr}
 *   0x0800865a  mov r4, r0
 *   0x0800865c  cbz r0, #0x800869c
 *   0x0800865e  cmp r1, #1
 *   0x08008660  add.w r5, r0, #0x44
 *   0x08008664  beq #0x8008670
 *   0x08008666  cmp r1, #2
 *   0x08008668  beq #0x8008696
 *   0x0800866a  ldr r1, [pc, #0x38]
 *   0x0800866c  movs r2, #0x14
 *   0x0800866e  b #0x8008674
 *   0x08008670  ldr r1, [pc, #0x34]
 *   0x08008672  movs r2, #0x20
 *   0x08008674  bl #0x8008b1c
 *   0x08008678  movs r2, #0x40
 *   0x0800867a  movs r1, #0
 *   0x0800867c  mov r0, r5
 *   0x0800867e  bl #0x8008b38
 *   0x08008682  ldr r2, [pc, #0x28]
 *   0x08008684  movs r0, #0
 *   0x08008686  movs r1, #1
 *   0x08008688  str.w r0, [r4, #0xc4]
 *   0x0800868c  str r0, [r4, #0x40]
 *   0x0800868e  str.w r0, [r4, #0xc8]
 *   0x08008692  strb r1, [r2]
 *   0x08008694  pop {r3, r4, r5, pc}
 *   0x08008696  ldr r1, [pc, #0x18]
 *   0x08008698  movs r2, #0x20
 *   0x0800869a  b #0x8008674
 *   0x0800869c  mov.w r0, #-1
 *   0x080086a0  b #0x8008694
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08008b1c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08008b38(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_08008658"), used))
uint32_t boot_08008658(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08008658;
L08008658:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 == 0) goto L0800869c;
L0800865e:
    { int64_t _d = (int64_t)(r1) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000001u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r5 = r0 + 0x00000044u;
    if (fZ) goto L08008670;
L08008666:
    { int64_t _d = (int64_t)(r1) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r1) ^ (0x00000002u)) & ((r1) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (fZ) goto L08008696;
L0800866a:
    r1 = 0x04006EACu;
    r2 = 0x00000014u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08008674;
L08008670:
    r1 = 0x04006EC0u;
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
L08008674:
    r0 = ext_08008b1c(r0, r1, r2, r3);
    r2 = 0x00000040u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r5;
    r0 = ext_08008b38(r0, r1, r2, r3);
    r2 = 0x04021A70u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000001u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 196)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 64)) = (uint32_t)r0;
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 200)) = (uint32_t)r0;
    *(uint8_t *)(((uint8_t *)(uintptr_t)r2)) = (uint8_t)r1;
L08008694:
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L08008696:
    r1 = 0x04006EE0u;
    r2 = 0x00000020u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L08008674;
L0800869c:
    r0 = 0xFFFFFFFFu;
    goto L08008694;
    return r0;
}
