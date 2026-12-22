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
  type PeerDestination,
  type RaceFrame,
} from "./race";

export const RACE_STORAGE_READ_PAGE = RACE_CMD.STORAGE_PAGE_READ;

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

export const DUMP_PRESETS_AB1561M: DumpPreset[] = [
  {
    id: "rofs-chimes",
    label: "Chimes & Voice Prompts (ROFS)",
    description: "0x1EA000 · 740 KB (~20 sec) — AB1561M AirPods Max chimes & prompts",
    startAddr: 0x001ea000,
    length: 0x000b9000,
  },
  {
    id: "nvdm-config",
    label: "NVKEY / Settings & ANC Backup",
    description: "0x1E0000 · 40 KB (~2 sec) — AB1561M NVKEY table & identity backup",
    startAddr: 0x001e0000,
    length: 0x0000a000,
  },
  {
    id: "bootloader",
    label: "Bootloader & Partition Table",
    description: "0x000000 · 76 KB (~3 sec) — partition layout & FOTA bootloader",
    startAddr: 0x00000000,
    length: 0x00013000,
  },
  {
    id: "full-4mb",
    label: "Full 4 MB Flash Image",
    description: "0x000000 · 4 MB (~1–2 min) — complete AB1561M flash backup for modding",
    startAddr: 0x00000000,
    length: 0x00400000,
  },
];

export const DUMP_PRESETS_AB1562F: DumpPreset[] = [
  {
    id: "rofs-chimes",
    label: "Chimes & Voice Prompts (ROFS)",
    description: "0x1A6000 · 360 KB (~10 sec) — AB1562F 2 MB chimes & voice prompts",
    startAddr: 0x001a6000,
    length: 0x0005a000,
  },
  {
    id: "nvdm-config",
    label: "NVKEY / Settings & ANC Backup",
    description: "0x19B000 · 44 KB (~2 sec) — AB1562F NVKEY table & identity backup",
    startAddr: 0x0019b000,
    length: 0x0000b000,
  },
  {
    id: "bootloader",
    label: "Bootloader & Partition Table",
    description: "0x000000 · 80 KB (~3 sec) — partition layout & FOTA bootloader",
    startAddr: 0x00000000,
    length: 0x00014000,
  },
  {
    id: "full-2mb",
    label: "Full 2 MB Flash Image",
    description: "0x000000 · 2 MB (~35–60 sec) — complete AB1562F 2 MB flash backup for modding",
    startAddr: 0x00000000,
    length: 0x00200000,
  },
];

export const DUMP_PRESETS_AB1562: DumpPreset[] = [
  {
    id: "rofs-chimes",
    label: "Chimes & Voice Prompts (ROFS)",
    description: "0x1A6000 · 624 KB (~16 sec) — AB1562/1563 chimes & voice prompts",
    startAddr: 0x001a6000,
    length: 0x0009c000,
  },
  {
    id: "nvdm-config",
    label: "NVKEY / Settings & ANC Backup",
    description: "0x19B000 · 44 KB (~2 sec) — AB1562/1563 NVKEY table & identity backup",
    startAddr: 0x0019b000,
    length: 0x0000b000,
  },
  {
    id: "bootloader",
    label: "Bootloader & Partition Table",
    description: "0x000000 · 80 KB (~3 sec) — partition layout & FOTA bootloader",
    startAddr: 0x00000000,
    length: 0x00014000,
  },
  {
    id: "full-4mb",
    label: "Full 4 MB Flash Image",
    description: "0x000000 · 4 MB (~1–2 min) — complete AB1562/1563 flash backup for modding",
    startAddr: 0x00000000,
    length: 0x00400000,
  },
];

/**
 * Return flash dump presets matching the connected Airoha chip's actual SPI flash size
 * and partition layout (2 MB on AB1562F/S52, 4 MB on AB1561M/AB1562/AB1563, 8 MB on AB1571AM).
 */
