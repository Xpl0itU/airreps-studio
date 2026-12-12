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

/* PEQ: 10 slots at 0xF27C+slot; coefficients are 10 int16 per band
 * (firmware-analysis.md §5, peq.ts). */
#define NVKEY_PEQ_SLOT_BASE    0xF27C
#define NVKEY_PEQ_SLOT_COUNT   10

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

#endif /* DECOMP_INCLUDE_NVKEY_H */
