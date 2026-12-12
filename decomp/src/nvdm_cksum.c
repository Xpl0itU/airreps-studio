/*
 * Candidate C reimplementation of the NVDM record checksum section routine
 * at flash 0x081E64C0 (app+0x1C4C0) in the S865 CM4 image.
 *
 * Semantics (ground truth: scripts/build_ultra_launch.py: checksum(),
 * whose comment cites this very address): an NVDM record's 2-byte checksum
 * is the pair (sum of even-indexed bytes, sum of odd-indexed bytes), each
 * mod 256, where the even/odd indexing RESTARTS at each of the record's
 * three sections (header[1:20], names, data). This routine processes ONE
 * section: it takes the running pair in r0 (low byte = even sum, high
 * byte = odd sum), adds the section's bytes with section-local indexing,
 * and returns the updated pair.
 *
 * Disassembly of the original (0x42 bytes) confirms exactly this,
 * including per-add truncation to 8 bits and the accumulator pair being
 * carried through the register-save area on the stack.
 */
#include <stdint.h>

uint16_t nvdm_cksum_section(uint16_t acc, const uint8_t *buf, int len)
{
    uint8_t even = (uint8_t)(acc & 0xff);
    uint8_t odd = (uint8_t)(acc >> 8);

    for (int i = 0; i < len; i++) {
        if (i & 1) {
            odd = (uint8_t)(odd + buf[i]);
        } else {
            even = (uint8_t)(even + buf[i]);
        }
    }
    return (uint16_t)(even | ((uint16_t)odd << 8));
}
