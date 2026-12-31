/*
 * app_fn_081F7560 -- S865 stock function at 0x081f7560.
 *
 * Task IJ3 (2026-12-28) readability rewrite of the shipped
 * gen_band register-machine render: flag bookkeeping dropped
 * as scaffolding; behaviour transcribed block by block.
 * The frame array is retained: the render reads its
 * stack-passed arguments from _frame + 1024 and above and
 * builds a record in the frame below that line; every read
 * and store is transcribed verbatim rather than modelled.
 *
 * OZ Phase 1-C fix (gate failure, P1AB: 1 comparable / 34
 * failures in-place and relocated, first case all-zero
 * "r0 differs"; asm audit itself was CLEAN on the exit
 * form): the defect is the CALL, not the record. Stock
 * builds the record at its own sp (sub sp, #0x20 at
 * 0x081f7562; stores at [sp+0x00..0x18]) and calls
 * 0x081f7474 with bl at 0x081f758a, so the record IS the
 * callee's stack-argument block: the callee reads it back
 * from its own stack slots ([sp+0x38..0x50] after its
 * push/sub -- e.g. the constant 2 at record +0x10 is read
 * as a byte at 0x081f7484 and gates the path at
 * 0x081f74b6). The twin built the record in the private
 * _frame array and called the callee with register
 * arguments only, so under the production runner (which
 * executes the callee) the callee read the candidate's
 * unrelated stack top instead of the record -- on the
 * all-zero case it sees 0 where stock sees the constant
 * 2, and its return diverges. Fix: keep the _frame record
 * build verbatim, then pass the seven record words to the
 * callee as its stack arguments (AAPCS slots 5..11), in
 * stock order. The Rust port mirrors it. Proof:
 * RESULTS-OZ-P1C (relocated gate + fn_diff).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f7474(uint32_t, uint32_t, uint32_t, uint32_t,
                      uint32_t, uint32_t, uint32_t, uint32_t,
                      uint32_t, uint32_t, uint32_t);
uint32_t fn_081f7560(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint8_t _frame[2048];
    for (volatile uint8_t *_p = _frame; _p < _frame + 1024; _p++) *_p = 0;
    *(volatile uint32_t *)(_frame + 1008) =
        *(volatile uint8_t *)(_frame + 1040);
    *(volatile uint32_t *)(_frame + 1004) =
        *(volatile uint8_t *)(_frame + 1036);
    *(volatile uint32_t *)(_frame + 1000) = 2u;
    *(volatile uint32_t *)(_frame + 996) =
        *(volatile uint16_t *)(_frame + 1032);
    *(volatile uint32_t *)(_frame + 992) =
        *(volatile uint8_t *)(_frame + 1028);
    *(volatile uint32_t *)(_frame + 984) = a3;
    *(volatile uint32_t *)(_frame + 988) =
        *(volatile uint8_t *)(_frame + 1024);
    return ext_081f7474(a0, a1, a2, 1u,
                        *(volatile uint32_t *)(_frame + 984),
                        *(volatile uint32_t *)(_frame + 988),
                        *(volatile uint32_t *)(_frame + 992),
                        *(volatile uint32_t *)(_frame + 996),
                        *(volatile uint32_t *)(_frame + 1000),
                        *(volatile uint32_t *)(_frame + 1004),
                        *(volatile uint32_t *)(_frame + 1008));
}
