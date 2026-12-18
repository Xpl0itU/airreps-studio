/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-semantic — semantic PASS (gcc13@-Os): 8 seeded input cases (24 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * bt_hci_rho_rollback_rx_queue — 0x0826DF18 (S865 CM4 image), span
 * 136 incl. literal pool. Module: HCI / RHO receive queue.
 *
 * If the queue word at 0x14241415 is zero, the queue is torn down:
 * the flag bytes at 0x1424141A and 0x14241419 are cleared, a queued
 * buffer at 0x1424141C (if any) is released through the debug-free
 * helper at 0x082824B0 (tag string at 0x0832C050, line 0xE1), the
 * slot is cleared and the function tail-calls the helper at
 * 0x08283348. Otherwise it drains: each node is fetched through
 * 0x08281EBA, logged through 0x081FC2E4 (tag 0x0830F7B1, id
 * 0x06041201, level 1, node as argument), bit 0 of the node's byte
 * at +0x12 is cleared when its bit 7 is set, and the node is handed
 * back through the helpers at 0x0829688C / 0x08281EA4 (queue head
 * cell 0x142416FC + 0x20) / 0x082968CC until the queue word reads
 * zero again.
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. Status: CONVERTED — proof recorded above and in the ledger.
 */
#include <stdint.h>
#include <stddef.h>

extern void   ext_082824b0(uint32_t a0, void *node, const void *tag, uint32_t line);
extern void   ext_08283348(void);
extern void  *ext_08281eba(void *state, uint32_t a1);
extern int    ext_081fc2e4(const char *tag, uint32_t id, int level, ...);
extern void   ext_0829688c(void);
extern void   ext_08281ea4(void *dst, void *node, uint32_t a2);
extern void   ext_082968cc(void);

#define RHO_STATE_BYTE  ((uint32_t *)0x14241415u)
#define RHO_FLAG_1A     ((uint8_t *)0x1424141Au)
#define RHO_FLAG_19     ((uint8_t *)0x14241419u)
#define RHO_SLOT        ((void **)0x1424141Cu)
#define RHO_HEAD_CELL   ((uint32_t *)0x142416FCu)

void bt_hci_rho_rollback_rx_queue(void)
{
    while (*RHO_STATE_BYTE != 0) {
        uint8_t *node = (uint8_t *)ext_08281eba((void *)0x14241415u, 0);
        uint8_t b;
        (void)ext_081fc2e4((const char *)0x0830F7B1u, 0x06041201u, 1, node);
        b = node[0x12];
        if (b & 0x80)
            node[0x12] = (uint8_t)(b & ~1u);
        ext_0829688c();
        ext_08281ea4((void *)(uintptr_t)(*RHO_HEAD_CELL + 0x20u), node, 0);
        ext_082968cc();
    }
    *RHO_FLAG_1A = 0;
    {
        void *buf = *RHO_SLOT;
        *RHO_FLAG_19 = 0;
        if (buf != NULL) {
            ext_082824b0(0, buf, (const void *)0x0832C050, 0xE1);
            *RHO_SLOT = NULL;
        } else {
            *RHO_SLOT = NULL;
        }
    }
    ext_08283348();
}
