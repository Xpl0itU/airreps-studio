/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-semantic — semantic PASS (gcc13@-Os): 32 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * aws_mce_peer_addr_equal__082953fc — 0x082953FC (S865 CM4 image), span 56 incl.
 * literal pool. Module: AWS MCE (bud-to-bud link).
 *
 * Compares the 6-byte peer address stored at ctx+0x23 against the
 * address returned by the peer-address getter at 0x08277978, logs the
 * outcome (tag 0x0832E2E4, id 0x06031971, level 2, ctx and the flag as
 * log arguments) and returns 1 when the addresses are equal, else 0.
 * The original computes the flag as (clz(memcmp_result) >> 5), which
 * is exactly (result == 0).
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. Status: CONVERTED — proof recorded above and in the ledger.
 */
#include <stdint.h>
#include <stddef.h>

extern const uint8_t *ext_08277978(const void *ctx);          /* peer addr getter */
extern int            ext_08283808(const void *a, const void *b, uint32_t n); /* memcmp */
extern int            ext_081fc310(const char *tag, uint32_t id, int level, ...);

int aws_mce_peer_addr_equal__082953fc(const void *ctx)
{
    const uint8_t *peer = ext_08277978(ctx);
    int ne = ext_08283808((const uint8_t *)ctx + 0x23, peer, 6);
    int eq = (ne == 0);
    (void)ext_081fc310((const char *)0x0832E2E4u, 0x06031971u, 2, ctx, eq);
    return eq;
}
