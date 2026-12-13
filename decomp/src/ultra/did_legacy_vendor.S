/*
 * did_legacy_vendor.S — the DID legacy PnP record's VendorId byte
 * as a source data definition (design P5 in
 * docs/icloud-connect-analysis.md; audit in
 * decomp/magicpairing-native-integration.md §2/P5).
 *
 * The buds' full PnP record already presents VendorId 0x004C
 * (Apple). A second, minimal legacy PnP record still presents
 * 0x0094 (Airoha). This file is the corrected vendor byte (0x4C)
 * as ordinary source data. It is OPT-IN: the segment build places
 * this 1-byte section at the per-model record address
 * (865 0x0832938D, 705 0x08321289 — data of record in
 * src/magicpairing/targets.json, "did_vendor") only under
 * --did-apple-vendor; the default build keeps shipped parity
 * (the stock byte stays residue). No byte is written into a built
 * image in either profile: with the profile on, the linker places
 * this section and the residue carve leaves the byte out.
 */
    .section .rodata.did_vendor, "a", %progbits
    .global did_legacy_vendor_byte
did_legacy_vendor_byte:
    .byte 0x4C
    .size did_legacy_vendor_byte, .-did_legacy_vendor_byte
