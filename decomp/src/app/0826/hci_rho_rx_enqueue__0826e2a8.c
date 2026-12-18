/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-semantic — semantic PASS (gcc13@-Os): 32 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 32 case(s) (not gated, see model note)
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * hci_rho_rx_enqueue__0826e2a8 — 0x0826E2A8 (S865 CM4 image), span 80 incl.
 * literal pool. Module: HCI / RHO (role handover) receive queue.
 *
 * Single-slot queue: the slot pointer cell at 0x1424141C. If a
 * buffer is already queued the packet is dropped (immediate
 * return). Otherwise a buffer of 1 + pkt[3]*4 bytes is allocated
 * through the helper at 0x082822E4 (tag string at 0x0832C06D, line
 * 0x1DF); an allocation failure goes through the assert/log helper
 * at 0x081FC7FC. The queued buffer is then filled: first byte =
 * pkt[3] (the word count), followed by pkt[3]*4 payload bytes copied
 * from pkt+4 by the copy helper at 0x08283798 (tail call).
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. Status: CONVERTED — proof recorded above and in the ledger.
 */
#include <stdint.h>
#include <stddef.h>

extern void *ext_082822e4(uint32_t a0, uint32_t size, const void *tag, uint32_t line);
extern void  ext_081fc7fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
extern void  ext_08283798(void *dst, const void *src, uint32_t n);   /* memcpy-like */

#define RHO_RX_SLOT ((void **)0x1424141Cu)

void hci_rho_rx_enqueue__0826e2a8(const uint8_t *pkt)
{
    uint32_t n;
    uint8_t *dst;

    if (*RHO_RX_SLOT != NULL)
        return;
    n = pkt[3];
    *RHO_RX_SLOT = ext_082822e4(0, 1u + n * 4u, (const void *)0x0832C06D, 0x1DF);
    if (*RHO_RX_SLOT == NULL)
        ext_081fc7fc(0, 0x060D50A3u, 0x060D5059u, 0x1E0);
    dst = (uint8_t *)*RHO_RX_SLOT;
    dst[0] = (uint8_t)n;
    ext_08283798(dst + 1, pkt + 4, n * 4u);
}
