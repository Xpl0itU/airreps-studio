/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-byte — byte-identical: gcc13@-Os, gcc15@-Os
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * bt_hfp_util_free_channel — 0x0828BC24 (S865 CM4 image), span 44
 * incl. literal pool. Module: BT HFP utility.
 *
 * NULL channel: returns the error sentinel 0x03FFFFF1 without
 * touching anything. Otherwise zeroes the 0x68-byte channel block
 * through the helper at 0x0828380C, reports the free through the
 * helper at 0x0828298C (arguments 8, channel, tag string at
 * 0x0832DACA, 0x56) and returns 0.
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. Status: CONVERTED — proof recorded above and in the ledger.
 */
#include <stdint.h>
#include <stddef.h>

extern void ext_0828380c(void *dst, int val, uint32_t n);     /* memset-like */
extern void ext_0828298c(uint32_t a0, const void *chan, const void *tag, uint32_t a3);

int bt_hfp_util_free_channel(void *chan)
{
    if (chan == NULL)
        return (int)0x03FFFFF1u;
    ext_0828380c(chan, 0, 0x68);
    ext_0828298c(8, chan, (const void *)0x0832DACA, 0x56);
    return 0;
}
