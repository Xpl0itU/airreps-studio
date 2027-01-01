/*
 * app_fn_081D6A90 -- S865 stock function at 0x081d6a90.
 *
 * Task IJ4 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: behaviour transcribed
 * block by block. The render's frame spill slots are dead,
 * so no frame is retained. The body is a straight chain of
 * 27 calls, each receiving the previous call's result in
 * the first argument register and the entry a1/a2/a3 in
 * the rest; the last result is returned.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ4 / adjudication-ij4.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081d1ee0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4e2c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4e88(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4eb0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d4efc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d54e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5630(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d568c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d575c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d57d0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5808(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5868(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d58a8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d58fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5904(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d596a(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d59a2(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d59cc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5a80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5b34(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5be8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5cf0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5d74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5dac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5eb8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d5fac(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d695c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081d6a4c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_081d6a90(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = a0;
    v = ext_081d4e2c(v, a1, a2, a3);
    v = ext_081d4e88(v, a1, a2, a3);
    v = ext_081d4eb0(v, a1, a2, a3);
    v = ext_081d1ee0(v, a1, a2, a3);
    v = ext_081d54e4(v, a1, a2, a3);
    v = ext_081d4efc(v, a1, a2, a3);
    v = ext_081d5630(v, a1, a2, a3);
    v = ext_081d5fac(v, a1, a2, a3);
    v = ext_081d695c(v, a1, a2, a3);
    v = ext_081d568c(v, a1, a2, a3);
    v = ext_081d5cf0(v, a1, a2, a3);
    v = ext_081d5d74(v, a1, a2, a3);
    v = ext_081d5868(v, a1, a2, a3);
    v = ext_081d575c(v, a1, a2, a3);
    v = ext_081d57d0(v, a1, a2, a3);
    v = ext_081d5808(v, a1, a2, a3);
    v = ext_081d58a8(v, a1, a2, a3);
    v = ext_081d5904(v, a1, a2, a3);
    v = ext_081d58fc(v, a1, a2, a3);
    v = ext_081d596a(v, a1, a2, a3);
    v = ext_081d59a2(v, a1, a2, a3);
    v = ext_081d59cc(v, a1, a2, a3);
    v = ext_081d5a80(v, a1, a2, a3);
    v = ext_081d5b34(v, a1, a2, a3);
    v = ext_081d5be8(v, a1, a2, a3);
    v = ext_081d5dac(v, a1, a2, a3);
    v = ext_081d5eb8(v, a1, a2, a3);
    /* P1-L5A: stock exits by tail call to 0x81d6a4c with
     * r0 = v, r1 = a1, r2 = a2, r3 = restored entry a3. */
    return ext_081d6a4c(v, a1, a2, a3);
}
