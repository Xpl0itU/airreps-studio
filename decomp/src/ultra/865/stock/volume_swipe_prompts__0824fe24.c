/*
 *
 * Conversion proof (Task AE2, 2026-12-13): C-semantic — semantic PASS (llvm-et@-Os): 32 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 32 case(s) (not gated, see model note)
 * Proof tool: decomp/cwork/tools/ae2_probe.py; record: decomp/cwork/results-ae2.json.
 * volume_swipe_prompts — S865 CM4 image, flash 0x0824FE24, 92 bytes.
 * STOCK form (the ULTRA native form lives in the source tree).
 * Names registry: names.json.
 *
 * Original (semantic rendering): chooses a voice-prompt id from
 * two setting bytes and the caller's direction flag (r5):
 *   v = ext_0820e47c();                       ; current level?
 *   if (v <= 0xF) a = setting(0, 2) else a = setting(0, 1)
 *   ... comparisons against 0xF / the other setting byte select
 *   prompt 0x34 (up) / 0x33 / 0x32, then a 20-byte prompt
 *   descriptor is built on the stack (id at +0, halfword 1 at +4)
 *   and played via ext_08256ac0(desc).
 * The setting getter ext_0820e268(0, mode) returns a byte;
 * ext_08225e6c() is consulted on one branch (inferred: the
 * alternate-direction setting).
 *
 * Status: STAGED — UNVERIFIED candidate for tools/cprobe.py.
 * This function's stack-descriptor construction is exactly the
 * shape where compiler byte-match is least likely; it is in the
 * sample deliberately as a hard case.
 */
#include <stdint.h>
/* AE2: no <string.h>/memset — the original zeroes the descriptor
 * with explicit stack stores (strd/str), never a libcall. */

extern int ext_0820e47c(void);
extern int ext_0820e268(int zero, int mode);
extern int ext_08225e6c(void);
extern void ext_08256ac0(const void *desc);

struct vp_desc {
    uint32_t id;         /* +0x00: 0x32 / 0x33 / 0x34 */
    uint16_t flag;       /* +0x04: 1 */
    uint16_t _pad06;
    uint32_t _pad08;
    uint32_t _pad0c;
    uint32_t _pad10;
};

void volume_swipe_prompts(int up)
{
    int v = ext_0820e47c();
    int a;
    if ((uint32_t)v <= 0xF) {
        a = (uint8_t)ext_0820e268(0, 2);
        if (up) {
            int b = ext_08225e6c();
            if (b == a) {
                /* fall through to the 0xF comparison below */
            }
        } else if (a == 0) {
            struct vp_desc d = { 0, 0, 0, 0, 0, 0 };
            d.id = 0x33; d.flag = 1;
            ext_08256ac0(&d);
            return;
        }
    } else {
        a = (uint8_t)ext_0820e268(0, 1);
    }
    uint32_t prompt;
    if (up) {
        prompt = ((uint32_t)a == 0xF) ? 0x34 : 0x32;
    } else {
        prompt = (a != 0) ? 0x32 : 0x33;
    }
    struct vp_desc d = { 0, 0, 0, 0, 0, 0 };
    d.id = prompt; d.flag = 1;
    ext_08256ac0(&d);
}