export function getDumpPresetsForDevice(
  chipHint?: string | null,
  versionHint?: string | null,
): DumpPreset[] {
  const hint = `${chipHint ?? ""} ${versionHint ?? ""}`.toUpperCase();
  if (/AB1561|\bV?152\.|\bH20\b|\bH21\b|\bH22\b|\bH23\b|\bH230\b/.test(hint)) {
    return DUMP_PRESETS_AB1561M;
  }
  if (/AB1562F|(?:^|[^A-Z0-9])S52(?:$|[^A-Z0-9])|\bV?130\.6\.52\./.test(hint)) {
    return DUMP_PRESETS_AB1562F;
  }
  if (
    /AB156[23]|\bS505\b|\bH25\b|\bS62\b|\bS65\b|\bS45\b|\bS235\b|\bS305\b|\bS82\b|\bS400\b|\bV?310\.6\.|\bV?31\.6\./.test(
      hint,
    )
  ) {
    return DUMP_PRESETS_AB1562;
  }
  return DUMP_PRESETS;
}

/** Maximum custom flash dump ceiling (16 MiB) to prevent accidental OOM or uint32 overflow. */
export const MAX_CUSTOM_DUMP_END = 0x01000000;

export type CustomDumpRangeResult =
  | { ok: true; startAddr: number; length: number; pages: number; endAddr: number }
  | { ok: false; error: string };

/**
 * Parse and validate user-entered hex start address and length for custom read-only flash dumps.
 * Enforces 256-byte page alignment (matching RACE 0x0403) and a 16 MiB upper bound.
 */
export function parseCustomDumpRange(
  startText: string,
  lengthText: string,
): CustomDumpRangeResult {
  const parseHex = (raw: string): number | null => {
    const cleaned = raw.trim().replace(/^0x/i, "");
    if (!cleaned || !/^[0-9a-f]+$/i.test(cleaned)) return null;
    const n = Number.parseInt(cleaned, 16);
    return Number.isSafeInteger(n) && n >= 0 ? n : null;
  };
  const startAddr = parseHex(startText);
  if (startAddr === null) {
    return { ok: false, error: "Start address must be a valid hex number (e.g. 0x1A6000)." };
  }
  const length = parseHex(lengthText);
  if (length === null || length <= 0) {
    return { ok: false, error: "Length must be a positive hex byte count (e.g. 0x5A000)." };
  }
  if (startAddr % 256 !== 0) {
    return { ok: false, error: "Start address must be 256-byte (0x100) page-aligned." };
  }
  if (length % 256 !== 0) {
    return { ok: false, error: "Length must be a multiple of 256 bytes (0x100)." };
  }
  const endAddr = startAddr + length;
  if (endAddr > MAX_CUSTOM_DUMP_END) {
    return {
      ok: false,
      error: `Range exceeds the 16 MB safety limit (0x${MAX_CUSTOM_DUMP_END.toString(16).toUpperCase()}).`,
    };
  }
  return { ok: true, startAddr, length, pages: length / 256, endAddr };
}

/**
 * Error thrown by `dumpFlashRegion` when a read fails or is cancelled mid-dump.
 * Retains any contiguous pages already read so callers can still offer a partial download.
 */
export class FlashDumpError extends Error {
  readonly partialBytes: Uint8Array | null;
  readonly startAddr: number;
  readonly pagesRead: number;
  readonly pagesTotal: number;
  readonly failedAddr: number | null;
  readonly cancelled: boolean;

  constructor(
    message: string,
    info: {
      partialBytes: Uint8Array | null;
      startAddr: number;
      pagesRead: number;
      pagesTotal: number;
      failedAddr: number | null;
      cancelled: boolean;
    },
  ) {
    super(message);
    this.name = "FlashDumpError";
    this.partialBytes = info.partialBytes;
    this.startAddr = info.startAddr;
    this.pagesRead = info.pagesRead;
    this.pagesTotal = info.pagesTotal;
    this.failedAddr = info.failedAddr;
    this.cancelled = info.cancelled;
  }
}

