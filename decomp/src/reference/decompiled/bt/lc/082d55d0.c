/* pair_compute__082d55d0 — flash 0x082D55D0, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Population count of the low 5 bits of (arg1 ^ arg2): counts in which of the 5 compared bit positions the two values differ.
 * Naming: [confidence: pattern] — see decomp/STYLE.md.
 *
 * Task Q cleanup: the body below was restructured from the Ghidra
 * export into source-shaped C (stdint types, natural control flow,
 * maintainer-level comments). Equivalence of the restructured body
 * to the original bytes is proven by the Unicorn semantic check in
 * tools/verify_c_cleanup.py (-Os: 24 seeded input cases (0 skipped): registers + memory writes identical.). The Ghidra original is in
 * git history. The asm leaf under the same stem, where one exists,
 * remains the byte-verified artefact.
 */

#include <stdint.h>

uint32_t pair_compute__082d55d0(uint32_t arg1, uint32_t arg2)
{
    uint32_t diff = (arg2 ^ arg1) & 0x1F;
    uint32_t count = 0;

    while (diff != 0) {
        count = (count + (diff & 1)) & 0xFF;
        diff >>= 1;
    }
    return count;
}
