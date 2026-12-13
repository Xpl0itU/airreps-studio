/*
 * Boot region code extent, band [0x07000, 0x08000) of flash
 * phys [0, 0x14000) — the AB1571AM first-stage bootloader
 * (Airoha IoT_SDK_for_BT_Audio_V3.10.0, board ab157x_evb).
 *
 * RECONSTRUCTION-ONLY: this region is rebuilt from source so the
 * emulator and the builds no longer depend on the capture; it is
 * never a flash target (the bootloader segment is untouchable).
 *
 * Provenance: the maintainer's Studio dumps of a real S865 bud.
 * The first capture was frame-corrected and hole-recovered by
 * tools/bootregion_parse.py + tools/bootregion_recover.py (the
 * dumper lost one byte per 256-byte page; 211 of the 320 lost
 * bytes were proven from that capture alone and 109 stayed
 * ambiguous with enumerated candidate sets). The corrected
 * re-capture (2026-12-13, tools/bootregion_retire.py) agreed
 * with all 211 proven bytes and retired the 109 — every byte
 * below is now the true byte, read directly from hardware;
 * the ledger (decomp/ledger-bootregion.json) records each
 * retired byte per function.
 *
 * Each function body below is its recovered bytes (.byte rows,
 * one decoded instruction per line, disassembly in the comment;
 * literal-pool words as .word). Tier "asm-bytes": byte-exact by
 * construction; promotion to instruction-level assembly and C
 * follows the pipeline ladder once a re-capture retires the
 * uncertain bytes. Census: decomp/census-bootregion.json.
 * Gate: tools/bootregion_build.py --verify.
 */
    .thumb
    .syntax unified
    .fpu fpv4-sp-d16

