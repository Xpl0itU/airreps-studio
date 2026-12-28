/*
 * app_fn_0829B2B0 -- S865 stock function at 0x0829b2b0.
 *
 * Task IJ6 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. A peripheral bring-up blob:
 * two ext_08309c10 calls, then a long straight-line series
 * of constant stores (several values derived by the
 * render's own constant arithmetic, kept in expression
 * form) across the 0xB10002xx / 0xB1008xxx register
 * blocks, three read-modify-write bit updates, and a
 * closing ext_081fd314 call whose result is returned.
 * All entry parameters are overwritten before they are
 * read.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ6 / adjudication-ij6.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd314(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309c10(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_0829b2b0(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
    (void)arg0; (void)arg1; (void)arg2; (void)arg3;
    *(volatile uint32_t *)(uintptr_t)0xB0010112u |= 0x00400000u;
    ext_08309c10(0x15Au, 0x40u, 0xB0010112u,
                 *(volatile uint32_t *)(uintptr_t)0xB0010112u);
    ext_08309c10(0x184u, 0x2Au, 0xB0010112u,
                 *(volatile uint32_t *)(uintptr_t)0xB0010112u);
    *(volatile uint32_t *)(uintptr_t)0xB1000254u = 0x1F041805u;
    *(volatile uint32_t *)(uintptr_t)(0xB1000254u + 4) = 0x00031D00u;
    *(volatile uint32_t *)(uintptr_t)(0xB1000254u + 8) =
        0x00031D00u + 0x01000000u + 0x1Fu;
    *(volatile uint32_t *)(uintptr_t)0xB1008000u = 0x00660094u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008000u + 4) = 0x00060032u;
    *(volatile uint32_t *)(uintptr_t)0xB1008008u = 0x00F600C6u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008008u + 248) = 0x00660094u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008008u + 252) = 0x00060032u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008008u + 256) = 0x00F600C6u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008008u + 504) = 0x00660094u;
    *(volatile uint32_t *)(uintptr_t)0xB1008204u = 0x00060032u;
    *(volatile uint32_t *)(uintptr_t)0xB1008208u = 0x00F600C6u;
    uint32_t d2 = 0xB1008208u - 0x5C800000u - 0x001BE000u - 0x00000E85u;
    *(volatile uint32_t *)(uintptr_t)0xB100800Cu = d2;
    d2 = d2 + 0x10000000u + 0x000C1000u + 0x211u;
    *(volatile uint32_t *)(uintptr_t)(0xB100800Cu + 4) = d2;
    uint32_t q1 = 0xB1008204u - 0x4C800000u - 0x000FE000u - 0x00000D5Fu;
    *(volatile uint32_t *)(uintptr_t)(0xB100800Cu + 8) = 0x54648364u;
    *(volatile uint32_t *)(uintptr_t)(0xB100800Cu + 12) = 0x003A543Au;
    uint32_t v0 = 0xB1008008u - 0x4C800000u - 0x000FD000u - 0x00000A7Bu;
    *(volatile uint32_t *)(uintptr_t)(0xB100800Cu + 16) = q1;
    *(volatile uint32_t *)(uintptr_t)0xB1008020u = 0x0049003Au;
    *(volatile uint32_t *)(uintptr_t)(0xB1008020u + 4) = 0x5464937Du;
    *(volatile uint32_t *)(uintptr_t)(0xB1008020u + 8) = v0;
    *(volatile uint32_t *)(uintptr_t)(0xB1008020u + 12) = 0x54647D64u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008020u + 16) = 0x003A543Au;
    *(volatile uint32_t *)(uintptr_t)0xB1008034u = 0x64708DA5u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008034u + 4) = 0x0049003Au;
    *(volatile uint32_t *)(uintptr_t)(0xB1008034u + 8) = 0x5464937Du;
    *(volatile uint32_t *)(uintptr_t)(0xB1008034u + 12) = v0;
    *(volatile uint32_t *)(uintptr_t)(0xB1008034u + 16) = 0x54647D64u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008034u + 20) = 0x003A543Au;
    *(volatile uint32_t *)(uintptr_t)(0xB1008034u + 24) = 0x64708DA5u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008034u + 28) = 0x0049003Au;
    *(volatile uint32_t *)(uintptr_t)(0xB1008034u + 216) = 0x5464937Du;
    *(volatile uint32_t *)(uintptr_t)(0xB1008034u + 220) = v0;
    *(volatile uint32_t *)(uintptr_t)(0xB1008034u + 224) = 0x54647D64u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008034u + 228) = 0x003A543Au;
    *(volatile uint32_t *)(uintptr_t)(0xB1008034u + 232) = 0x64708DA5u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008034u + 236) = 0x0049003Au;
    *(volatile uint32_t *)(uintptr_t)(0xB1008034u + 472) = 0x5464937Du;
    *(volatile uint32_t *)(uintptr_t)0xB1008210u = v0;
    *(volatile uint32_t *)(uintptr_t)(0xB1008210u + 4) = 0x54647D64u;
    *(volatile uint32_t *)(uintptr_t)0xB1008218u = 0x003A543Au;
    *(volatile uint32_t *)(uintptr_t)(0xB1008218u + 4) = 0x64708DA5u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008218u + 8) = 0x0049003Au;
    *(volatile uint32_t *)(uintptr_t)(0xB1008218u + 12) = 0x545C937Du;
    *(volatile uint32_t *)(uintptr_t)(0xB1008218u + 16) = v0;
    *(volatile uint32_t *)(uintptr_t)0xB100822Cu = 0x545C7D5Cu;
    *(volatile uint32_t *)(uintptr_t)(0xB100822Cu + 4) = 0x003A543Au;
    *(volatile uint32_t *)(uintptr_t)0xB1008234u = 0x64708DA5u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008234u + 4) = 0x0049003Au;
    uint32_t d3 = 0x0049003Au + 0x1CE00000u + 0x000B3000u + 2u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008234u - 0x1C8u) = d3;
    uint32_t d2b = 0x00140030u;
    *(volatile uint32_t *)(uintptr_t)0xB1008070u = d2b;
    *(volatile uint32_t *)(uintptr_t)(0xB1008070u + 124) = d3;
    *(volatile uint32_t *)(uintptr_t)0xB10080F0u = d2b;
    d3 = 0x1034303Cu;
    *(volatile uint32_t *)(uintptr_t)(0xB1008070u + 116) = d3;
    *(volatile uint32_t *)(uintptr_t)(0xB1008070u + 120) = d2b;
    *(volatile uint32_t *)(uintptr_t)(0xB1008070u + 252) = d3;
    *(volatile uint32_t *)(uintptr_t)(0xB1008070u + 256) = d2b;
    *(volatile uint32_t *)(uintptr_t)0xB100826Cu = d3;
    d2b = 0x000C0030u;
    *(volatile uint32_t *)(uintptr_t)(0xB1008070u + 512) = d2b;
    *(volatile uint32_t *)(uintptr_t)(0xB1008070u + 636) = d3;
    *(volatile uint32_t *)(uintptr_t)0xB10082F0u = d2b;
    *(volatile uint32_t *)(uintptr_t)0xB1000004u &= ~0x00002000u;
    *(volatile uint32_t *)(uintptr_t)0xB1000004u &= ~0x00001800u;
    *(volatile uint32_t *)(uintptr_t)0xB1000080u |= 0x00400000u;
    *(volatile uint32_t *)(uintptr_t)(0xB1000080u + 132) &= ~0x00000080u;
    *(volatile uint8_t *)(uintptr_t)(0xB0010000u + 312) |= 2u;
    return ext_081fd314(v0, 0xB1008070u, 0xB0010000u,
                        *(volatile uint8_t *)(uintptr_t)(0xB0010000u + 312));
}
