/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-byte — byte-identical: gcc13@-Os, gcc13@-O2, gcc15@-Os, gcc15@-O2
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * aws_mce_context_reset__0829548c — 0x0829548C (S865 CM4 image), span 40 incl.
 * literal pool; code 22 bytes. Module: AWS MCE (bud-to-bud link).
 *
 * Clears the 20-byte AWS MCE context block at 0x1424193C, then emits
 * the module log line (tag 0x0832E2E4, id 0x06030F27, level 0) through
 * the logger at 0x081FC310 as a tail call.
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. Status: CONVERTED — proof recorded above and in the ledger.
 */
#include <stdint.h>
#include <stddef.h>

extern void *ext_082665c0(void *dst, int val, uint32_t n);   /* memset */
extern int   ext_081fc310(const char *tag, uint32_t id, int level, ...);
void pb_log_teardown(uint32_t reason, uint32_t role, uint32_t site_id); /* PB-B2 PA-2 (decomp/src/rust/teardown_log.rs) */

#define AWS_MCE_CTX ((void *)0x1424193Cu)

void aws_mce_context_reset__0829548c(void)
{
    ext_082665c0(AWS_MCE_CTX, 0, 0x14);
    (void)ext_081fc310((const char *)0x0832E2E4u, 0x06030F27u, 0);
    pb_log_teardown(14u, 0u, 9u); /* PB-B2 PA-2: log-only, beside the existing syslog call; reason REASON_NOT_APPLICABLE (unconditional reset, no outcome precondition), role PB_ROLE_UNKNOWN — NOTES-B2 site 9 */
}
