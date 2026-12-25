/**
 * Read-only Browser Firmware Dumper for Airoha AB157x/AB156x earbuds (`RACE 0x0403`).
 * Reads internal SPI flash pages (`256 bytes` each) without modifying a single byte,
 * letting the AirReps community back up or dump new firmware releases directly from Chrome.
 */

import type { MessageKey } from "../i18n/en";
import type { TextParams } from "../i18n/format";
import { hexAddress, sayWith, whyOf } from "./flashText";
import { say, type Said } from "./say";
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
  /** English, for the log. The screen shows `text`. */
  label: string;
  description: string;
  /** Left out for a range the owner typed in. */
  text?: { label: Said["text"]; description: Said["text"] };
  startAddr: number;
  length: number;
}

/** What a choice reads. The four are the same for every chip, only the addresses differ. */
type DumpPart = "chimes" | "settings" | "boot" | "full";

const sizeLabel = (bytes: number) =>
  bytes >= 0x100000 ? `${bytes / 0x100000} MB` : `${bytes / 1024} KB`;

function preset(
  id: string,
  part: DumpPart,
  startAddr: number,
  length: number,
  /** Seconds, or minutes for the whole firmware. */
  time: string,
): DumpPreset {
  const size = sizeLabel(length);
  const address = `0x${startAddr.toString(16).toUpperCase().padStart(6, "0")}`;
  const label = say(`flash.read.part.${part}`, { size });
  const description = say(`flash.read.part.${part}Desc`, { address, size, time });
  return {
    id,
    label: label.message,
    description: description.message,
    text: { label: label.text, description: description.text },
    startAddr,
    length,
  };
}

export const DUMP_PRESETS: DumpPreset[] = [
  preset("rofs-chimes", "chimes", 0x0046f000, 0x00030000, "5"),
  preset("nvdm-config", "settings", 0x007e0000, 0x00020000, "4"),
  preset("bootloader", "boot", 0x00000000, 0x00014000, "3"),
  preset("full-8mb", "full", 0x00000000, 0x00800000, "2–4"),
];

export const DUMP_PRESETS_AB1561M: DumpPreset[] = [
  preset("rofs-chimes", "chimes", 0x001ea000, 0x000b9000, "20"),
  preset("nvdm-config", "settings", 0x001e0000, 0x0000a000, "2"),
  preset("bootloader", "boot", 0x00000000, 0x00013000, "3"),
  preset("full-4mb", "full", 0x00000000, 0x00400000, "1–2"),
];

export const DUMP_PRESETS_AB1562F: DumpPreset[] = [
  preset("rofs-chimes", "chimes", 0x001a6000, 0x0005a000, "10"),
  preset("nvdm-config", "settings", 0x0019b000, 0x0000b000, "2"),
  preset("bootloader", "boot", 0x00000000, 0x00014000, "3"),
  preset("full-2mb", "full", 0x00000000, 0x00200000, "1"),
];

export const DUMP_PRESETS_AB1562: DumpPreset[] = [
  preset("rofs-chimes", "chimes", 0x001a6000, 0x0009c000, "16"),
  preset("nvdm-config", "settings", 0x0019b000, 0x0000b000, "2"),
  preset("bootloader", "boot", 0x00000000, 0x00014000, "3"),
  preset("full-4mb", "full", 0x00000000, 0x00400000, "1–2"),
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
  /** `error` is English, for the log. The screen shows `text`. */
  | { ok: false; error: string; text: Said["text"] };

const badRange = (key: MessageKey, params?: TextParams): CustomDumpRangeResult => {
  const { message, text } = say(key, params);
  return { ok: false, error: message, text };
};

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
    return badRange("flash.read.range.start");
  }
  const length = parseHex(lengthText);
  if (length === null || length <= 0) {
    return badRange("flash.read.range.length");
  }
  if (startAddr % 256 !== 0) {
    return badRange("flash.read.range.startStep");
  }
  if (length % 256 !== 0) {
    return badRange("flash.read.range.lengthStep");
  }
  const endAddr = startAddr + length;
  if (endAddr > MAX_CUSTOM_DUMP_END) {
    return badRange("flash.read.range.tooLong", { size: sizeLabel(MAX_CUSTOM_DUMP_END) });
  }
  return { ok: true, startAddr, length, pages: length / 256, endAddr };
}

/**
 * Error thrown by `dumpFlashRegion` when a read fails or is cancelled mid-dump.
 * Retains any contiguous pages already read so callers can still offer a partial download.
 */
export class FlashDumpError extends Error {
  /** What to show; missing when only a log message was given. */
  readonly text?: Said["text"];
  readonly partialBytes: Uint8Array | null;
  readonly startAddr: number;
  readonly pagesRead: number;
  readonly pagesTotal: number;
  readonly failedAddr: number | null;
  readonly cancelled: boolean;

  constructor(
    what: Said | string,
    info: {
      partialBytes: Uint8Array | null;
      startAddr: number;
      pagesRead: number;
      pagesTotal: number;
      failedAddr: number | null;
      cancelled: boolean;
    },
  ) {
    super(typeof what === "string" ? what : what.message);
    this.name = "FlashDumpError";
    if (typeof what !== "string") this.text = what.text;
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
    /** Which chip this is, for the log (e.g. "left chip", "right chip"). */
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
  /** Which chip an error is about, on a headset with one in each cup. */
  const target = options.targetLabel
    ? `${options.targetLabel}, `
    : options.peer
      ? "other cup, "
      : "";

  const makeError = (
    what: Said,
    failedAddr: number | null,
    cancelled: boolean,
  ): FlashDumpError =>
    new FlashDumpError(what, {
      partialBytes: pagesRead > 0 ? out.slice(0, pagesRead * 256) : null,
      startAddr,
      pagesRead,
      pagesTotal: pageCount,
      failedAddr,
      cancelled,
    });

  for (let i = 0; i < pageCount; i++) {
    if (options.signal?.aborted) {
      throw makeError(say("flash.read.cancelled"), null, true);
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
      const why = race.transport.connected ? "noAnswer" : "linkDropped";
      const line = sayWith(`${target}${hexAddress(addr)}: ${whyOf(e)}`, `flash.read.${why}`);
      throw makeError(line, addr, Boolean(options.signal?.aborted));
    }

    if (options.signal?.aborted) {
      throw makeError(say("flash.read.cancelled"), addr, true);
    }

    if (resp.payload.length !== 8 + 256 || resp.payload[0] !== 0) {
      const status = resp.payload[0];
      // Reading past the end of the memory: the preset or range is for a bigger chip.
      const isEnd = status === 0xfd && [0x200000, 0x400000, 0x800000].includes(addr);
      const detail = [
        `${target}${hexAddress(addr)}`,
        status === undefined ? "empty reply" : `status 0x${status.toString(16).toUpperCase()}`,
        ...(isEnd ? [`reached end of ${sizeLabel(addr)} flash`] : []),
      ].join(", ");
      throw makeError(
        isEnd
          ? sayWith(detail, "flash.read.end", { size: sizeLabel(addr) })
          : sayWith(detail, "flash.read.refused"),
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
