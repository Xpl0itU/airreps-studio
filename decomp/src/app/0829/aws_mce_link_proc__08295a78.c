/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-semantic — semantic PASS (gcc13@-Os): 32 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 32 case(s) (not gated, see model note)
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * aws_mce_link_proc__08295a78 — 0x08295A78 (S865 CM4 image), span 216 incl.
 * literal pool. Module: AWS MCE (bud-to-bud link) packet processing.
 *
 * arg is an opaque caller value; pkt is the received frame. Two
 * length fields are read from the frame header: len1 = u16 at
 * pkt+4, len2 = u16 at pkt+6. The AWS context word at 0x1424193C
 * and its state byte at +8 gate the call: the lookup helper at
 * 0x08281EF2 is called with the context word, a constant at
 * 0x082950E9 and arg; if the state byte is 0 or the lookup result
 * is nonzero, the failure is logged (tag 0x0832E2E4, id
 * 0x0603138B, level 2, state byte as argument) and the error
 * sentinel 0x03FFFFF1 is returned. When the state byte is 0x40 the
 * helper at 0x082753E4 runs on arg. The frame is then validated by
 * the helper at 0x0829598C (result object, end pointer pkt+len2);
 * a nonzero verdict returns the same sentinel. The payload window
 * [pkt+len2, pkt+len1) is then scanned: a byte with its sign bit
 * clear ends the scan with return 0; byte 0x87 triggers the
 * delivery path (an assert/log through 0x081FC7FC when the state
 * byte lacks bit 0x20, then the helpers at 0x08296238 and
 * 0x08296654 and return 0); any other byte goes through the parse
 * helper at 0x08295A08 and the emit helper at 0x081FD558 (class
 * constant 0x50000005) and the scan continues from the returned
 * cursor.
 *
 * AE2 re-authoring: the original Task AE candidate file was lost when
 * a concurrent snapshot sync deleted the untracked cwork tree
 * mid-run; this file was re-authored from the pool-resolved capstone
 * disassembly of the original bytes. Status: CONVERTED — proof recorded above and in the ledger.
 */
#include <stdint.h>
#include <stddef.h>

extern void    *ext_08281ef2(uint32_t ctx_word, const void *c, uint32_t arg);
extern int      ext_081fc310(const char *tag, uint32_t id, int level, ...);
extern void     ext_082753e4(uint32_t arg);
extern int      ext_0829598c(void *obj, const uint8_t *end);
extern void     ext_081fc7fc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
extern void     ext_08296238(void *obj, const uint8_t *pkt);
extern void     ext_08296654(uint32_t a0);
extern uint8_t *ext_08295a08(void *obj, void *out, const uint8_t *cur, uint32_t remain);
extern void     ext_081fd558(uint32_t cls, uint32_t a1, void *rec);
void pb_log_teardown(uint32_t reason, uint32_t role, uint32_t site_id); /* PB-B2 PA-2 (decomp/src/rust/teardown_log.rs) */

#define AWS_CTX_WORD  (*(const uint32_t *)0x1424193Cu)
#define AWS_CTX_STATE (*(const uint8_t *)0x14241944u)

uint32_t aws_mce_link_proc__08295a78(uint32_t arg, const uint8_t *pkt)
{
    uint16_t len1 = *(const uint16_t *)(pkt + 4);
    uint16_t len2 = *(const uint16_t *)(pkt + 6);
    uint8_t state = AWS_CTX_STATE;
    void *obj = ext_08281ef2(AWS_CTX_WORD, (const void *)0x082950E9, arg);
    const uint8_t *cur;
    const uint8_t *end;
    uint32_t remain;

    if (state == 0 || obj != NULL) {
        (void)ext_081fc310((const char *)0x0832E2E4u, 0x0603138Bu, 2, state);
        pb_log_teardown(0u, 0u, 6u); /* PB-B2 PA-2: log-only, beside the existing syslog call; reason REASON_NO_SPECIFIC, role PB_ROLE_UNKNOWN — evidence in decomp/cwork/pb/b2/NOTES-B2.md site 6 */
        return 0x03FFFFF1u;
    }
    if (state == 0x40)
        ext_082753e4(arg);
    if (ext_0829598c(obj, pkt + len2) != 0)
        return 0x03FFFFF1u;

    cur = pkt + len2;
    end = pkt + len1;
    remain = (uint16_t)(len1 - len2);
    while (cur < end) {
        int8_t sb = (int8_t)*cur;
        uint8_t b = *cur;
        if (sb >= 0)
            return 0;
        if (b == 0x87) {
            if ((state & 0x20) == 0)
                ext_081fc7fc(0, 0x060E2FE4u, 0x060E2F86u, 0x26C);
            ext_08296238(obj, pkt);
            ext_08296654(*(const uint32_t *)((const uint8_t *)obj + 4));
            return 0;
        }
        {
            uint8_t scratch[8];
            void *rec[2];
            cur = ext_08295a08(obj, scratch, cur, remain);
            rec[0] = obj;
            rec[1] = NULL;
            ext_081fd558(0x50000005u, 0, rec);
        }
    }
    return 0;
}
