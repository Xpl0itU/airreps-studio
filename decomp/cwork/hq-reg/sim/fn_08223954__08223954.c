/*
 * fn_08223954 — S865 CM4 image, flash 0x08223954, 74 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08223954  push {r4, r5, r6, r7, lr}
 *   0x08223956  sub sp, #0x14
 *   0x08223958  movs r4, #0
 *   0x0822395a  ldrb.w r6, [sp, #0x2c]
 *   0x0822395e  str r4, [sp, #0xc]
 *   0x08223960  mov r7, r0
 *   0x08223962  strh.w r3, [sp, #0xc]
 *   0x08223966  movs r0, #1
 *   0x08223968  ldrb.w r3, [sp, #0x28]
 *   0x0822396c  ldrb.w r5, [sp, #0x30]
 *   0x08223970  strb.w r3, [sp, #0xe]
 *   0x08223974  strd r4, r4, [sp, #4]
 *   0x08223978  strb.w r0, [sp, #4]
 *   0x0822397c  strb.w r7, [sp, #6]
 *   0x08223980  strh.w r1, [sp, #8]
 *   0x08223984  strb.w r2, [sp, #0xa]
 *   0x08223988  cbz r6, #0x8223990
 *   0x0822398a  add r1, sp, #4
 *   0x0822398c  bl #0x822345c
 *   0x08223990  cbz r5, #0x822399a
 *   0x08223992  add r1, sp, #4
 *   0x08223994  movs r0, #2
 *   0x08223996  bl #0x822345c
 *   0x0822399a  add sp, #0x14
 *   0x0822399c  pop {r4, r5, r6, r7, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0822345c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08223954(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08223954;
L08223954:
    *(uint32_t *)(_frame + 1004) = r4;
    *(uint32_t *)(_frame + 1008) = r5;
    *(uint32_t *)(_frame + 1012) = r6;
    *(uint32_t *)(_frame + 1016) = r7;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = 0x00000000u;
    _res = r4;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r6 = *(volatile uint8_t *)((_frame + 1028));
    *(volatile uint32_t *)((_frame + 996)) = (uint32_t)r4;
    r7 = r0;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r3;
    r0 = 0x00000001u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = *(volatile uint8_t *)((_frame + 1024));
    r5 = *(volatile uint8_t *)((_frame + 1032));
    *(volatile uint8_t *)((_frame + 998)) = (uint8_t)r3;
    *(volatile uint32_t *)((_frame + 988)) = r4;
    *(volatile uint32_t *)((uint8_t *)((_frame + 988)) + 4) = r4;
    *(volatile uint8_t *)((_frame + 988)) = (uint8_t)r0;
    *(volatile uint8_t *)((_frame + 990)) = (uint8_t)r7;
    *(volatile uint16_t *)((_frame + 992)) = (uint16_t)r1;
    *(volatile uint8_t *)((_frame + 994)) = (uint8_t)r2;
    if (r6 == 0) goto L08223990;
L0822398a:
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = ext_0822345c(r0, r1, r2, r3);
L08223990:
    if (r5 == 0) goto L0822399a;
L08223992:
    r1 = (uint32_t)(uintptr_t)(_frame + 984) + 0x00000004u;
    r0 = 0x00000002u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_0822345c(r0, r1, r2, r3);
L0822399a:
    r4 = *(uint32_t *)(_frame + 1004);
    r5 = *(uint32_t *)(_frame + 1008);
    r6 = *(uint32_t *)(_frame + 1012);
    r7 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
