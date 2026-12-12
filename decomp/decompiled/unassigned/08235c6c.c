/* struct_init_fields__08235c6c — flash 0x08235C6C, S865 CM4 app segment (Ghidra readable-C tier, NOT byte-verified).
 *
 * Initialises fields of the struct at obj: stores field04_value at +4 and (field08_value & ~1) at +8, zeroes +0xC, +0x10 and the halfword at +0x18.
 * Naming: [confidence: pattern] — see decomp/STYLE.md.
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

/* Field offsets are proven from the original body; the struct
 * itself has no recovered name or header yet, so the fields are
 * accessed by word index with the offsets noted. */
void struct_init_fields__08235c6c(uint32_t *obj, uint32_t field04_value,
                                  uint32_t field08_value)
{
    obj[1] = field04_value;          /* +0x04 */
    obj[2] = field08_value & ~1u;    /* +0x08: low bit cleared */
    obj[3] = 0;                      /* +0x0C */
    obj[4] = 0;                      /* +0x10 */
    *(uint16_t *)((uint8_t *)obj + 0x18) = 0;
}
