/*
 * fn_08342ea8 — S865 CM4 image, flash 0x08342EA8, 62 bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend) from
 * the original:
 *   0x08342ea8  push {r4, lr}
 *   0x08342eaa  mov r4, lr
 *   0x08342eac  mrs r3, basepri_max
 *   0x08342eb0  cmp r3, #0x10
 *   0x08342eb2  str r3, [r0]
 *   0x08342eb4  beq #0x8342ee2
 *   0x08342eb6  movs r3, #0x10
 *   0x08342eb8  msr basepri, r3
 *   0x08342ebc  dmb sy
 *   0x08342ec0  isb sy
 *   0x08342ec4  ldr r0, [r0]
 *   0x08342ec6  cbnz r0, #0x8342ee2
 *   0x08342ec8  bl #0x8344220
 *   0x08342ecc  cmp r0, #2
 *   0x08342ece  bne #0x8342ee2
 *   0x08342ed0  ldr r0, [pc, #0x14]
 *   0x08342ed2  bl #0x83462e8
 *   0x08342ed6  ldr r3, [pc, #0x14]
 *   0x08342ed8  ldr r2, [r3, #0x18]
 *   0x08342eda  ldr r3, [pc, #0x14]
 *   0x08342edc  str r2, [r3]
 *   0x08342ede  ldr r3, [pc, #0x14]
 *   0x08342ee0  str r4, [r3]
 *   0x08342ee2  movs r0, #0
 *   0x08342ee4  pop {r4, pc}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08344220(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083462e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08342ea8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4 = *(volatile uint32_t *)(uintptr_t)0x50000000u;
    uint32_t r5 = *(volatile uint32_t *)(uintptr_t)0x50000004u;
    uint32_t r6 = *(volatile uint32_t *)(uintptr_t)0x50000008u;
    uint32_t r7 = *(volatile uint32_t *)(uintptr_t)0x5000000cu;
    uint32_t r8 = *(volatile uint32_t *)(uintptr_t)0x50000010u;
    uint32_t r9 = *(volatile uint32_t *)(uintptr_t)0x50000014u;
    uint32_t r10 = *(volatile uint32_t *)(uintptr_t)0x50000018u;
    uint32_t r11 = *(volatile uint32_t *)(uintptr_t)0x5000001cu;
    uint32_t r12 = *(volatile uint32_t *)(uintptr_t)0x50000020u;
    uint32_t lr_ = *(volatile uint32_t *)(uintptr_t)0x50000024u, _res = 0;
    uintptr_t _ea = 0; (void)_ea;
    int fN = 0, fZ = 0, fC = 0, fV = 0;
    int fpN = 0, fpZ = 0, fpC = 0, fpV = 0;
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    (void)_frame; (void)lr_;
    goto L08342ea8;
L08342ea8:
    *(uint32_t *)(_frame + 1016) = r4;
    *(uint32_t *)(_frame + 1020) = lr_;
    r4 = lr_;
    r3 = 0; /* mrs basepri_max: modelled 0 */
    { int64_t _d = (int64_t)(r3) - (0x00000010u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r3) ^ (0x00000010u)) & ((r3) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0)) = (uint32_t)r3;
    if (fZ) goto L08342ee2;
L08342eb6:
    r3 = 0x00000010u;
    _res = r3;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    /* msr basepri, r3 (modelled no-op) */
    /* dmb (no observable effect in model) */
    /* isb (no observable effect in model) */
    r0 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r0));
    if (r0 != 0) goto L08342ee2;
L08342ec8:
    r0 = ext_08344220(r0, r1, r2, r3);
    { int64_t _d = (int64_t)(r0) - (0x00000002u);
      _res = (uint32_t)_d; fC = (_d >= 0);
      fV = (int)((((r0) ^ (0x00000002u)) & ((r0) ^ _res)) >> 31) & 1; }
    fN = (int)(_res >> 31); fZ = (_res == 0);
    if (!fZ) goto L08342ee2;
L08342ed0:
    r0 = 0xAAAAFFFFu;
    r0 = ext_083462e8(r0, r1, r2, r3);
    r3 = 0xA2130200u;
    r2 = *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3 + 24));
    r3 = 0x040244E0u;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r2;
    r3 = 0x040244DCu;
    *(volatile uint32_t *)(((uint8_t *)(uintptr_t)r3)) = (uint32_t)r4;
L08342ee2:
    r0 = 0x00000000u;
    _res = r0;
    fN = (int)(_res >> 31); fZ = (_res == 0);
    r4 = *(uint32_t *)(_frame + 1016);
    return r0;
    return r0;
}
