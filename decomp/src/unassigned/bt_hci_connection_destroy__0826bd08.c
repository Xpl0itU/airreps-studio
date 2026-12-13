/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-semantic — semantic PASS (gcc13@-Os): 8 seeded input cases (24 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 8 case(s) (not gated, see model note)
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * bt_hci_connection_destroy — 0x0826BD08 (S865 CM4 image), span 192
 * incl. literal pool. Module: BT HCI connection teardown.
 *
 * Sequence: the helpers at 0x0829688C and 0x0829728C run first. If
 * the second returns 0, the cell at 0x14241898 is unregistered
 * through 0x08281A08 and stored into the global structure at
 * *(0x142416FC) + 0x24; otherwise 0x08281A08 is called on
 * *(0x142416FC) + 0x24 directly. Then 0x082968CC runs, the helper
 * at 0x0826B9E4 (called with arg) returns a counter cell whose u16
 * is incremented by the connection's u16 at +8, and the teardown
 * is logged through 0x081FC2E4 (tag 0x0830F7B1, id 0x06042D6C,
 * level 1, the new counter value as argument).
 *
 * Finally the connection's sub-object list at +4 is walked. For
 * each node: if the node's byte at +0x11 is 1, the entry is logged
 * through 0x081FC310 (tag 0x0830F7B1, id 0x06042D33, level 0), a
 * zero callback slot at +8 goes through the assert/log helper at
 * 0x081FC7FC, and the callback at +8 (when present) is invoked as
 * cb(node, conn). Nodes whose byte is not 1 also have their
 * callback invoked the same way, and are then released through
 * the debug-free helper at 0x082824B0 (tag string at 0x0832BCFC,
 * line 0x2A5). The walk ends when the next pointer is NULL.
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. Status: CONVERTED — proof recorded above and in the ledger.
 */
#include <stdint.h>
#include <stddef.h>

extern void     ext_0829688c(void);
extern uint32_t ext_0829728c(void);
extern void     ext_08281a08(void *cell, void *conn);
extern void     ext_082968cc(void);
extern uint16_t *ext_0826b9e4(uint32_t arg);
extern int      ext_081fc2e4(const char *tag, uint32_t id, int level, ...);
extern int      ext_081fc310(const char *tag, uint32_t id, int level, ...);
extern void     ext_081fc7fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
extern void     ext_082824b0(uint32_t a0, void *node, const void *tag, uint32_t line);

struct hci_conn {
    uint32_t reserved_0;
    void    *list;           /* +4 */
    uint16_t field_8;        /* +8 */
};

struct hci_sub {
    struct hci_sub *next;    /* +0 */
    uint32_t reserved_4;
    void (*cb)(struct hci_sub *node, struct hci_conn *conn);  /* +8 */
    uint8_t  reserved_c[5];
    uint8_t  kind;           /* +0x11 */
};

#define HCI_GLOBAL_CELL  ((uint32_t *)0x142416FCu)
#define HCI_UNREG_CELL   ((uint32_t *)0x14241898u)

void bt_hci_connection_destroy(struct hci_conn *conn, uint32_t arg)
{
    struct hci_sub *node;

    ext_0829688c();
    if (ext_0829728c() == 0) {
        ext_08281a08((void *)HCI_UNREG_CELL, conn);
        *(uint32_t *)(uintptr_t)(*HCI_GLOBAL_CELL + 0x24u) = *HCI_UNREG_CELL;
    } else {
        ext_08281a08((void *)(uintptr_t)(*HCI_GLOBAL_CELL + 0x24u), conn);
    }
    ext_082968cc();
    node = (struct hci_sub *)conn->list;
    {
        uint16_t *counter = ext_0826b9e4(arg);
        *counter = (uint16_t)(*counter + conn->field_8);
        (void)ext_081fc2e4((const char *)0x0830F7B1u, 0x06042D6Cu, 1, *counter);
    }
    while (node != NULL) {
        struct hci_sub *cur = node;
        if (cur->kind == 1) {
            (void)ext_081fc310((const char *)0x0830F7B1u, 0x06042D33u, 0);
            if (cur->cb == NULL)
                ext_081fc7fc(0, 0x060D3CA1u, 0x060D3C5Bu, 0x29B);
            if (cur->cb != NULL)
                cur->cb(cur, conn);
        } else {
            if (cur->cb != NULL)
                cur->cb(cur, conn);
            ext_082824b0(0, cur, (const void *)0x0832BCFC, 0x2A5);
        }
        node = cur->next;
    }
}
