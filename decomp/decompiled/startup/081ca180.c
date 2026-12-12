/* scatter_copy — flash 0x081CA180, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Scatter-load word copy: copies words from src (r1) to dst (r2) until dst reaches end (r3); r0 is unused — this is a private startup helper, not AAPCS-shaped. The compilable, byte-verified C candidate lives at src/startup/scatter_copy.c; this file is the Ghidra view of the same function, restructured identically.
 * Naming: [confidence: known] — see decomp/STYLE.md.
 *
 * Task Q cleanup: the body below was restructured from the Ghidra
 * export into source-shaped C (stdint types, natural control flow,
 * maintainer-level comments). Equivalence of the restructured body
 * to the original bytes is proven by the Unicorn semantic check in
 * tools/verify_c_cleanup.py (-Os: 18 seeded input cases (6 skipped): registers + memory writes identical.). The Ghidra original is in
 * git history. The asm leaf under the same stem, where one exists,
 * remains the byte-verified artefact.
 */

#include <stdint.h>

void scatter_copy(uint32_t unused_r0, uint32_t *src, uint32_t *dst,
                  const uint32_t *end)
{
    while (dst < end) {
        *dst++ = *src++;
    }
}
