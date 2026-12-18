/* field32_store_off0x10__0833d9d2 — flash 0x0833D9D2, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Zeroes the word at obj+0x10. Identity not yet established; the signature is all that is claimed.
 * Naming: [confidence: unresolved] — see decomp/STYLE.md.
 *
 * Task Q cleanup: the body below was restructured from the Ghidra
 * export into source-shaped C (stdint types, natural control flow,
 * maintainer-level comments). Equivalence of the restructured body
 * to the original bytes is proven by the Unicorn semantic check in
 * tools/verify_c_cleanup.py (-Os: 13 seeded input cases (11 skipped): registers + memory writes identical.). The Ghidra original is in
 * git history. The asm leaf under the same stem, where one exists,
 * remains the byte-verified artefact.
 */

#include <stdint.h>

void field32_store_off0x10__0833d9d2(uint32_t *obj)
{
    obj[4] = 0; /* +0x10 */
}
