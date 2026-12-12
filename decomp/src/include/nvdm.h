/*
 * nvdm.h — NVDM (non-volatile data management) record format and the
 * section checksum routine, S865 CM4 app.
 *
 * Provenance: every fact below is proven from the image or from an
 * independent ground truth, cited per item. See decomp/MODULES.md
 * (module "nvdm") and decomp/STYLE.md for the confidence scheme.
 *
 * Evidence:
 *  - Record layout: docs/firmware-analysis.md §3 (NVDM region of the
 *    unpacked image): 32 sectors x 4 KiB, each starting "NVDM",
 *    320 records; record header 20 B, struct <BBBBHBBHBBII>; a
 *    record's group/item name pair (e.g. "AB15"/"FC06") carries the
 *    NVKEY id (see include/nvkey.h).
 *  - Checksum: the 2-byte record checksum is the pair (sum of
 *    even-indexed bytes, sum of odd-indexed bytes), each mod 256,
 *    with the even/odd indexing RESTARTING at each of the record's
 *    three sections (header[1:20], names, data). Ground truth: the
 *    community builder's checksum() (scripts/build_ultra_launch.py,
 *    whose comment cites the firmware routine's address) and
 *    tools/test_checksum_semantics.py, which reproduces the stored
 *    checksums of all 320 records in the image (320/320).
 *  - The firmware routine itself is nvdm_cksum_section() at flash
 *    0x081E64C0 (src/nvdm/nvdm_cksum.c), semantically verified
 *    against that ground truth; it is NOT byte-identical when
 *    recompiled with GCC (ARM Compiler codegen differs), which the
 *    ledger records honestly.
 */
#ifndef DECOMP_INCLUDE_NVDM_H
#define DECOMP_INCLUDE_NVDM_H

#include <stdint.h>

/* NVDM record header: 20 bytes, layout <BBBBHBBHBBII in the image
 * (docs/firmware-analysis.md §3). Field semantics beyond the size are
 * not yet recovered; the header is modelled as opaque bytes plus the
 * trailing fields the format documentation names. */
#define NVDM_RECORD_HEADER_SIZE 20u

/* A record consists of three checksummed sections, in order:
 *   1. header bytes [1..20)  (byte 0 is excluded — proven by the
 *      builder ground truth reproducing all 320 stored checksums)
 *   2. the name bytes (group + item, NUL-separated in the image)
 *   3. the payload bytes
 * The even/odd byte-sum pair restarts at each section boundary. */
enum nvdm_section {
    NVDM_SECTION_HEADER = 0,
    NVDM_SECTION_NAMES  = 1,
    NVDM_SECTION_DATA   = 2
};

/* One section of the checksum: acc carries the running pair
 * (low byte = even-index sum, high byte = odd-index sum, each
 * mod 256); buf/len describe this section only, with section-local
 * indexing. Returns the updated pair. Firmware: flash 0x081E64C0. */
uint16_t nvdm_cksum_section(uint16_t acc, const uint8_t *buf, int len);

#endif /* DECOMP_INCLUDE_NVDM_H */
