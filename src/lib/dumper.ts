/**
 * Read-only Browser Firmware Dumper for Airoha AB157x/AB156x earbuds (`RACE 0x0403`).
 * Reads internal SPI flash pages (`256 bytes` each) without modifying a single byte,
 * letting the AirReps community back up or dump new firmware releases directly from Chrome.
 */

import {
  RACE_CMD,
  RACE_TYPE_RESPONSE,
  RaceClient,
  buildRaceFrame,
} from "./race";

export const RACE_STORAGE_READ_PAGE = 0x0403;

export interface DumpProgress {
  pagesRead: number;
  pagesTotal: number;
  bytesRead: number;
  bytesTotal: number;
  percent: number;
  etaSeconds: number | null;
}

export interface DumpPreset {
  id: string;
  label: string;
  description: string;
  startAddr: number;
  length: number;
}

export const DUMP_PRESETS: DumpPreset[] = [
  {
    id: "rofs-chimes",
    label: "Chimes & Voice Prompts (ROFS)",
    description: "0x46F000 · 192 KB (~5 sec) — all MP3 chimes & voice prompts",
    startAddr: 0x0046f000,
    length: 0x00030000,
  },
  {
    id: "nvdm-config",
    label: "NVDM / Settings & ANC Backup",
    description:
      "0x7E0000 · 128 KB (~4 sec) — backup serial, ANC, EQ & settings",
    startAddr: 0x007e0000,
    length: 0x00020000,
  },
  {
    id: "bootloader",
    label: "Bootloader & Partition Table",
    description:
      "0x000000 · 80 KB (~3 sec) — partition layout & FOTA bootloader",
    startAddr: 0x00000000,
    length: 0x00014000,
  },
  {
    id: "full-8mb",
    label: "Full 8 MB Flash Image",
    description:
      "0x000000 · 8 MB (~2–4 min) — complete firmware backup for modding",
    startAddr: 0x00000000,
    length: 0x00800000,
  },
];

/**
 * Read a contiguous flash region using Airoha's read-only `STORAGE_READ_PAGE` (0x0403).
 */
export async function dumpFlashRegion(
  race: RaceClient,
  startAddr: number,
  length: number,
  options: {
    storageType?: number;
    signal?: AbortSignal;
    onProgress: (p: DumpProgress) => void;
  },
): Promise<Uint8Array> {
  const storageType = options.storageType ?? 0;
  const pageCount = Math.ceil(length / 256);
  const out = new Uint8Array(pageCount * 256).fill(0xff);
  const startedAt = Date.now();

  for (let i = 0; i < pageCount; i++) {
    if (options.signal?.aborted) {
      throw new Error("Firmware dump cancelled.");
    }
    const addr = startAddr + i * 256;
    const reqPayload = new Uint8Array(6);
    const dv = new DataView(reqPayload.buffer);
    reqPayload[0] = storageType & 0xff;
    reqPayload[1] = 1; // 1 page
    dv.setUint32(2, addr, true);

    const resp = await race.request(
      buildRaceFrame(RACE_STORAGE_READ_PAGE, reqPayload),
      (f) => f.cmd === RACE_STORAGE_READ_PAGE && f.type === RACE_TYPE_RESPONSE,
      3000,
    );

    // Response payload: [status(1), storageType(1), pageCount(1), addr(4), data(256)]
    if (resp.payload.length < 7 + 256 || resp.payload[0] !== 0) {
      throw new Error(
        `Flash read failed at 0x${addr.toString(16)} (status ${resp.payload[0] ?? "?"})`,
      );
    }
    out.set(resp.payload.subarray(7, 7 + 256), i * 256);

    if (i % 8 === 0 || i + 1 === pageCount) {
      const done = i + 1;
      const elapsedSec = Math.max(0.05, (Date.now() - startedAt) / 1000);
      const rate = done / elapsedSec;
      const eta = rate > 0 ? Math.ceil((pageCount - done) / rate) : null;
      options.onProgress({
        pagesRead: done,
        pagesTotal: pageCount,
        bytesRead: done * 256,
        bytesTotal: pageCount * 256,
        percent: Math.round((done / pageCount) * 100),
        etaSeconds: eta,
      });
    }
  }

  // Keep unused import clean if needed
  void RACE_CMD;
  return out.subarray(0, length);
}