export type DumpSide = "left" | "right";

export interface DualCupDumpStep {
  side: DumpSide;
  isPartner: boolean;
  peer?: PeerDestination;
}

export type DualCupDumpPlan =
  | { ok: true; steps: DualCupDumpStep[] }
  | { ok: false; reason: "unknown-side" | "no-selection" }
  | { ok: false; reason: "missing-partner"; missingSide: DumpSide };

/**
 * Plan which cup(s) to dump on a dual-chip headset (e.g. H25).
 * Never guesses Left/Right when the live audio channel probe hasn't confirmed
 * the connected agent side, and only requires a linked partner when the
 * opposite cup is selected.
 */
export function planDualCupDump(input: {
  agentSide: DumpSide | null;
  partnerPeer: PeerDestination | null;
  dumpLeft: boolean;
  dumpRight: boolean;
}): DualCupDumpPlan {
  if (!input.agentSide) {
    return { ok: false, reason: "unknown-side" };
  }
  const sides: DumpSide[] = [
    ...(input.dumpLeft ? (["left"] as const) : []),
    ...(input.dumpRight ? (["right"] as const) : []),
  ];
  if (sides.length === 0) {
    return { ok: false, reason: "no-selection" };
  }
  const steps: DualCupDumpStep[] = [];
  for (const side of sides) {
    const isPartner = side !== input.agentSide;
    if (isPartner && !input.partnerPeer) {
      return { ok: false, reason: "missing-partner", missingSide: side };
    }
    steps.push(
      isPartner && input.partnerPeer
        ? { side, isPartner: true, peer: input.partnerPeer }
        : { side, isPartner: false },
    );
  }
  return { ok: true, steps };
}

/**
 * Build a side-aware filename for dual-chip H25 dumps using the same
 * project/chip/version/side tokens as official FOTA packages, while keeping
 * the `_dump` suffix so a raw flash dump is never mistaken for a FOTA package.
 */
