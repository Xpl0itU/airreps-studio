/*
 * func_0828d724 — S865 CM4 image, flash 0x0828D724, 72 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0828d724  push {r0, r1, r2, r3, r4, r5, r6, lr}
 *   0x0828d726  mov r5, r1
 *   0x0828d728  movs r2, #0x50
 *   0x0828d72a  ldr r1, [pc, #0x40]
 *   0x0828d72c  mov r6, r0
 *   0x0828d72e  bl #0x82828f4
 *   0x0828d732  mov r4, r0
 *   0x0828d734  cbz r0, #0x828d73e
 *   0x0828d736  mov r2, r5
 *   0x0828d738  movs r1, #0
 *   0x0828d73a  bl #0x82665c0
 *   0x0828d73e  movs r3, #0x94
 *   0x0828d740  movs r2, #0xa0
 *   0x0828d742  strd r3, r2, [sp, #4]
 *   0x0828d746  movs r3, #0x2c
 *   0x0828d748  str r3, [sp]
 *   0x0828d74a  ldr r1, [pc, #0x24]
 *   0x0828d74c  ldr r0, [pc, #0x24]
 *   0x0828d74e  movs r3, #0x60
 *   0x0828d750  movs r2, #4
 *   0x0828d752  bl #0x81fc310
 *   0x0828d756  strd r5, r4, [sp]
 *   0x0828d75a  ldr r1, [pc, #0x1c]
 *   0x0828d75c  ldr r0, [pc, #0x14]
 *   0x0828d75e  mov r3, r6
 *   0x0828d760  movs r2, #3
 *   0x0828d762  bl #0x81fc310
 *   0x0828d766  mov r0, r4
 *   0x0828d768  add sp, #0x10
 *   0x0828d76a  pop {r4, r5, r6, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082828f4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0828d724(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0828d724;
L0828d724:
    *(uint32_t *)(_frame + 992) = r0;
    *(uint32_t *)(_frame + 996) = r1;
    *(uint32_t *)(_frame + 1000) = r2;
    *(uint32_t *)(_frame + 1004) = r3;
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r2 = 0x00000050u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r1 = 0x0832DDD8u;
    r6 = r0;
    r0 = ext_082828f4(r0, r1, r2, r3);
    r4 = r0;
    if (r0 == 0) goto L0828d73e;
L0828d736:
    r2 = r5;
    r1 = 0x00000000u;
    _res = r1;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_082665c0(r0, r1, r2, r3);
L0828d73e:
    r3 = 0x00000094u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x000000A0u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 996)) = r3;
    *(volatile uint32_t *)((uint8_t *)((_frame + 996)) + 4) = r2;
    r3 = 0x0000002Cu;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)((_frame + 992)) = (uint32_t)r3;
    r1 = 0x0603652Au;
    r0 = 0x0830F7CEu;
    r3 = 0x00000060u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r2 = 0x00000004u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    *(volatile uint32_t *)((_frame + 992)) = r5;
    *(volatile uint32_t *)((uint8_t *)((_frame + 992)) + 4) = r4;
    r1 = 0x060364D3u;
    r0 = 0x0830F7CEu;
    r3 = r6;
    r2 = 0x00000003u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc310(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
