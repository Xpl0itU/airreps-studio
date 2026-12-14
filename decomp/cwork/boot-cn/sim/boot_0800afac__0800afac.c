/*
 * boot_0800afac — boot region, flash 0x0800AFAC, 76 bytes.
 * GENERATED candidate (Task CN, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x0800afac  push {r0, r1, r4, lr}
 *   0x0800afae  ldr.w r3, [r0, #0xb0]
 *   0x0800afb2  mov r4, r0
 *   0x0800afb4  ldrb r1, [r3, #3]
 *   0x0800afb6  ldrh.w r0, [r0, #0xc6]
 *   0x0800afba  bl #0x800b684
 *   0x0800afbe  ldrb.w r3, [r4, #0xc0]
 *   0x0800afc2  ldr r4, [pc, #0x30]
 *   0x0800afc4  cbz r3, #0x800afe8
 *   0x0800afc6  movs r3, #0
 *   0x0800afc8  add r1, sp, #4
 *   0x0800afca  movs r0, #1
 *   0x0800afcc  str r3, [sp, #4]
 *   0x0800afce  bl #0x800c0e0
 *   0x0800afd2  ldr r3, [sp, #4]
 *   0x0800afd4  str.w r3, [r4, #0x680]
 *   0x0800afd8  movs r0, #0x1e
 *   0x0800afda  bl #0x800b8d4
 *   0x0800afde  movs r3, #0
 *   0x0800afe0  strb.w r3, [r4, #0x684]
 *   0x0800afe4  add sp, #8
 *   0x0800afe6  pop {r4, pc}
 *   0x0800afe8  add.w r1, r4, #0x680
 *   0x0800afec  movs r0, #1
 *   0x0800afee  bl #0x800c0e0
 *   0x0800aff2  b #0x800afd8
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800b684(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800b8d4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0800c0e0(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800afac"), used))
uint32_t boot_0800afac(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    goto L0800afac;
L0800afac:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0 + 176));
    r4 = r0;
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 3));
    r0 = *(uint16_t *)(((uint8_t *)(uintptr_t)r0 + 198));
    r0 = ext_0800b684(r0, r1, r2, r3);
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 192));
    r4 = 0x04015000u;
    if (r3 == 0) goto L0800afe8;
L0800afc6:
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 1008) + 0x00000004u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint32_t *)((_frame + 1012)) = (uint32_t)r3;
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    r3 = *(uint32_t *)((_frame + 1012));
    *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 1664)) = (uint32_t)r3;
L0800afd8:
    r0 = 0x0000001Eu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800b8d4(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(uint8_t *)(((uint8_t *)(uintptr_t)r4 + 1668)) = (uint8_t)r3;
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800afe8:
    r1 = r4 + 0x00000680u;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0800c0e0(r0, r1, r2, r3);
    goto L0800afd8;
    return r0;
}
