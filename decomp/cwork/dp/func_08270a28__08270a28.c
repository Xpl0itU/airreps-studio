/*
 * func_08270a28 — S865 CM4 image, flash 0x08270A28, 70 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x08270a28  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x08270a2a  mov r6, r0
 *   0x08270a2c  mov r4, r1
 *   0x08270a2e  cbz r1, #0x8270a6a
 *   0x08270a30  ldr r1, [pc, #0x3c]
 *   0x08270a32  movs r2, #0x80
 *   0x08270a34  movs r0, #0xb
 *   0x08270a36  bl #0x82828f4
 *   0x08270a3a  mov r5, r0
 *   0x08270a3c  cbnz r0, #0x8270a50
 *   0x08270a3e  ldr r2, [pc, #0x34]
 *   0x08270a40  movs r3, #0x82
 *   0x08270a42  add.w r1, r2, #0x4c
 *   0x08270a46  bl #0x81fc7fc
 *   0x08270a4a  mov r0, r5
 *   0x08270a4c  add sp, #0x10
 *   0x08270a4e  pop {r4, r5, r6, pc}
 *   0x08270a50  ldrh r3, [r4, #0xa]
 *   0x08270a52  strh r3, [r0, #0x24]
 *   0x08270a54  strd r0, r4, [sp, #8]
 *   0x08270a58  movs r3, #0x1f
 *   0x08270a5a  mov r1, sp
 *   0x08270a5c  movs r0, #0x20
 *   0x08270a5e  str r6, [sp]
 *   0x08270a60  strh.w r3, [sp, #4]
 *   0x08270a64  bl #0x827cbd8
 *   0x08270a68  b #0x8270a4a
 *   0x08270a6a  mov r0, r1
 *   0x08270a6c  b #0x8270a4c
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827cbd8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_08270a28(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L08270a28;
L08270a28:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r6 = r0;
    r4 = r1;
    if (r1 == 0) goto L08270a6a;
L08270a30:
    r1 = 0x0832C319u;
    r2 = 0x00000080u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0000000Bu;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r5 = r0;
    if (r0 != 0) goto L08270a50;
L08270a3e:
    r2 = 0x060D53AAu;
    r3 = 0x00000082u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = r2 + 0x0000004Cu;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08270a4a:
    r0 = r5;
L08270a4c:
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
L08270a50:
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 10));
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r0 + 36)) = (uint16_t)r3;
    *(volatile uint32_t *)((_frame + 1000)) = r0;
    *(volatile uint32_t *)((uint8_t *)((_frame + 1000)) + 4) = r4;
    r3 = 0x0000001Fu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = (uint32_t)(uintptr_t)(_frame + 992);
    r0 = 0x00000020u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r6;
    *(volatile uint16_t *)((_frame + 996)) = (uint16_t)r3;
    r0 = ext_0827cbd8(r0, r1, r2, r3);
    goto L08270a4a;
L08270a6a:
    r0 = r1;
    goto L08270a4c;
    return r0;
}
