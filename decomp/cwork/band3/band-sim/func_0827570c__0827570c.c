/*
 * func_0827570c — S865 CM4 image, flash 0x0827570C, 128 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
 *   0x0827570c  push {r4, r5, r6, lr}
 *   0x0827570e  mov r5, r1
 *   0x08275710  mov r4, r0
 *   0x08275712  cbnz r0, #0x8275722
 *   0x08275714  ldr r2, [pc, #0x74]
 *   0x08275716  movw r3, #0x371
 *   0x0827571a  add.w r1, r2, #0x51
 *   0x0827571e  bl #0x81fc7fc
 *   0x08275722  ldr r1, [pc, #0x6c]
 *   0x08275724  ldr r0, [pc, #0x6c]
 *   0x08275726  ldr r6, [pc, #0x70]
 *   0x08275728  mov r3, r5
 *   0x0827572a  movs r2, #1
 *   0x0827572c  bl #0x81fc33c
 *   0x08275730  mov r0, r4
 *   0x08275732  bl #0x82953fc
 *   0x08275736  cbnz r0, #0x827574a
 *   0x08275738  mov r0, r4
 *   0x0827573a  bl #0x8295434
 *   0x0827573e  mov r1, r0
 *   0x08275740  cbnz r0, #0x827574a
 *   0x08275742  strb.w r0, [r6, #0x1c1]
 *   0x08275746  bl #0x827117c
 *   0x0827574a  mov r0, r4
 *   0x0827574c  bl #0x827801c
 *   0x08275750  movs r3, #2
 *   0x08275752  strh r3, [r4, #0x14]
 *   0x08275754  mov r1, r5
 *   0x08275756  mov r0, r4
 *   0x08275758  bl #0x827a8a0
 *   0x0827575c  mov r1, r5
 *   0x0827575e  mov r0, r4
 *   0x08275760  bl #0x827a830
 *   0x08275764  mov r1, r5
 *   0x08275766  mov r0, r4
 *   0x08275768  bl #0x82756cc
 *   0x0827576c  movs r3, #0
 *   0x0827576e  strh r3, [r4, #0x14]
 *   0x08275770  add.w r1, r4, #0x23
 *   0x08275774  ldrh r3, [r4, #0x16]
 *   0x08275776  ldr r0, [pc, #0x24]
 *   0x08275778  strh.w r3, [r6, #0x1ca]
 *   0x0827577c  movs r2, #6
 *   0x0827577e  bl #0x8309de0
 *   0x08275782  mov r0, r4
 *   0x08275784  pop.w {r4, r5, r6, lr}
 *   0x08275788  b.w #0x827502c
 * Proof decides: this file converts nothing until ae2_probe.py
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827117c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082756cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827801c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a830(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a8a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082953fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08295434(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827570c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827570c;
L0827570c:
    *(uint32_t *)(_frame + 1008) = r4;
    *(uint32_t *)(_frame + 1012) = r5;
    *(uint32_t *)(_frame + 1016) = r6;
    *(uint32_t *)(_frame + 1020) = lr_;
    r5 = r1;
    r4 = r0;
    if (r0 != 0) goto L08275722;
L08275714:
    r2 = 0x060D77E6u;
    r3 = 0x0371u;
    r1 = r2 + 0x00000051u;
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08275722:
    r1 = 0x0604BD5Bu;
    r0 = 0x0830F803u;
    r6 = 0x14241518u;
    r3 = r5;
    r2 = 0x00000001u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = r4;
    r0 = ext_082953fc(r0, r1, r2, r3);
    if (r0 != 0) goto L0827574a;
L08275738:
    r0 = r4;
    r0 = ext_08295434(r0, r1, r2, r3);
    r1 = r0;
    if (r0 != 0) goto L0827574a;
L08275742:
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r6 + 449)) = (uint8_t)r0;
    r0 = ext_0827117c(r0, r1, r2, r3);
L0827574a:
    r0 = r4;
    r0 = ext_0827801c(r0, r1, r2, r3);
    r3 = 0x00000002u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r1 = r5;
    r0 = r4;
    r0 = ext_0827a8a0(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4;
    r0 = ext_0827a830(r0, r1, r2, r3);
    r1 = r5;
    r0 = r4;
    r0 = ext_082756cc(r0, r1, r2, r3);
    r3 = 0x00000000u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 20)) = (uint16_t)r3;
    r1 = r4 + 0x00000023u;
    r3 = *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r4 + 22));
    r0 = 0x142416DCu;
    *(volatile uint16_t *)(((uint8_t *)(uintptr_t)r6 + 458)) = (uint16_t)r3;
    r2 = 0x00000006u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_08309de0(r0, r1, r2, r3);
    r0 = r4;
    r4 = *(uint32_t *)(_frame + 1008);
    r5 = *(uint32_t *)(_frame + 1012);
    r6 = *(uint32_t *)(_frame + 1016);
    lr_ = *(uint32_t *)(_frame + 1020);
    return r0;
    return r0;
}
