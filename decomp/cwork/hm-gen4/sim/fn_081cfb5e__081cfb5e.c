/*
 * fn_081cfb5e — S865 CM4 image, flash 0x081CFB5E, 812 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x081cfb5e  movs r0, #0
 *   0x081cfb60  b.w #0x81cfe74
 *   0x081cfe74  ldr r3, [pc, #0x14]
 *   0x081cfe76  cbnz r0, #0x81cfe86
 *   0x081cfe78  ldr r3, [r3, #0x1c]
 *   0x081cfe7a  tst.w r3, #0x1000100
 *   0x081cfe7e  ite ne
 *   0x081cfe80  movs r0, #1
 *   0x081cfe82  movs r0, #0
 *   0x081cfe84  bx lr
 *   0x081cfe86  ldr r3, [r3, #0x4c]
 *   0x081cfe88  b #0x81cfe7a
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081cfb5e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L081cfb5e;
L081cfb5e:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    goto L081cfe74;
L081cfe74:
    r3 = 0xA2090000u;
    if (r0 != 0) goto L081cfe86;
L081cfe78:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 28));
L081cfe7a:
    _res = (r3 & 0x01000100u);
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* ite: IT block — the arm conditions below evaluate against the live flags (Task DY) */
    if (!fZ) {
        r0 = 0x00000001u;
    }
    if (fZ) {
        r0 = 0x00000000u;
    }
    return r0;
L081cfe86:
    r3 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 76));
    goto L081cfe7a;
    return r0;
}
