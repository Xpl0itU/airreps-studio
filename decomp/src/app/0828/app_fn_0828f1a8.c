/*
 * app_fn_0828F1A8 -- S865 stock function at 0x0828f1a8.
 *
 * OZ P1-L8 asm-faithful C counterpart, written directly
 * against the stock assembly (80 B span) under
 * ASM-AUDIT-P1K7 §4.3: no fn_diff-reachable C twin
 * existed for this record (the ledger c_conversion
 * source is the Rust port itself), and the one C
 * candidate in the tree, the gen_band sim render at
 * cwork/fv/cand/sim/fn_0828f1a8__0828f1a8.c, drops the
 * loop-exit tail call the same way the port did, so it
 * could never serve as an independent twin. This
 * counterpart's authority is the stock asm, checked
 * per the K7 checklist: (a) the span's only exit is
 * the loop-head tail branch to the veneer 0x828380c
 * (r0 = pool 0x14241904, r1 = 0, r2 = 0x10, r3 = the
 * head word loaded before the opening log call, or
 * the last report code 0x66C / 0x66E on later
 * iterations); every other path loops. (b) No
 * TBB/TBH. (c) No register-indirect transfer. (d)
 * Pool words 0x14241904, 0x06035299, 0x0830F7D5,
 * 0x0832DEE7, all carried. (e) Callees 0x81fc310,
 * 0x8281eba, 0x828298c, 0x828380c. The unlink
 * callee's r2/r3 are not reset by stock between the
 * log call and the unlink call; they are carried at
 * the render-modelled values (1 and the entry head
 * word), as in the sim render and the Rust port.
 * Frame save/restore and flag bookkeeping of the
 * render are scaffolding and are dropped, per the
 * standing readability form.
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281eba(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828298c(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0828380c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828f1a8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a0; (void)a1; (void)a2; (void)a3;
    const uint32_t G = 0x14241904u;
    uint32_t head0 = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 4);
    ext_081fc310(0x0830F7D5u, 0x06035299u, 1u, head0);
    uint32_t tail_r3 = head0;
    for (;;) {
        uint32_t head = *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 4);
        if (head == 0)
            return ext_0828380c(G, 0u, 0x10u, tail_r3);
        uint32_t unlinked = ext_08281eba(head, 0u, 1u, head0);
        if (unlinked != 0) {
            ext_0828298c(6u, unlinked, 0x0832DEE7u, 0x66Cu);
            tail_r3 = 0x66Cu;
        } else {
            ext_0828298c(6u, *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 4), 0x0832DEE7u, 0x66Eu);
            *(volatile uint32_t *)((uint8_t *)(uintptr_t)G + 4) = unlinked;
            tail_r3 = 0x66Eu;
        }
    }
}
