/*
 * app_fn_08279960 -- S865 stock function at 0x08279960.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping
 * dropped as scaffolding; behaviour transcribed block by
 * block. The render's frame spill slots are dead, so no
 * frame is retained. The argument registers the third
 * callee receives depend on which of the two null checks
 * fired and are tracked in v0..v3. The failure return is
 * the render's exact constant 0x03FFFFF2; the success
 * return is the first argument.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd9f8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281af0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282a20(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282cb4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08282d90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279918(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08283798(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08279960(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v0 = a0, v1 = a1, v2 = a2, v3 = a3;
    if (a0 == 0) {
        v0 = ext_081fc7fc(a0, 0x060D90E5u + 0x0000004Du, 0x060D90E5u,
                          0x0000010Du);
        v1 = 0x060D90E5u + 0x0000004Du;
        v2 = 0x060D90E5u;
        v3 = 0x0000010Du;
    }
    if (a1 == 0) {
        v0 = ext_081fc7fc(a1, 0x060D914Cu + 0x0000004Du, 0x060D914Cu,
                          0x0000010Eu);
        v1 = 0x060D914Cu + 0x0000004Du;
        v2 = 0x060D914Cu;
        v3 = 0x0000010Eu;
    }
    uint32_t v = ext_08282a20(v0, v1, v2, v3);
    if (v == 0)
        return 0x03FFFFF2u;
    uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 2);
    uint32_t buf = ext_08281af0(0u, h + 0x0000000Du, v2, v3);
    if (buf == 0)
        return 0x03FFFFF2u;
    ext_08283798(buf + 0x00000009u, a1, 0x00000004u, v3);
    ext_08283798(buf + 0x0000000Du,
                 *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4),
                 *(volatile uint16_t *)((uint8_t *)(uintptr_t)a1 + 2), v3);
    if (a2 != 0) {
        uint32_t packed = (*(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4)
            | (*(volatile uint8_t *)((uint8_t *)(uintptr_t)a1 + 1) << 16))
            | 0x14000000u;
        uint32_t inc = *(volatile uint8_t *)(uintptr_t)a1 + 0x00000001u;
        uint32_t u = ext_08282cb4(packed, inc, 0x0000EA60u, a2);
        uint32_t w = ext_081fd9f8(
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 4),
            inc, 0x0000EA60u, a2);
        if (w == 0x03FFFFF1u)
            ext_08282d90(packed, 0x00000001u, 0x0000EA60u, a2);
        if (u == 0x03FFFFF2u)
            ext_081fc7fc(0u, 0x060D91ABu + 0x0000004Du, 0x060D91ABu,
                         0x00000126u);
    }
    /* OZ P1-L7 fix (ASM-AUDIT-P1K6 §2.4): stock's main exit
     * tail-calls the sibling handler 0x8279918 (mov r3, r8;
     * mov r2, sb; mov r0, r5; movs r1, #5; pop.w;
     * b.w @0x08279a18) — r2 = sb = alloc result + 9
     * (add.w sb, r0, #9 @0x08279a4), r3 = r8 = the a1+2
     * halfword + 4 (add.w r8, r1, #4 @0x08279998, computed
     * before the alloc call — byte-derived in P1-L7's
     * directed leg; all four registers live at the target.
     * The twin returned a0. The early-out FAIL_CODE returns
     * above are stock's own pop-pc exits and are untouched. */
    return ext_08279918(a0, 5u, buf + 9u, h + 4u);
}
