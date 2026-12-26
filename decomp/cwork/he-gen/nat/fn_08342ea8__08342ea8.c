/*
 * fn_08342ea8 — S865 CM4 image, flash 0x08342EA8, 62 bytes.
 * GENERATED candidate (tools/gen_band.py, nat backend) from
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
uint32_t ext_08344220(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083462e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08342ea8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t t1;
    uint32_t m2;
    uint32_t c3;
    uint32_t c4;
    uint32_t t5;
    *(uint32_t *)(((uint8_t *)(uintptr_t)a0)) = (uint32_t)0;
    if (0 == 0x00000010u) {
        return 0x00000000u;
    }
    t1 = *(uint32_t *)(((uint8_t *)(uintptr_t)a0));
    if (t1 != 0) {
        return 0x00000000u;
    }
    m2 = 0x00000010u;
    c3 = ext_08344220(t1, a1, a2, m2);
    if (c3 != 0x00000002u) {
        return 0x00000000u;
    }
    c4 = ext_083462e8(0xAAAAFFFFu, a1, a2, m2);
    t5 = *(uint32_t *)(((uint8_t *)(uintptr_t)0xA2130200u + 24));
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x040244E0u)) = (uint32_t)t5;
    *(uint32_t *)(((uint8_t *)(uintptr_t)0x040244DCu)) = (uint32_t)0;
    return 0x00000000u;
}
