/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-semantic — semantic PASS (gcc13@-Os): 32 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * rhos_schedule__081fa608 — 0x081FA608 (S865 CM4 image), span 116 incl. literal
 * pool. Module: RHOS (role handover scheduler).
 *
 * RHOS context at 0x142318B0. Calls the prepare helper at 0x081FAFEC
 * with the context; a nonzero result is returned immediately. On
 * zero it logs (tag 0x08338D4C, id 0x0602715F, level 2, context
 * fields +0x1C and +0x20 as log arguments). If both fields are zero
 * it takes the retry path: notify through 0x081FA0C8(1, 0), call
 * rhos_retry_check (0x081FA390), return its result unless it is a
 * nonzero value other than the sentinel 0x03FFFFFA, in which case
 * the follow-up helper at 0x081FA404 runs first. If either field is
 * nonzero it arms the 5000-tick timer through 0x081FA320 (name
 * string at 0x0830F625, timer slot at ctx+0x24), notifies through
 * 0x081FA0C8(1, 0) and returns 0.
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. Status: CONVERTED — proof recorded above and in the ledger.
 */
#include <stdint.h>
#include <stddef.h>

extern uint32_t ext_081fafec(void *ctx);
extern int      ext_08309260(const char *tag, uint32_t id, int level, ...);
extern void     ext_081fa320(const void *timer, void *slot, int delay);
extern void     ext_081fa0c8(uint32_t a0, uint32_t a1);
extern uint32_t ext_081fa390(void);                            /* rhos_retry_check */
extern void     ext_081fa404(void);
void pb_log_teardown(uint32_t reason, uint32_t role, uint32_t site_id); /* PB-B2 PA-2 (decomp/src/rust/teardown_log.rs) */

struct rhos_ctx {
    uint8_t  reserved_00[0x1C];
    uint32_t field_0x1c;     /* +0x1C */
    uint32_t field_0x20;     /* +0x20 */
    uint8_t  timer_slot[8];  /* +0x24 */
};

#define RHOS_CTX ((struct rhos_ctx *)0x142318B0u)

uint32_t rhos_schedule__081fa608(void)
{
    struct rhos_ctx *ctx = RHOS_CTX;
    uint32_t r = ext_081fafec(ctx);
    if (r != 0)
        return r;
    (void)ext_08309260((const char *)0x08338D4Cu, 0x0602715Fu, 2,
                       ctx->field_0x1c, ctx->field_0x20);
    pb_log_teardown(0u, 0u, 2u); /* PB-B2 PA-2: log-only, beside the existing syslog call; reason REASON_NO_SPECIFIC, role PB_ROLE_UNKNOWN — evidence in decomp/cwork/pb/b2/NOTES-B2.md site 2 */
    if ((ctx->field_0x1c | ctx->field_0x20) == 0) {
        ext_081fa0c8(1, r);
        r = ext_081fa390();
        if (r == 0 || r == 0x03FFFFFAu)
            return r;
        ext_081fa404();
        return r;
    }
    ext_081fa320((const void *)0x0830F625, ctx->timer_slot, 0x1388);
    ext_081fa0c8(1, r);
    return r;
}
