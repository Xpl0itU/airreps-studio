/*
 * aws_mce_context_reset — 0x0829548C (S865 CM4 image), span 40 incl.
 * literal pool; code 22 bytes. Module: AWS MCE (bud-to-bud link).
 *
 * Clears the 20-byte AWS MCE context block at 0x1424193C, then emits
 * the module log line (tag 0x0832E2E4, id 0x06030F27, level 0) through
 * the logger at 0x081FC310 as a tail call.
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. Status: STAGED-UNVERIFIED until
 * the cprobe ladder runs on it.
 */
#include <stdint.h>
#include <stddef.h>

extern void *ext_082665c0(void *dst, int val, uint32_t n);   /* memset */
extern int   ext_081fc310(const char *tag, uint32_t id, int level, ...);

#define AWS_MCE_CTX ((void *)0x1424193Cu)

void aws_mce_context_reset(void)
{
    ext_082665c0(AWS_MCE_CTX, 0, 0x14);
    (void)ext_081fc310((const char *)0x0832E2E4u, 0x06030F27u, 0);
}
