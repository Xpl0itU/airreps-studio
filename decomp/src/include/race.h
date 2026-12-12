/*
 * race.h — RACE (Airoha's host<->bud protocol) frame format and the
 * command ids the decompilation programme has proven.
 *
 * Evidence: docs/firmware-analysis.md §5 (frame layout, NVKEY
 * commands, FOTA flow) — itself cross-checked against Studio's
 * protocol implementation and ERNW's public RACE description;
 * decomp/s865-app-map.md (the CRC-8 routine's identity in-image).
 * Only facts stated there are recorded here.
 */
#ifndef DECOMP_INCLUDE_RACE_H
#define DECOMP_INCLUDE_RACE_H

#include <stdint.h>

/* Frame layout (firmware-analysis.md §5):
 *   [0]    head: 0x05 (0x15 while a FOTA session is active)
 *   [1]    type: 0x5A request / 0x5B response / 0x5D indication
 *   [2..3] length u16 LE (= 2 + payload length)
 *   [4..5] command id u16 LE
 *   [6..]  payload
 * There is NO CRC on RACE frames; framing is by head/type/length and
 * the stream parser resyncs on junk, capping length at 4096. The
 * only CRC in the system is the per-page CRC-8 of cmd 0x0402. */
#define RACE_HEAD              0x05
#define RACE_HEAD_FOTA         0x15
#define RACE_TYPE_REQUEST      0x5A
#define RACE_TYPE_RESPONSE     0x5B
#define RACE_TYPE_INDICATION   0x5D
#define RACE_MAX_LENGTH        4096

struct race_frame_header {
    uint8_t  head;
    uint8_t  type;
    uint16_t length;    /* 2 + payload length */
    uint16_t command;
};

/* Relay to the partner bud: the whole inner frame is wrapped in
 * cmd 0x0D01 with the AWS destination obtained via 0x0D00; the reply
 * arrives as a 0x5D indication embedding the inner response frame at
 * payload offset 2 (inner payload usable from offset 8). */
#define RACE_CMD_RELAY_QUERY   0x0D00
#define RACE_CMD_RELAY         0x0D01

/* FOTA page program: payload page = [crc8][addr u32][256 B data];
 * crc8 is CRC-8 poly 0x31, init 0, result bit-reversed — the
 * firmware routine at flash 0x081F7E14 (table-verified,
 * s865-app-map.md) implements exactly this CRC. */
#define RACE_CMD_FOTA_PAGE     0x0402
#define RACE_FOTA_PAGE_SIZE    256

#endif /* DECOMP_INCLUDE_RACE_H */
