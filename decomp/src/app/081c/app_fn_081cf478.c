/*
 * app_fn_081CF478 -- S865 stock function at 0x081CF478.
 *
 * Task IE (2026-12-27) source-level variant: hand-minimised
 * form of the shipped gen_band register-machine render. The
 * render's observable behaviour is a single tail call with
 * shuffled/masked arguments; its frame saves of r3/lr and the
 * register prelude are render scaffolding with no compared
 * effect (the differential compares r0, r4-r11, SP and
 * non-stack memory). Proof is the fw-opt adjudication of
 * this source (see RESULTS-IE / adjudication-ie.json).
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0830a2e0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cf478(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a3;
    return ext_0830a2e0(0x142094D4u, a0 & ~0x08000000u, a1, a2);
}
