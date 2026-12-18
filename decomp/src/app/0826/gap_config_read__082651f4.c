/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-semantic — semantic PASS (gcc13@-Os): 32 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 32 case(s) (not gated, see model note)
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * gap_config_read__082651f4 — 0x082651F4 (S865 CM4 image), span 252 incl.
 * literal pool. Module: BT GAP configuration.
 *
 * Builds the device name/address strings at connect time. It first
 * tries NVKEY 0xF203 into a 0x1F-byte stack record (via the NVKEY
 * reader at 0x081E63E0, length passed by pointer, buffer pre-zeroed
 * over 0x1B+4 bytes); a usable record (checked by the helper at
 * 0x081CB184, called twice on the success path in the original)
 * skips the fallback. Otherwise NVKEY 0xF202 is tried the same way.
 * If neither record is usable, the address bytes come from the
 * helpers at 0x08221B84 (length, must be 0x20) and 0x08221A30
 * (bytes), with 0x0821E998 as the error path, and are formatted
 * into the record with the snprintf at 0x083062E0 (format string at
 * 0x08329652, bytes in the order [5],[0],[1],[2],[3],[4]).
 *
 * The resulting string length (via 0x081CB184, clamped to 0x1E) is
 * copied to the global name buffer at 0x142084DC+8, NUL-terminated,
 * logged through 0x08308DB0 (tag 0x08338C18, string 0x08329696,
 * line 0x17A, level 1), and mirrored into the globals at
 * 0x142083EC (length+1 at +0x12, 9 at +0x13, string at +0x14) and
 * 0x14208508 (length+0x14 at +0x1C).
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. The control-flow rendering of
 * the fallback chain follows the original's branch structure as
 * closely as C allows. Status: STAGED-UNVERIFIED until the cprobe
 * ladder runs on it.
 */
#include <stdint.h>
#include <stddef.h>

extern void    *ext_082665c0(void *dst, int val, uint32_t n);   /* memset */
extern int      ext_081e63e0(uint32_t key, void *buf, uint32_t *len);
extern uint32_t ext_081cb184(const char *s);                    /* strlen-like */
extern uint32_t ext_08221b84(void);
extern const uint8_t *ext_08221a30(void);
extern void     ext_0821e998(void);
extern int      ext_083062e0(char *dst, uint32_t maxlen, const char *fmt, ...);
extern void     ext_08309de0(void *dst, const void *src, uint32_t n); /* memcpy */
extern int      ext_08308db0(const char *tag, uint32_t id, uint32_t line, int level, ...);

#define NAME_GLOBAL   ((uint8_t *)0x142084DCu)
#define MIRROR_GLOBAL ((uint8_t *)0x142083ECu)
#define LEN_GLOBAL    ((uint8_t *)0x14208508u)

void gap_config_read__082651f4(void)
{
    char rec[0x20];
    uint32_t len;
    uint32_t n;
    const uint8_t *p;

    *(uint32_t *)rec = 0;
    ext_082665c0(rec + 4, 0, 0x1B);
    len = 0x1F;
    if (ext_081e63e0(0xF203, rec, &len) == 0) {
        rec[0x1E] = 0;
        if (ext_081cb184(rec) != 0 && ext_081cb184(rec) != 0)
            goto have;
    }
    len = 0x1F;
    if (ext_081e63e0(0xF202, rec, &len) == 0) {
        rec[0x1E] = 0;
        if (ext_081cb184(rec) != 0)
            goto have;
    }
    if (ext_08221b84() != 0x20)
        ext_0821e998();
    p = ext_08221a30();
    ext_083062e0(rec, 0x1F, (const char *)0x08329652,
                 p[5], p[0], p[1], p[2], p[3], p[4]);
have:
    n = ext_081cb184(rec);
    if (n > 0x1E)
        n = 0x1E;
    ext_08309de0(NAME_GLOBAL + 8, rec, n);
    NAME_GLOBAL[8 + n] = 0;
    (void)ext_08308db0((const char *)0x08338C18u, 0x08329696u, 0x17A, 1,
                       (const void *)0x0832966D, NAME_GLOBAL + 8);
    MIRROR_GLOBAL[0x12] = (uint8_t)(n + 1);
    MIRROR_GLOBAL[0x13] = 9;
    ext_08309de0(MIRROR_GLOBAL + 0x14, NAME_GLOBAL + 8, n);
    LEN_GLOBAL[0x1C] = (uint8_t)(n + 0x14);
}
