/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-byte — byte-identical: gcc13@-Os
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * bt_gap_le_destroy_packet_list — 0x08274398 (S865 CM4 image), span
 * 44 incl. literal pool. Module: BT GAP LE.
 *
 * Walks the singly linked packet list: each node is unlinked
 * (list->head = node->next) and released through the debug-free
 * helper at 0x082824B0 (arguments 0, node, tag string at 0x0832C508,
 * 0x29B). When the list is empty the first four bytes of the list
 * head are cleared byte-wise (four separate byte stores of 0 in the
 * original) and the function returns.
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. Status: CONVERTED — proof recorded above and in the ledger.
 */
#include <stdint.h>
#include <stddef.h>

extern void ext_082824b0(uint32_t a0, void *node, const void *tag, uint32_t line);

struct le_packet_list {
    void *head;
};

void bt_gap_le_destroy_packet_list(struct le_packet_list *list)
{
    void *head;
    while ((head = list->head) != NULL) {
        list->head = *(void **)head;
        ext_082824b0(0, head, (const void *)0x0832C508, 0x29B);
    }
    {
        uint8_t *b = (uint8_t *)list;
        b[0] = 0;
        b[1] = 0;
        b[2] = 0;
        b[3] = 0;
    }
}
