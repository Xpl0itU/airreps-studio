/*
 * boot_0800ac48 — boot region, flash 0x0800AC48, 40 bytes.
 * GENERATED candidate (Task CN, gen_bootregion_ce.py / gen_band.py sim backend:
 * register-file simulation) from the original:
 *   0x0800ac48  push {r4, lr}
 *   0x0800ac4a  ldr.w r3, [r0, #0xb0]
 *   0x0800ac4e  ldrb r1, [r3, #0x11]
 *   0x0800ac50  mov r4, r0
 *   0x0800ac52  cbz r1, #0x800ac6a
 *   0x0800ac54  bl #0x800b7c8
 *   0x0800ac58  ldr.w r3, [r4, #0xac]
 *   0x0800ac5c  ldrb r3, [r3, #7]
 *   0x0800ac5e  tst r0, r3
 *   0x0800ac60  ite ne
 *   0x0800ac62  mov.w r0, #-1
 *   0x0800ac66  movs r0, #0
 *   0x0800ac68  pop {r4, pc}
 *   0x0800ac6a  mov r0, r1
 *   0x0800ac6c  b #0x800ac68
 * Proof decides: this file converts nothing until bootregion_probe.py records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0800b7c8(uint32_t, uint32_t, uint32_t, uint32_t);
__attribute__((section(".text.func_0800ac48"), used))
uint32_t boot_0800ac48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    int _itfN = 0, _itfZ = 0, _itfC = 0, _itfV = 0;
    uint8_t _frame[2048];
    (void)_frame; (void)lr_;
    for (int _k = 0; _k < 2048; _k++) _frame[_k] = (uint8_t)((_k - 1024) & 0xFF);
    goto L0800ac48;
L0800ac48:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r0 + 176));
    r1 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 17));
    r4 = r0;
    if (r1 == 0) goto L0800ac6a;
L0800ac54:
    r0 = ext_0800b7c8(r0, r1, r2, r3);
    r3 = *(uint32_t *)(((uint8_t *)(uintptr_t)r4 + 172));
    r3 = *(uint8_t *)(((uint8_t *)(uintptr_t)r3 + 7));
    _res = (r0 & r3);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    _itfN = fN; _itfZ = fZ; _itfC = fC; _itfV = fV;
    if (!fZ) {
        r0 = 0xFFFFFFFFu;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
L0800ac68:
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
L0800ac6a:
    r0 = r1;
    goto L0800ac68;
    return r0;
}
