/*
 * app_fn_08270758 -- S865 stock function at 0x08270758.
 *
 * Task IJ2 (2026-12-27) readability rewrite of the shipped
 * gen_band register-machine render: frame save/restore and
 * flag bookkeeping dropped as scaffolding; behaviour
 * transcribed block by block.
 * The frame is a working buffer: a struct built at
 * _frame + 720 is passed to ext_081fd558 by pointer, so
 * the frame and its field stores stay. The argument
 * registers are tracked explicitly (r0v/r1v/r2v) where
 * calls leave values in them.
 * Proof is the fw-opt adjudication of this source (see
 * RESULTS-IJ2 / adjudication-ij2.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2e4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fc7fc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081fd558(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082665c0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0826e820(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082706a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08309de0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08279f18(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827a028(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t fn_08270758(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a2; (void)a3;
    /* Stack local, not static (OZ P1-L3): the code-3 arm's
     * final callee returns a pointer into the frame struct,
     * so the frame must live in the stack window like
     * stock's (the Task JU frame-model fix the Rust port
     * already carries). */
    uint8_t _frame[2048];
    for (volatile uint8_t *zp = _frame; zp < _frame + 1024; zp++) *zp = 0;
    uint32_t b0 = *(volatile uint8_t *)(uintptr_t)a1;
    *(volatile uint32_t *)(_frame + 720) = b0;
    uint32_t r1v = 0x06044B58u;
    uint32_t r2v = 2u;
    uint32_t r0v = ext_081fc2e4(0x0830F809u, r1v, r2v, a0);
    if (a0 == 0) {
        r1v = 0x060D52C5u + 0x53u;
        r0v = ext_081fc7fc(0u, r1v, 0x060D52C5u, 0x5Du);
        r2v = 0x060D52C5u;
    }
    uint32_t sub = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a0 + 12);
    uint32_t code = *(volatile uint8_t *)(uintptr_t)a1 - 1u;
    if (code > 3u) return 0;
    switch (code) {
    case 0:
        /* Stock branches to 0x08270872 (mov r0, r4): a0 == 0
         * returns 0, not the prologue callee's result
         * (OZ P1-L3, ASM-AUDIT-P1K2 §2 sub-finding). */
        if (a0 == 0) return 0;
        ext_08279f18(a0, 0u, r2v, code);
        return 0;
    case 1: {
        uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 26);
        if (h > 0x2A0u) {
            h = 0x2A0u;
            *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 26)
                = (uint16_t)h;
        }
        *(volatile uint16_t *)(_frame + 856)
            = *(volatile uint16_t *)((uint8_t *)(uintptr_t)sub + 22);
        uint32_t h3 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 26);
        *(volatile uint16_t *)(_frame + 858) = (uint16_t)h3;
        uint32_t v = ext_0827a028(a0, r1v, r2v, h3);
        *(volatile uint32_t *)(_frame + 860) = v;
        uint32_t w = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
        ext_081fd558(0x20150000u, w,
                     (uint32_t)(uintptr_t)(_frame + 720) + 0x88u, h3);
        uint32_t h4 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 36)
            | 2u;
        *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 36) = (uint16_t)h4;
        return 0;
    }
    case 2: {
        uint32_t h = *(volatile uint16_t *)((uint8_t *)(uintptr_t)sub + 22);
        *(volatile uint16_t *)(_frame + 856) = (uint16_t)h;
        uint32_t v = ext_0827a028(a0, r1v, r2v, h);
        *(volatile uint32_t *)(_frame + 860) = v;
        ext_082665c0(sub + 0x44u, 0u, 0x29u, h);
        uint32_t bit = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 36);
        if (bit & 1u) ext_082706a4(a0, 0u, 0x29u, bit);
        ext_081fd558(0x20160000u, 0u,
                     (uint32_t)(uintptr_t)(_frame + 720) + 0x88u, bit);
        return 0;
    }
    default: {
        /* Code 3: the full stock arm at 0x0827080e-74,
         * restored in OZ P1-L3 (ASM-AUDIT-P1K2 §2: both
         * sources previously rendered it as a two-load stub
         * returning r0v). Frame offsets are stock sp
         * offsets + 720, as in codes 1/2. The second
         * ext_082665c0 call's r3 is caller-saved leftover
         * in stock (last set to 1 before the first call);
         * 1 is passed. */
        uint32_t p = *(volatile uint32_t *)((uint8_t *)(uintptr_t)a1 + 8);
        uint32_t h6 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 6);
        uint32_t h4 = *(volatile uint16_t *)((uint8_t *)(uintptr_t)p + 4);
        uint32_t diff = (h4 - h6) & 0xFFFFu;
        *(volatile uint8_t *)(uintptr_t)0x14241420u = 1u;
        ext_082665c0((uint32_t)(uintptr_t)(_frame + 732), 0u, 0x7Cu, 1u);
        ext_082665c0((uint32_t)(uintptr_t)(_frame + 856), 0u, 0x84u, 1u);
        *(volatile uint8_t *)(_frame + 984) = 0x10u;
        uint32_t sh = *(volatile uint16_t *)((uint8_t *)(uintptr_t)sub + 22);
        *(volatile uint16_t *)(_frame + 736) = (uint16_t)sh;
        ext_08309de0((uint32_t)(uintptr_t)(_frame + 788), sub + 0x44u,
                     0x29u, sh);
        uint32_t h1a = *(volatile uint16_t *)((uint8_t *)(uintptr_t)a0 + 26);
        *(volatile uint16_t *)(_frame + 793) = (uint16_t)h1a;
        *(volatile uint8_t *)(_frame + 757) = 6u;
        *(volatile uint32_t *)(_frame + 740)
            = (uint32_t)(uintptr_t)(_frame + 856);
        uint32_t res = ext_0826e820((uint32_t)(uintptr_t)(_frame + 732),
                                    p + h6, diff, 6u);
        *(volatile uint8_t *)(uintptr_t)0x14241420u = 0u;
        return res;
    }
    }
}
