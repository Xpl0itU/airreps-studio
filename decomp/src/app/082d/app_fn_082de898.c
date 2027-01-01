/*
 * app_fn_082DE898 -- S865 stock function at 0x082de898.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block. Frame slots the render used
 * as spill for two call results are plain locals here.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ3 / adjudication-ij3.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fd344(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08308dc0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309200(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309a90(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309ba0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309e80(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_082de898(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t h0 = *(volatile uint16_t *)(uintptr_t)a0;
    uint32_t hdr = a0 + h0;
    uint32_t bm2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)hdr - 2);
    (void)bm2;
    uint32_t prod = 0x1B4u * bm2;
    uint32_t tbl = prod + 0x04025B98u;
    uint32_t arg = prod + 0x578u + 0x04025B98u;
    uint32_t w1412 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)tbl + 1412);
    uint32_t res1 = ext_08308dc0(w1412 + 0x48u, a1, a2, a3);
    uint32_t dst = *(volatile uint32_t *)((uint8_t *)(uintptr_t)tbl + 1404);
    uint32_t obj = ext_08309ba0(res1, a1, a2, a3);
    uint32_t b9 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)hdr + 9);
    uint32_t nib = b9 & 0xFu;
    uint32_t t = *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 11);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 11) =
        (uint8_t)((t & ~0xFu) | nib);
    t = *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 10);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)dst + 10) =
        (uint8_t)((t & ~0xFu) | nib);
    uint32_t scaled = (nib - 4u) * 10u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)obj + 20) =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)tbl + 1404);
    *(volatile uint32_t *)(uintptr_t)obj =
        *(volatile uint32_t *)((uint8_t *)(uintptr_t)tbl + 1412);
    b9 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)hdr + 9);
    uint32_t ob = *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 8);
    ob = (ob & ~1u) | ((b9 >> 4) & 1u);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 8) = (uint8_t)ob;
    uint32_t b9b = *(volatile uint8_t *)((uint8_t *)(uintptr_t)hdr + 9);
    uint32_t ob2 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 8);
    uint32_t bit = (b9b >> 5) & 1u;
    ob2 = (ob2 & ~0x10u) | ((bit << 4) & 0x10u);
    ob2 = (ob2 & ~0x20u) | ((bit << 5) & 0x20u);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 18) =
        (uint16_t)scaled;
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 16) =
        (uint16_t)scaled;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 8) = (uint8_t)ob2;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 28) =
        *(volatile uint8_t *)((uint8_t *)(uintptr_t)hdr + 10);
    b9 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)hdr + 9);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 11) =
        (uint8_t)(b9 & 0xFu);
    b9 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)hdr + 9);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 10) =
        (uint8_t)(b9 & 0xFu);
    *(volatile uint16_t *)((uint8_t *)(uintptr_t)obj + 26) = 0x101u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)obj + 14) = 1u;
    uint32_t res2 = ext_08309a90(arg, 0x101u, obj, a3);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)tbl + 1552) = res2;
    *(volatile uint8_t *)(uintptr_t)res2 = 1u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)res2 + 8) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)res2 + 4) = obj;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)res2 + 28) = arg;
    uint32_t b8 = *(volatile uint8_t *)((uint8_t *)(uintptr_t)hdr + 8);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)res2 + 22) = (uint8_t)b8;
    uint32_t w4 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)hdr + 4);
    uint32_t res3 = ext_08309e80(w4, b8, res1 + 1u, res1);
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)res2 + 16) = res3;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)res2 + 44) = res3;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)res2 + 21) = 2u;
    uint32_t w4b = *(volatile uint32_t *)((uint8_t *)(uintptr_t)hdr + 4);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)res2 + 32) = 0u;
    *(volatile uint32_t *)((uint8_t *)(uintptr_t)res2 + 48) =
        (w4b + 0x1E0u) & ~0xF0000000u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x04025B98u + 0x1092) = 1u;
    uint32_t gb = *(volatile uint8_t *)(uintptr_t)0x04025B98u;
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)res2 + 57) = 1u;
    uint32_t msg = gb == 0xFFu ? 0x060D0718u : 0x060D0763u;
    (void)*(volatile uint8_t *)((uint8_t *)(uintptr_t)0x04025B98u + 0x100E);
    ext_081fd344(1u, msg, 3u, res1);
    uint32_t cnt = *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x04025B98u
                                         + 0x100E);
    *(volatile uint8_t *)((uint8_t *)(uintptr_t)0x04025B98u + 0x100E) =
        (uint8_t)(cnt + 1u);
    ext_08309200(a0, 0u, 0x100Eu, cnt + 1u);
    /* OZ P1-L5B fix (ASM-AUDIT-P1K4 §2.11): stock's final
     * exit is a tail call to the memset at 0x82665c0 with
     * r0 = 0x142453B4, r1 = 0, r2 = 0x50 (r3 = cnt + 1,
     * left by the log call above), which fills the
     * 0x50-byte live global at 0x142453B4 with 0 and
     * returns it. The twin returned the address without
     * performing the fill. Restored as call-and-return
     * with the exact tail-entry registers — the source
     * form whose compiled exit reproduces stock's own
     * tail form (the P1-C restoration shape), so the
     * memset body executes on both sides of the runner. */
    return ext_082665c0(0x142453B4u, 0u, 0x50u, cnt + 1u);
}
