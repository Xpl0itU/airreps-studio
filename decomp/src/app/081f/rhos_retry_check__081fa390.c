/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-semantic — semantic PASS (gcc13@-Os): 32 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * rhos_retry_check__081fa390 — S865 CM4 image, flash 0x081FA390, 86 bytes.
 * Module: rho-role-switch. Names registry: names.json.
 * High-interest evidence (decomp/high-interest.md, Task U): this
 * function only consults the AWS partner state when the RHOS
 * context byte +0x14 == 0x60, and re-arms the retry timer with
 * delay 100 on the sentinel return 0x03FFFFFA.
 *
 * Original (pool-resolved; ctx = 0x142318B0):
 *   now_arg = ext_081fdafc();
 *   t       = ext_081fc7d8();
 *   log ext_08309e10(0x08338D4C, 0x06026F0B, 2, ctx->byte6,
 *                    t - ctx->field_0x10)
 *   if (ctx->byte_0x14 != 0x60) {
 *       log ext_08309260(0x08338D4C, 0x06026F55, 0);
 *       return 0x03FFFFF1;
 *   }
 *   st = aws_mce_partner_state_query(ctx->field_8, now_arg);
 *   if (st == 0x03FFFFFA)
 *       ext_081fa320(0x0830F61A, ctx + 0x28, 100);  ; retry timer re-arm
 *   return st;
 * (Timer call from the disassembly: r0 = pool word 0x0830F61A
 *  (a name string, as in rhos_schedule), r1 = ctx + 0x28, r2 = 100.)
 *
 * AE2 correction: the Task AE candidate returned now_arg on the
 * gate path and used a wrong timer pointer and log ids; the first
 * AE2 ladder run caught the return-value error (semantic FAIL:
 * orig 0x03FFFFF1 vs cand now_arg). This file now follows the
 * pool-resolved disassembly exactly.
 *
 * Callees (ext_<addr> convention): ext_081fdafc / ext_081fc7d8 =
 * time/context getters (inferred); ext_08309e10 / ext_08309260 =
 * log print family; ext_08295d64 = aws_mce_partner_state_query
 * (named in names.json); ext_081fa320 = timer arm (inferred).
 *
 * Status: STAGED — UNVERIFIED candidate for tools/cprobe.py.
 */
#include <stdint.h>

extern uint32_t ext_081fdafc(void);
extern uint32_t ext_081fc7d8(void);
extern void ext_08309e10(const char *tag, uint32_t id, int level, ...);
extern void ext_08309260(const char *tag, uint32_t id, int level, ...);
extern uint32_t ext_08295d64(uint32_t field8, uint32_t arg);
extern void ext_081fa320(void *timer, void *ctx28, int delay);
void pb_log_teardown(uint32_t reason, uint32_t role, uint32_t site_id); /* PB-B2 PA-2 (decomp/src/rust/teardown_log.rs) */

struct rhos_ctx {
    uint8_t  _pad00[6];
    uint8_t  byte6;          /* +0x06 */
    uint8_t  _pad07;
    uint32_t field8;         /* +0x08 */
    uint8_t  _pad0c[4];
    uint32_t field_0x10;     /* +0x10 */
    uint8_t  _pad14[0];
    uint8_t  byte_0x14;      /* +0x14 */
};

#define RHOS_CTX ((struct rhos_ctx *)0x142318B0u)
#define RHOS_SENTINEL 0x03FFFFFAu

uint32_t rhos_retry_check__081fa390(void)
{
    struct rhos_ctx *ctx = RHOS_CTX;
    uint32_t arg = ext_081fdafc();
    uint32_t t = ext_081fc7d8();
    ext_08309e10((const char *)0x08338D4Cu, 0x06026F0Bu, 2,
                 ctx->byte6, t - ctx->field_0x10);
    if (ctx->byte_0x14 != 0x60) {
        ext_08309260((const char *)0x08338D4Cu, 0x06026F55u, 0);
        pb_log_teardown(0u, 0u, 3u); /* PB-B2 PA-2: log-only, beside the existing syslog call; reason REASON_NO_SPECIFIC, role PB_ROLE_UNKNOWN — evidence in decomp/cwork/pb/b2/NOTES-B2.md site 3 */
        return 0x03FFFFF1u;
    }
    uint32_t st = ext_08295d64(ctx->field8, arg);
    if (st == RHOS_SENTINEL) {
        ext_081fa320((void *)0x0830F61Au, (uint8_t *)ctx + 0x28, 100);
    }
    return st;
}
