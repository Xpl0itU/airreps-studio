/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-semantic — semantic PASS (gcc13@-Os): 32 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 31 case(s) (not gated, see model note)
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * rho_context_build__082644f0 — 0x082644F0 (S865 CM4 image), span 232 incl.
 * literal pool. Module: RHO (role handover) context construction.
 *
 * Allocates a 0x408-byte context through the allocator at
 * 0x08309830 and logs the request (tag 0x08338C18, id 0x060C0E64,
 * level 3, mode/kind/arg as arguments). A NULL allocation is
 * returned as-is. The context is zeroed, then its name field is
 * filled according to kind: kind 0 and kind 1 snprintf one of the
 * format strings at 0x08329420 / 0x0832940C into the context
 * (capacity 0x400) via 0x083062E0; kind 2 builds a name in a
 * 16-byte stack buffer first — a seed string is copied into it by
 * the helper at 0x083063FE, chosen by (arg != 0) and mode
 * (0x40 / 0x20 / other) from the strings at 0x08329432, 0x08329443,
 * 0x08329452, 0x0832940C and 0x08329420 — and then formats it into
 * the context with the format at 0x08329461 (arg == 0) or
 * 0x08329475 (arg != 0). Afterwards the word at ctx+0x404 is set
 * to 0x10, the u16 at ctx+0x400 receives the value of the helper
 * at 0x081CB184 applied to the context, that helper's nonzero
 * result also triggers the helper at 0x0822B1F4, and the context
 * is finalised through 0x08309E90 and returned.
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. Status: CONVERTED — proof recorded above and in the ledger.
 */
#include <stdint.h>
#include <stddef.h>

extern void    *ext_08309830(uint32_t size);                    /* alloc */
extern int      ext_08309260(const char *tag, uint32_t id, int level, ...);
extern void    *ext_082665c0(void *dst, int val, uint32_t n);   /* memset */
extern int      ext_083062e0(char *dst, uint32_t maxlen, const char *fmt, ...);
extern void     ext_083063fe(char *dst, const char *src);       /* strcpy-like */
extern uint32_t ext_081cb184(const char *s);                    /* strlen-like */
extern void     ext_0822b1f4(void *ctx);
extern void     ext_08309e90(void *ctx);

struct rho_ctx {
    uint8_t  name[0x400];    /* +0x000 */
    uint16_t field_0x400;    /* +0x400 */
    uint16_t reserved_402;
    uint32_t field_0x404;    /* +0x404 */
};

struct rho_ctx *rho_context_build__082644f0(uint32_t mode, uint32_t kind, uint32_t arg)
{
    struct rho_ctx *ctx = (struct rho_ctx *)ext_08309830(0x408);
    (void)ext_08309260((const char *)0x08338C18u, 0x060C0E64u, 3, mode, kind, arg);
    if (ctx == NULL)
        return ctx;
    ext_082665c0(ctx, 0, 0x408);
    if (kind == 0) {
        ext_083062e0((char *)ctx, 0x400, (const char *)0x08329420, arg);
    } else if (kind == 1) {
        ext_083062e0((char *)ctx, 0x400, (const char *)0x0832940C, arg);
    } else if (kind == 2) {
        char tmp[20];
        const char *seed;
        const char *fmt;
        *(uint32_t *)(tmp + 0) = 0;
        ext_082665c0(tmp + 4, 0, 0x10);
        if (arg != 0) {
            fmt = (const char *)0x08329475;
            if (mode == 0x40)
                seed = (const char *)0x08329443;
            else if (mode == 0x20)
                seed = (const char *)0x0832940C;
            else
                seed = (const char *)0x08329420;
        } else {
            fmt = (const char *)0x08329461;
            if (mode == 0x40)
                seed = (const char *)0x08329432;
            else if (mode == 0x20)
                seed = (const char *)0x08329443;
            else
                seed = (const char *)0x08329452;
        }
        ext_083063fe(tmp, seed);
        ext_083062e0((char *)ctx, 0x400, fmt, tmp);
    }
    ctx->field_0x404 = 0x10;
    {
        uint32_t v = ext_081cb184((const char *)ctx);
        ctx->field_0x400 = (uint16_t)v;
        if (v != 0)
            ext_0822b1f4(ctx);
    }
    ext_08309e90(ctx);
    return ctx;
}
