/*
 * func_0828be3c — S865 CM4 image, flash 0x0828BE3C, 68 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828be3c  push {r3, r4, r5, lr}
 *   0x0828be3e  ldr r1, [pc, #0x40]
 *   0x0828be40  mov.w r2, #0x126
 *   0x0828be44  mov r5, r0
 *   0x0828be46  movs r0, #8
 *   0x0828be48  bl #0x82828f4
 *   0x0828be4c  ldr r1, [pc, #0x34]
 *   0x0828be4e  mov r4, r0
 *   0x0828be50  mov r3, r0
 *   0x0828be52  movs r2, #1
 *   0x0828be54  ldr r0, [pc, #0x30]
 *   0x0828be56  bl #0x81fc2e4
 *   0x0828be5a  cbz r4, #0x828be76
 *   0x0828be5c  movs r2, #0x68
 *   0x0828be5e  movs r1, #0
 *   0x0828be60  mov r0, r4
 *   0x0828be62  bl #0x828380c
 *   0x0828be66  movs r3, #0
 *   0x0828be68  strb r3, [r4, #0x1d]
 *   0x0828be6a  strb r3, [r4, #0x1e]
 *   0x0828be6c  cbnz r5, #0x828be7a
 *   0x0828be6e  movs r3, #1
 *   0x0828be70  strb r3, [r4, #0x1c]
 *   0x0828be72  ldr r3, [pc, #0x18]
 *   0x0828be74  str r3, [r4, #0x28]
 *   0x0828be76  mov r0, r4
 *   0x0828be78  pop {r3, r4, r5, pc}
 *   0x0828be7a  strb r3, [r4, #0x1c]
 *   0x0828be7c  ldr r3, [pc, #0x10]
 *   0x0828be7e  b #0x828be74
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828be3c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828be3c;
L0828be3c:
    *(uint32_t *)(_frame + 1008) = r3;
    *(uint32_t *)(_frame + 1012) = r4;
    *(uint32_t *)(_frame + 1016) = r5;
    *(uint32_t *)(_frame + 1020) = lr_;
    r1 = 0x0832DAE3u;
    r2 = 0x00000126u;
    r5 = r0;
    r0 = 0x00000008u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082828f4(r0, r1, r2, r3);
    r1 = 0x0602FE22u;
    r4 = r0;
    r3 = r0;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = 0x0832D44Fu;
    r0 = ext_081fc2e4(r0, r1, r2, r3);
    if (r4 == 0) goto L0828be76;
L0828be5c:
    r2 = 0x00000068u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = r4;
    r0 = ext_0828380c(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 29)) = (uint8_t)r3;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 30)) = (uint8_t)r3;
    if (r5 != 0) goto L0828be7a;
L0828be6e:
    r3 = 0x00000001u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint8_t)r3;
    r3 = 0x0828A3DDu;
L0828be74:
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r4 + 40)) = (uint32_t)r3;
L0828be76:
    r0 = r4;
    r3 = *(uint32_t *)(_frame + 1008);
    r4 = *(uint32_t *)(_frame + 1012);
    r5 = *(uint32_t *)(_frame + 1016);
    return r0;
L0828be7a:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 28)) = (uint8_t)r3;
    r3 = 0x0828ACD9u;
    goto L0828be74;
    return r0;
}
