/*
 * app_fn_08204FC4 -- S865 stock function at 0x08204fc4.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The one-time initialisation runs
 * only while the flag byte is clear; the early return is
 * the log callee's result with the entry fourth argument
 * restored, as the render's epilogue leaves it.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd440(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08203ef0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082041ac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204cf8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08204ea8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0820c1fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309260(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fa474(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08204fc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t flag = *(volatile uint8_t *)(uintptr_t)0x14232515u;
    if (flag != 0)
        return ext_08309260(0x08338C6Cu, 0x06064F43u, 0u, a3);
    *(volatile uint8_t *)(uintptr_t)0x14232515u = (uint8_t)1u;
    uint32_t u = ext_082041ac(a0, a1, a2, a3);
    uint32_t w = ext_08203ef0(u, a1, a2, a3);
    ext_08309260(0x08338C6Cu, 0x06064F8Fu, flag, a3);
    ext_0820c1fc(0x1423251Cu, flag, 0x0000000Fu, a3);
    ext_0820c1fc(0x1423252Bu, flag, 0x0000000Fu, a3);
    ext_0820c1fc(0x1423253Au, flag, 0x0000000Fu, a3);
    ext_0820c1fc(0x14232549u, flag, 0x0000000Fu, a3);
    ext_081fd440(0x00000009u, flag, 0x08205369u, a3);
    ext_081fd440(0x00000007u, flag, 0x08203E6Du, a3);
    uint32_t z = ext_081fd440(flag, 0x00000210u, 0x0820548Du, a3);
    uint32_t f2 = *(volatile uint8_t *)(uintptr_t)0x14232560u;
    if (f2 == 0) {
        *(volatile uint8_t *)(uintptr_t)0x14232560u = (uint8_t)1u;
        uint32_t y = ext_08204ea8(z, 0x00000210u, f2, 0x14232560u);
        ext_08204cf8(y, 0x00000210u, f2, 0x14232560u);
    }
    /* P1-L5A: stock exits by tail call to 0x81fa474 with
     * r0 = 0x13, r1 = 0x14207088 (r2/r3 dead at the target;
     * r3 carries restored entry a3 in stock). */
    return ext_081fa474(0x00000013u, 0x14207088u, a2, a3);
}
