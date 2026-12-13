/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-semantic — semantic PASS (gcc13@-Os): 15 seeded input cases (17 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 15 case(s) (not gated, see model note)
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * bt_gap_le_get_local_key_by_handle — 0x081FD750 (S865 CM4 image),
 * span 72 incl. literal pool. Module: BT GAP LE.
 *
 * GAP LE context at 0x14231E0C. The function first emits a log
 * record through the logger at 0x08308DB0 (tag 0x08338C34, string
 * 0x0830FADE, line 0x155, level 1, with the strings at 0x0830FAC7 /
 * 0x0830FADE and the context enable byte as stack arguments). If the
 * context byte at +0x78 is nonzero it tail-calls the handler pointer
 * stored at +0x7C with the handle; otherwise it returns the reloaded
 * enable byte itself, which is 0 on that path (the byte is loaded
 * into the return register after the log call and tested with cbz —
 * AE2's first ladder run caught a candidate that returned the
 * logger's result instead: orig 0x00000000 vs cand 0x08338C34).
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. Status: CONVERTED — proof recorded above and in the ledger.
 */
#include <stdint.h>
#include <stddef.h>

extern int ext_08308db0(const char *tag, uint32_t id, uint32_t line, int level, ...);

struct gap_le_key_ctx {
    uint8_t  reserved_00[0x78];
    uint8_t  enabled;        /* +0x78 */
    uint8_t  reserved_79[3];
    uint32_t handler;        /* +0x7C: function pointer */
};

typedef int (*gap_key_handler_t)(uint32_t handle);

#define GAP_LE_KEY_CTX ((struct gap_le_key_ctx *)0x14231E0Cu)

int bt_gap_le_get_local_key_by_handle(uint32_t handle)
{
    struct gap_le_key_ctx *ctx = GAP_LE_KEY_CTX;
    (void)ext_08308db0((const char *)0x08338C34u, 0x0830FADEu, 0x155, 1,
                       (const void *)0x0830FAC7, (const void *)0x0830FADE,
                       (uint32_t)ctx->enabled);
    if (ctx->enabled) {
        gap_key_handler_t h = (gap_key_handler_t)ctx->handler;
        return h(handle);
    }
    return ctx->enabled;   /* reloaded into the return register; 0 here */
}
