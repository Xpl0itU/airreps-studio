/*
 * func_0827522c — S865 CM4 image, flash 0x0827522C, 60 bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
 *   0x0827522c  push {r0, r1, r4, lr}
 *   0x0827522e  mov r4, r0
 *   0x08275230  cbz r0, #0x8275236
 *   0x08275232  ldrb r3, [r0, #0x1f]
 *   0x08275234  cbnz r3, #0x8275246
 *   0x08275236  ldr r2, [pc, #0x30]
 *   0x08275238  movw r3, #0x2a5
 *   0x0827523c  add.w r1, r2, #0x51
 *   0x08275240  movs r0, #0
 *   0x08275242  bl #0x81fc7fc
 *   0x08275246  ldrb r3, [r4, #0x1f]
 *   0x08275248  ldr r1, [pc, #0x20]
 *   0x0827524a  ldr r0, [pc, #0x24]
 *   0x0827524c  str r4, [sp]
 *   0x0827524e  movs r2, #2
 *   0x08275250  bl #0x81fc33c
 *   0x08275254  bl #0x82832d0
 *   0x08275258  ldrb r3, [r4, #0x1f]
 *   0x0827525a  subs r3, #1
 *   0x0827525c  strb r3, [r4, #0x1f]
 *   0x0827525e  bl #0x82832ec
 *   0x08275262  movs r0, #0
 *   0x08275264  add sp, #8
 *   0x08275266  pop {r4, pc}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc33c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082832ec(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0827522c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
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
    goto L0827522c;
L0827522c:
    *(uint32_t *)(_frame + 1008) = r0;
    *(uint32_t *)(_frame + 1012) = r1;
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = r0;
    if (r0 == 0) goto L08275236;
L08275232:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r0 + 31));
    if (r3 != 0) goto L08275246;
L08275236:
    r2 = 0x060D7681u;
    r3 = 0x02A5u;
    r1 = r2 + 0x00000051u;
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc7fc(r0, r1, r2, r3);
L08275246:
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    r1 = 0x06045007u;
    r0 = 0x0830F803u;
    *(volatile uint32_t *)((_frame + 1008)) = (uint32_t)r4;
    r2 = 0x00000002u;
    _res = r2;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r0 = ext_081fc33c(r0, r1, r2, r3);
    r0 = ext_082832d0(r0, r1, r2, r3);
    r3 = *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31));
    { int64_t _d = (int64_t)(r3) - (0x00000001u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000001u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r3 = _res;
    *(volatile uint8_t *)(((uint8_t *)(uintptr_t)r4 + 31)) = (uint8_t)r3;
    r0 = ext_082832ec(r0, r1, r2, r3);
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
