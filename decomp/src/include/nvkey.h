/*
 * nvkey.h — NVKEY identifiers used by the TB firmware (S865/S705).
 *
 * NVKEYs are the key space of the NVDM store (see include/nvdm.h);
 * on the wire they are read/written with the RACE NVKEY commands
 * (see include/race.h).
 *
 * Evidence: docs/firmware-analysis.md §3/§5 (TB keys enumerated from
 * Studio's protocol implementation and the builders) and
 * docs/icloud-connect-analysis.md §2.1 (NVKEY 0xFC20). Each define
 * cites its source; ids not listed here are not yet attributed —
 * absence is not evidence they do not exist.
 */
#ifndef DECOMP_INCLUDE_NVKEY_H
#define DECOMP_INCLUDE_NVKEY_H

/* Device name, three records holding the same name in different
 * encodings/roles (firmware-analysis.md §5: "name 0xF203/0xF202/
 * 0x3901"; the NVDM copies are the ones the ULTRA builders patch —
 * catalogue: docs/ultra-delta-catalogue.md). */
#define NVKEY_NAME_3901        0x3901
#define NVKEY_NAME_F202        0xF202
#define NVKEY_NAME_F203        0xF203

/* EMP record (firmware-analysis.md §5). */
#define NVKEY_EMP              0xF204

/* PEQ custom slots, AB157x family (the TB target: S865 =
 * AB1571AM): preset coefficient base 0xE410, custom slots are
 * base + 28 = 0xE42C..0xE42F, 4 slots; each record holds 10
 * int16 per band (src/lib/peq.ts:333-363, PEQ_NVKEY_AB157X;
 * dsp-emu/docs/dsp-control-parameters.md §3.8). The values
 * 0xF27C / 10 previously here are the AB1562 legacy family
 * (preset base 0xF260, custom slots 0xF27C..0xF27F, also 4 —
 * peq.ts:346-356); "10" was bands per record, not slots, on
 * both families. Corrected in Task PB-B1 per INTEGRATION-MAP
 * §0. */
#define NVKEY_PEQ_SLOT_BASE    0xE42C
#define NVKEY_PEQ_SLOT_COUNT   4

/* Serial numbers: main / left bud / right bud (firmware-analysis.md
 * §5). The main serial is also the one Studio displays. */
#define NVKEY_SERIAL_MAIN      0xFB01
#define NVKEY_SERIAL_LEFT      0xFB17
#define NVKEY_SERIAL_RIGHT     0xFB18

/* Model string record (firmware-analysis.md §5). */
#define NVKEY_MODEL            0xFB02

/* Firmware version string record, e.g. "V310.1.865.10"
 * (firmware-analysis.md §5; also an NVDM-patched key in the ULTRA
 * builders). */
#define NVKEY_FW_VERSION       0xFC06

/* MagicPairing per-unit identity record (ULTRA patch layer):
 * 100-byte packed record, magic 'AMP1'; layout in
 * include/magicpairing.h (docs/icloud-connect-analysis.md §2.1). */
#define NVKEY_MAGICPAIRING     0xFC20

/* PA-1 ANC tuning delta records (Task PB): four 16-byte
 * versioned records in the programme's own FC block, mirroring
 * the four PEQ custom slots; layout, caps and checksum in
 * decomp/src/rust/anc_delta.rs. The PA-13 seal/occlusion
 * model-version byte rides inside this record layout (byte 5).
 * Registry confirmation (2026-12-31): 0xFC23..0xFC27 do not
 * appear in the stock NVDM registry table (102 entries at
 * segment raw 0x15EA38, S865 stock image) — runtime-created
 * items, like the PEQ custom slots. */
#define NVKEY_ANC_DELTA_SLOT0  0xFC23
#define NVKEY_ANC_DELTA_SLOT1  0xFC24
#define NVKEY_ANC_DELTA_SLOT2  0xFC25
#define NVKEY_ANC_DELTA_SLOT3  0xFC26
#define NVKEY_ANC_DELTA_BASE   NVKEY_ANC_DELTA_SLOT0
#define NVKEY_ANC_DELTA_COUNT  4

/* PA-15 wake-cause record (Task PB, worker B2's define, landed
 * here in the single Phase B nvkey.h edit): one byte recording
 * the last wake cause, written by the sleep/wake logging shim
 * (decomp/src/rust/teardown_log.rs). */
#define NVKEY_PB_WAKE_CAUSE    0xFC27

#endif /* DECOMP_INCLUDE_NVKEY_H */