export function buildDualCupDumpFilename(input: {
  fotaCompany?: string | null;
  fotaModule?: string | null;
  firmwareVersion?: string | null;
  side: DumpSide;
  presetId: string;
}): string {
  const company =
    (input.fotaCompany ?? "H25").replace(/[\\/:*?"<>|]+/g, "").trim() || "H25";
  const chip =
    /AB15\d{2}[A-Z0-9]*/i.exec(input.fotaModule ?? "")?.[0]?.toUpperCase() ??
    "AB1562AE";
  const version = (input.firmwareVersion ?? "unknown").replace(
    /[^A-Za-z0-9._-]+/g,
    "_",
  );
  return `${company}_${chip}_${version}_${input.side}_${input.presetId}_dump.bin`;
}

/**
 * Validate a `STORAGE_READ_PAGE` (0x0403) reply against the requested storage
 * type and flash address. Shared by direct and relayed reads so a late reply
 * for another address or storage type can never be copied into the output.
 */
export function matchesStorageReadPageReply(
  { cmd, type, payload }: Pick<RaceFrame, "cmd" | "type" | "payload">,
  storageType: number,
  addr: number,
): boolean {
  if (cmd !== RACE_STORAGE_READ_PAGE || type !== RACE_TYPE_RESPONSE) return false;
  // A previous page can arrive after its timeout, even across a diagnostic
  // and a later dump. Only copy a page that echoes this exact request.
  // Some errors return just a status byte. Surface those without copying data.
  if (payload.length < 8) return payload.length > 0 && payload[0] !== 0;
  // The request and response differ. Replies carry two metadata bytes after
  // storage (byte 2 can be zero), then the little-endian page address at offset 4.
  if (payload[1] !== (storageType & 0xff)) return false;
  if (payload[0] === 0 && payload.length !== 8 + 256) return false;
  return (
    new DataView(payload.buffer, payload.byteOffset, payload.byteLength).getUint32(4, true) ===
    addr
  );
}

/**
 * Read a contiguous flash region using Airoha's read-only `STORAGE_READ_PAGE` (0x0403).
 * Pass `options.peer` to read the partner chip over the `0x0D01` relay.
 */
export async function dumpFlashRegion(
  race: RaceClient,
  startAddr: number,
  length: number,
  options: {
    storageType?: number;
    signal?: AbortSignal;
    /** When set, read the other cup's flash through the 0x0D01 relay. */
    peer?: PeerDestination;
    /** Optional side label for error messages (e.g. "left chip", "right chip"). */
    targetLabel?: string;
    /** How long to wait for one page. Default 3 s, or 5 s through the relay. */
    pageTimeoutMs?: number;
    onProgress: (p: DumpProgress) => void;
  },
): Promise<Uint8Array> {
  const storageType = options.storageType ?? 0;
  const pageTimeoutMs = options.pageTimeoutMs ?? (options.peer ? 5000 : 3000);
  const pageCount = Math.ceil(length / 256);
  const out = new Uint8Array(pageCount * 256).fill(0xff);
  const startedAt = Date.now();
  let pagesRead = 0;

  const makeError = (
    message: string,
    failedAddr: number | null,
    cancelled: boolean,
  ): FlashDumpError =>
    new FlashDumpError(message, {
      partialBytes: pagesRead > 0 ? out.slice(0, pagesRead * 256) : null,
      startAddr,
      pagesRead,
      pagesTotal: pageCount,
      failedAddr,
      cancelled,
    });

  for (let i = 0; i < pageCount; i++) {
    if (options.signal?.aborted) {
      throw makeError("Firmware dump cancelled.", null, true);
    }
    const addr = startAddr + i * 256;
    const reqPayload = new Uint8Array(6);
    const dv = new DataView(reqPayload.buffer);
    reqPayload[0] = storageType & 0xff;
    reqPayload[1] = 1; // 1 page
    dv.setUint32(2, addr, true);

    const frame = buildRaceFrame(RACE_STORAGE_READ_PAGE, reqPayload);
    const matchReply = (f: RaceFrame) =>
      matchesStorageReadPageReply(f, storageType, addr);
    let resp: RaceFrame;
    try {
      resp = options.peer
        ? await race.relayRaceFrame(
            frame,
            options.peer,
            RACE_STORAGE_READ_PAGE,
            RACE_TYPE_RESPONSE,
            pageTimeoutMs,
            matchReply,
          )
        : await race.request(frame, matchReply, pageTimeoutMs);
    } catch (e) {
      const msg = e instanceof Error ? e.message : String(e);
      throw makeError(msg, addr, Boolean(options.signal?.aborted));
    }

    if (options.signal?.aborted) {
      throw makeError("Firmware dump cancelled.", addr, true);
    }

    if (resp.payload.length !== 8 + 256 || resp.payload[0] !== 0) {
      const status = resp.payload[0];
      const statusStr =
        status !== undefined ? `0x${status.toString(16).toUpperCase()}` : "?";
      const boundaryHint =
        status === 0xfd && addr === 0x00200000
          ? " — reached end of 2 MB flash"
          : status === 0xfd && addr === 0x00400000
            ? " — reached end of 4 MB flash"
            : status === 0xfd && addr === 0x00800000
              ? " — reached end of 8 MB flash"
              : "";
      const targetHint = options.targetLabel
        ? ` on ${options.targetLabel}`
        : options.peer
          ? " on other cup"
          : "";
      throw makeError(
        `Flash read failed${targetHint} at 0x${addr.toString(16)} (status ${statusStr}${boundaryHint})`,
        addr,
        false,
      );
    }
    out.set(resp.payload.subarray(8, 8 + 256), i * 256);
    pagesRead = i + 1;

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

  return out.subarray(0, length);
}
