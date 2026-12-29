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
  PartnerRelayRejectedError,
  RACE_CMD,
  RACE_TYPE_RESPONSE,
  RaceClient,
  buildRaceFrame,
  type PeerDestination,
  type RaceFrame,
} from "./race";
import { createZip } from "./zipStore";

export const RACE_STORAGE_READ_PAGE = RACE_CMD.STORAGE_PAGE_READ;

/**
 * The AB1571AM boot region: flash phys [0x00000, 0x14000) — the first-stage
 * bootloader / resource-table area. No FOTA package covers it (every mover
 * destination starts at 0x14000), so the only way to obtain it is a live
 * read from a real bud. The fork's firmware emulator needs exactly this
 * region to carry the stock boot past its resource-table scan.
 */
export const BOOT_REGION_START_ADDR = 0x00000000;
export const BOOT_REGION_LENGTH = 0x00014000;
export const BOOT_REGION_FILE_NAME = "flash-boot-region_0x00000-0x14000.bin";

/** Preset-shaped descriptor for the dedicated boot-region dump button. */
export const BOOT_REGION_PRESET: DumpPreset = {
  id: "boot-region",
  label: "Dump boot region (0x0–0x14000)",
  description:
    "0x000000 · 80 KB (~3 sec) — the first 80 KB of flash; the region FOTA packages don't cover",
  startAddr: BOOT_REGION_START_ADDR,
  length: BOOT_REGION_LENGTH,
};

/**
 * The writable NVDM area ("area 1"): flash phys [0x408000, 0x428000).
 * A FOTA package ships only a *template* of this area (its NVDM
 * segment's mover destination is 0x408000); a provisioned bud's live
 * contents — the factory-written records host-init's persistence
 * writes maintain — exist only on the device. Unlike the flash
 * part's security registers (no host route exists to those), this
 * area is main-array flash, so the ordinary `STORAGE_READ_PAGE`
 * read reaches it in a normal session. The fork's firmware
 * emulator needs exactly these bytes to carry the stock boot past
 * the NVDM write engine's commit step (docs/fault-model.md,
 * Task BS).
 */
export const NVDM_AREA_START_ADDR = 0x00408000;
export const NVDM_AREA_LENGTH = 0x00020000;
export const NVDM_AREA_FILE_NAME = "flash-nvdm-area_0x408000-0x428000.bin";

/**
 * The second NVDM area ("area 0", registry id 7): flash phys
 * [0x7F0000, 0x800000). The 2026-12-14 evidence capture proved this
 * is the area the runtime actually churns — and the one the
 * state-restore loader reads: AB15/20F5 and AB15/20F6 live here, not
 * in area 1 (docs/evidence-arrival-report.md). Like area 1 it is
 * main-array flash, reached by the same `STORAGE_READ_PAGE` reads.
 * Since Task CT the evidence bundle carries both areas.
 */
export const NVDM_AREA0_START_ADDR = 0x007f0000;
export const NVDM_AREA0_LENGTH = 0x00010000;
export const NVDM_AREA0_FILE_NAME = "flash-nvdm-area0_0x7F0000-0x800000.bin";

/** Preset-shaped descriptor for the dedicated NVDM-area dump button. */
export const NVDM_AREA_PRESET: DumpPreset = {
  id: "nvdm-area",
  label: "Dump NVDM area (0x408000–0x428000)",
  description:
    "0x408000 · 128 KB (~4 sec) — the writable NVDM area; the live records a FOTA package only templates",
  startAddr: NVDM_AREA_START_ADDR,
  length: NVDM_AREA_LENGTH,
};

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
  // The request and response differ, and the two chip families lay the
  // header out differently — both are 8-byte headers with data at 8:
  // AB157x (capture-proven, docs/boot-region-dossier.md §2.5): pageCount
  // at byte 2, address LE32 at offset 3, reserved 0x00 at byte 7.
  // AB1561M (upstream #51): two metadata bytes after storage (byte 2
  // can be zero), address LE32 at offset 4. Accept either echo; the
  // exact-length check in dumpFlashRegion still rejects short/long
  // pages loudly.
  if (payload[1] !== (storageType & 0xff)) return false;
  // Over-long replies (multi-page bundles, late replies to an earlier
  // multi-page request) are not this request's page: ignore them. A
  // short reply with a matching echo falls through so the exact-length
  // check rejects it loudly instead of timing out.
  if (payload[0] === 0 && payload.length > 8 + 256) return false;
  const respDv = new DataView(payload.buffer, payload.byteOffset, payload.byteLength);
  return respDv.getUint32(3, true) === addr || respDv.getUint32(4, true) === addr;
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
    /**
     * Extra attempts for a page whose read goes unanswered (a lost frame
     * or a slow link). Default 2 (three attempts in total). An explicit
     * refusal — a status reply, or the connected bud rejecting the relay —
     * is an answer, not a lost frame, and is never retried.
     */
    pageRetries?: number;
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
    // One page, re-asked while its reads go unanswered: on a real link a
    // single lost frame must not kill a dump of tens of thousands of
    // pages. The reply matcher pins the answer to this exact address, so
    // a late reply to an earlier attempt is still this page's own bytes.
    const readPage = async (): Promise<RaceFrame> => {
      const maxAttempts = 1 + (options.pageRetries ?? 2);
      let lastError: unknown;
      for (let attempt = 1; attempt <= maxAttempts; attempt++) {
        if (attempt > 1 && options.signal?.aborted) break;
        try {
          return options.peer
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
          lastError = e;
          // The connected bud answered and refused the relay: final.
          if (e instanceof PartnerRelayRejectedError) break;
        }
      }
      const why = race.transport.connected ? "noAnswer" : "linkDropped";
      const line = sayWith(`${target}${hexAddress(addr)}: ${whyOf(lastError)}`, `flash.read.${why}`);
      throw makeError(line, addr, Boolean(options.signal?.aborted));
    };
    const resp = await readPage();

    if (options.signal?.aborted) {
      throw makeError(say("flash.read.cancelled"), addr, true);
    }

    // Response payload: [status(1), storageType(1), pageCount(1), addr(4),
    // reserved(1), data(256)] — an 8-byte header. Real hardware sends one
    // extra byte (0x00 in every page of the reference capture) between the
    // address field and the page data; parsing a 7-byte header shifts every
    // dumped page by one byte and drops its true last byte. Proven by the
    // S865 boot-region capture — see docs/boot-region-dossier.md §2.5.
    // (Upstream v1.10.3's 3af9d66 independently landed the identical parse.)
    // Upstream #51 (v1.13.0 range) tightened this to an exact-length check:
    // one complete page, no more, no less.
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

/**
 * The handler behind the Lab tab's dedicated boot-region button: reads
 * exactly flash phys [0, 0x14000) — 320 single-page `STORAGE_READ_PAGE`
 * requests, first at address 0, last covering 0x13F00–0x13FFF — and nothing
 * else. Read-only, like every dump in this module: it issues no program or
 * erase command. The result is exactly `BOOT_REGION_LENGTH` bytes, saved by
 * the UI under `BOOT_REGION_FILE_NAME`.
 */
export async function dumpBootRegion(
  race: RaceClient,
  options: {
    storageType?: number;
    signal?: AbortSignal;
    /** When set, read the partner cup's region through the 0x0D01 relay. */
    peer?: PeerDestination;
    targetLabel?: string;
    onProgress: (p: DumpProgress) => void;
  },
): Promise<Uint8Array> {
  return dumpFlashRegion(race, BOOT_REGION_START_ADDR, BOOT_REGION_LENGTH, options);
}

/**
 * The NVDM-area read the Lab tab's Task BT button was built on —
 * since Task CJ it is the NVDM leg of {@link dumpEmulatorEvidence}
 * (the standalone button is superseded by the evidence-bundle
 * button; this function and its tests are unchanged). Reads exactly
 * flash phys [0x408000, 0x428000) — 512 single-page
 * `STORAGE_READ_PAGE` requests, first at address 0x408000, last
 * covering 0x427F00–0x427FFF — and nothing else. Read-only, like
 * every dump in this module: it issues no program or erase command.
 * The result is exactly `NVDM_AREA_LENGTH` bytes, carried in the
 * evidence bundle under `NVDM_AREA_FILE_NAME`.
 */
export async function dumpNvdmArea(
  race: RaceClient,
  options: {
    storageType?: number;
    signal?: AbortSignal;
    /** When set, read the partner cup's area through the 0x0D01 relay. */
    peer?: PeerDestination;
    targetLabel?: string;
    onProgress: (p: DumpProgress) => void;
  },
): Promise<Uint8Array> {
  return dumpFlashRegion(race, NVDM_AREA_START_ADDR, NVDM_AREA_LENGTH, options);
}

/**
 * The area-0 counterpart of {@link dumpNvdmArea} (Task CT): reads
 * exactly flash phys [0x7F0000, 0x800000) — 256 single-page
 * `STORAGE_READ_PAGE` requests, first at address 0x7F0000, last
 * covering 0x7FFF00–0x7FFFFF — and nothing else. The 0x0403 request
 * carries the absolute flash address (uint32 LE), so no page
 * numbering changes at the 0x7F0000 boundary; the pre-existing
 * "nvdm-config" preset already reads across this range
 * ([0x7E0000, 0x800000)) through the same route. Read-only. The
 * result is exactly `NVDM_AREA0_LENGTH` bytes, carried in the
 * evidence bundle under `NVDM_AREA0_FILE_NAME`.
 */
export async function dumpNvdmArea0(
  race: RaceClient,
  options: {
    storageType?: number;
    signal?: AbortSignal;
    /** When set, read the partner cup's area through the 0x0D01 relay. */
    peer?: PeerDestination;
    targetLabel?: string;
    onProgress: (p: DumpProgress) => void;
  },
): Promise<Uint8Array> {
  return dumpFlashRegion(race, NVDM_AREA0_START_ADDR, NVDM_AREA0_LENGTH, options);
}

/**
 * The SPI flash part's security registers: three 256-byte OTP pages
 * (768 bytes total) in a space separate from the main array. Host-init's
 * factory calibration chain reads them on the device through the Read
 * Security Register command (0x48) — but Task BO proved, and Task CJ
 * re-verified on both stock and ULTRA v1.5.0, that NO host route reaches
 * them: the only reader is the calibration chain's own flag=1 raw read,
 * which no RACE or AT command can invoke (docs/fault-model.md, Task BO
 * and Task CJ addenda). The constant and file name exist so the
 * evidence bundle below has a defined place for the bytes if a route
 * is ever found, and so the emulator's intake
 * (`Ab1571Machine.setSecurityRegisters`) shares the vocabulary.
 */
export const SECURITY_REGISTERS_LENGTH = 0x300;
export const SECURITY_REGISTERS_FILE_NAME = "flash-security-registers_0x000-0x300.bin";

/** File name of the manifest inside the evidence bundle. */
export const EVIDENCE_MANIFEST_FILE_NAME = "manifest.json";
/** Download file name of the evidence bundle itself. */
export const EVIDENCE_BUNDLE_FILE_NAME = "airreps-emulator-evidence.zip";

/** Preset-shaped descriptor for the dedicated evidence-bundle button. */
export const EVIDENCE_PRESET: DumpPreset = {
  id: "emulator-evidence",
  label: "Dump emulator evidence (NVDM areas + security registers)",
  description:
    "One .zip bundle: both live NVDM areas + a manifest with the reported firmware identity; the security registers have no host route (see manifest)",
  startAddr: NVDM_AREA_START_ADDR,
  length: NVDM_AREA_LENGTH + NVDM_AREA0_LENGTH,
};

/** Firmware variant, classified from the reported version string. */
export type FirmwareVariant = "stock" | "ultra" | "custom" | "other" | "unknown";

/**
 * The variant classification rule, recorded in every manifest so the
 * label is never a guess: the raw reported version string is matched
 * case-insensitively — contains "ULTRA" → ultra; contains "CUSTOM" →
 * custom; contains "PATCH" or "ARCADE" (the known one-off build tags)
 * → other; any other non-empty string → stock; no string → unknown.
 * Community builds tag their FC06 version string (ULTRA v1.5.0 ships
 * `V310.1.865.10.ULTRA.v1.5.0`; the fork's own builds ship
 * `….CUSTOM.v2`), so the tag is the variant evidence the firmware
 * itself reports.
 */
export const FIRMWARE_VARIANT_RULE =
  'case-insensitive substring match on the reported version string: "ULTRA" → ultra, "CUSTOM" → custom, "PATCH"/"ARCADE" → other, any other non-empty string → stock, none → unknown';

export function classifyFirmwareVariant(reportedVersion: string | null): FirmwareVariant {
  if (!reportedVersion) return "unknown";
  if (/ultra/i.test(reportedVersion)) return "ultra";
  if (/custom/i.test(reportedVersion)) return "custom";
  if (/patch|arcade/i.test(reportedVersion)) return "other";
  return "stock";
}

/** Connect-time identity the UI already holds, used as a fallback. */
export interface EvidenceIdentityHint {
  firmwareVersion?: string | null;
  sdkVersion?: string | null;
  buildInfo?: string[];
}

export interface EvidenceNvdmLeg {
  status: "ok";
  file: string;
  startAddr: number;
  length: number;
  sha256: string;
}

export interface EvidenceSecurityRegisterLeg {
  status: "ok" | "no-host-route";
  obtained: boolean;
  /** Bundle file name when obtained, otherwise null. */
  file: string | null;
  /** Bytes obtained (0 when the leg has no route). */
  length: number;
  sha256: string | null;
  detail: string;
}

export interface EvidenceManifest {
  format: "airreps-emulator-evidence-v1";
  createdAt: string;
  firmware: {
    /** The raw version string the firmware reported (NVKEY 0xFC06), verbatim. */
    reportedVersion: string | null;
    variant: FirmwareVariant;
    variantRule: string;
    sdkVersion: string | null;
    buildInfo: string[];
  };
  legs: {
    nvdmArea: EvidenceNvdmLeg;
    /**
     * Area 0 ([0x7F0000, 0x800000)) — present in every bundle
     * produced since Task CT. Optional in the type because bundles
     * produced before Task CT carry area 1 only and remain valid:
     * a reader must treat a missing leg as "not captured", never
     * as an error.
     */
    nvdmArea0?: EvidenceNvdmLeg;
    securityRegisters: EvidenceSecurityRegisterLeg;
  };
}

export interface EvidenceBundleResult {
  /** The .zip bundle bytes to download. */
  bundle: Uint8Array;
  fileName: string;
  manifest: EvidenceManifest;
  nvdmArea: Uint8Array;
  /** NVDM area 0 ([0x7F0000, 0x800000)); always captured (Task CT). */
  nvdmArea0: Uint8Array;
  /** The register bytes when a route obtained them, otherwise null. */
  securityRegisters: Uint8Array | null;
}

async function sha256Hex(bytes: Uint8Array): Promise<string> {
  const digest = await crypto.subtle.digest("SHA-256", bytes as BufferSource);
  return Array.from(new Uint8Array(digest), (b) => b.toString(16).padStart(2, "0")).join("");
}

/**
 * One candidate host route to the security registers. A route may be
 * added here only when firmware analysis proves it reaches the
 * registers read-only; `attempt` returns the 768 bytes, or null when
 * the route does not yield them. The Program Security Register path
 * (flag=2) and any other write/program command are permanently
 * excluded — this list is for reads only.
 */
interface SecurityRegisterRoute {
  id: string;
  attempt: (race: RaceClient) => Promise<Uint8Array | null>;
}

/**
 * The viable routes, as established by the firmware analysis: NONE.
 * Task BO mapped every host-visible surface on stock (RACE 0x0403's
 * storage-type gate rejects every type but the main array; AT+SFLASH
 * exposes only the JEDEC ID and UID; the checked dispatch that reaches
 * the registers has exactly one caller — the calibration chain's
 * flag=1 raw read — and no host handler reaches it). Task CJ
 * re-verified that map mechanically and extended it to ULTRA v1.5.0:
 * the whole ULTRA CM4 delta is the catalogue's accounted set, the
 * storage surface is byte-identical to stock, and the MagicPairing
 * module's stock-function directory contains no storage function.
 * With no viable route, the attempt below performs no sends at all —
 * the register leg's honest outcome is the manifest record, not
 * traffic the firmware would only reject.
 */
const SECURITY_REGISTER_ROUTES: readonly SecurityRegisterRoute[] = [];

const SECURITY_REGISTER_NO_ROUTE_DETAIL =
  "No host route to the SPI flash security registers exists on stock or ULTRA v1.5.0 firmware " +
  "(Task BO dispatch map, mechanically re-verified and extended to ULTRA by Task CJ — " +
  "emulator/docs/fault-model.md): the only reader is the calibration chain's flag=1 raw read, " +
  "which no RACE or AT command reaches, and ULTRA changes none of that surface. The 768 bytes " +
  "can only be read off the physical flash part (external SPI read). No read was attempted " +
  "over the host link, because no viable route exists to attempt.";

async function attemptSecurityRegisterRead(
  race: RaceClient,
): Promise<{ bytes: Uint8Array; routeId: string } | null> {
  for (const route of SECURITY_REGISTER_ROUTES) {
    try {
      const bytes = await route.attempt(race);
      if (bytes && bytes.length === SECURITY_REGISTERS_LENGTH) {
        return { bytes, routeId: route.id };
      }
    } catch {
      // A route that errors yields nothing; the next one is tried.
    }
  }
  return null;
}

/**
 * The firmware's reported version: a fresh NVKEY 0xFC06 read through
 * the session's RaceClient — the same read the transport performs at
 * connect. Returns the string verbatim (trailing NUL padding stripped),
 * or null when the read yields nothing.
 */
async function readReportedFirmwareVersion(
  race: RaceClient,
  timeoutMs: number,
): Promise<string | null> {
  try {
    const raw = await race.readNvkey(0xfc06, timeoutMs);
    if (!raw || raw.length === 0) return null;
    const text = new TextDecoder().decode(raw).replace(/\0+$/, "");
    return text.length > 0 ? text : null;
  } catch {
    return null;
  }
}

/**
 * The handler behind the Lab tab's evidence-bundle button — one click
 * that collects both inputs the fork's firmware emulator needs for a
 * genuine-state boot:
 *
 *   1. Identity: the connected firmware's reported version (fresh
 *      NVKEY 0xFC06 read; the caller's connect-time identity as
 *      fallback), recorded verbatim in the manifest, with the variant
 *      classified from it by {@link FIRMWARE_VARIANT_RULE}. Stock,
 *      ULTRA and custom builds are all handled the same way — the
 *      NVDM read below rides the stock 0x0403 path, which Task CJ
 *      verified byte-identical in ULTRA, so the variant cannot break
 *      the framing (the hardware-true 8-byte header the dumper tests
 *      pin).
 *   2. Security registers: attempted through every viable host route
 *      — currently none (see {@link SECURITY_REGISTER_ROUTES}); the
 *      manifest records the no-route verdict precisely.
 *   3. NVDM areas: BOTH live areas — area 1 via {@link dumpNvdmArea}
 *      and area 0 via {@link dumpNvdmArea0} (Task CT; area 0 is
 *      where the state-restore records 20F5/20F6 live) — read-only
 *      0x0403 page reads. Both legs must succeed — a failure fails
 *      the whole dump, exactly like the button it supersedes.
 *      Bundles produced before Task CT carry area 1 only; the
 *      manifest's `nvdmArea0` leg is absent there, not failed.
 *
 * The download is ONE bundle ({@link EVIDENCE_BUNDLE_FILE_NAME}, a
 * stored ZIP written by src/lib/zipStore.ts): the NVDM areas under
 * their file names, the register bytes under
 * {@link SECURITY_REGISTERS_FILE_NAME} when obtained, and
 * `manifest.json`. A partial bundle — NVDM + the honest no-route
 * manifest record — is the expected outcome today, not an error.
 */
export async function dumpEmulatorEvidence(
  race: RaceClient,
  options: {
    identity?: EvidenceIdentityHint;
    signal?: AbortSignal;
    /** Bound for the identity read; the dump itself is unaffected. */
    identityTimeoutMs?: number;
    onProgress: (p: DumpProgress) => void;
  },
): Promise<EvidenceBundleResult> {
  const hint = options.identity ?? {};
  const fresh = await readReportedFirmwareVersion(race, options.identityTimeoutMs ?? 1500);
  const reportedVersion = fresh ?? hint.firmwareVersion ?? null;

  const regAttempt = await attemptSecurityRegisterRead(race);

  // Progress is reported across both NVDM legs as one read:
  // area 1's 512 pages, then area 0's 256 pages.
  const totalPages = (NVDM_AREA_LENGTH + NVDM_AREA0_LENGTH) / 256;
  const legProgress =
    (pageOffset: number) =>
    (p: DumpProgress): void => {
      const pagesRead = pageOffset + p.pagesRead;
      options.onProgress({
        pagesRead,
        pagesTotal: totalPages,
        bytesRead: pagesRead * 256,
        bytesTotal: totalPages * 256,
        percent: Math.round((pagesRead / totalPages) * 100),
        etaSeconds: p.etaSeconds,
      });
    };

  const nvdmArea = await dumpNvdmArea(race, {
    signal: options.signal,
    onProgress: legProgress(0),
  });
  const nvdmArea0 = await dumpNvdmArea0(race, {
    signal: options.signal,
    onProgress: legProgress(NVDM_AREA_LENGTH / 256),
  });

  const manifest: EvidenceManifest = {
    format: "airreps-emulator-evidence-v1",
    createdAt: new Date().toISOString(),
    firmware: {
      reportedVersion,
      variant: classifyFirmwareVariant(reportedVersion),
      variantRule: FIRMWARE_VARIANT_RULE,
      sdkVersion: hint.sdkVersion ?? null,
      buildInfo: hint.buildInfo ?? [],
    },
    legs: {
      nvdmArea: {
        status: "ok",
        file: NVDM_AREA_FILE_NAME,
        startAddr: NVDM_AREA_START_ADDR,
        length: nvdmArea.length,
        sha256: await sha256Hex(nvdmArea),
      },
      nvdmArea0: {
        status: "ok",
        file: NVDM_AREA0_FILE_NAME,
        startAddr: NVDM_AREA0_START_ADDR,
        length: nvdmArea0.length,
        sha256: await sha256Hex(nvdmArea0),
      },
      securityRegisters: regAttempt
        ? {
            status: "ok",
            obtained: true,
            file: SECURITY_REGISTERS_FILE_NAME,
            length: regAttempt.bytes.length,
            sha256: await sha256Hex(regAttempt.bytes),
            detail: `Read through host route "${regAttempt.routeId}".`,
          }
        : {
            status: "no-host-route",
            obtained: false,
            file: null,
            length: 0,
            sha256: null,
            detail: SECURITY_REGISTER_NO_ROUTE_DETAIL,
          },
    },
  };

  const entries = [
    { name: NVDM_AREA_FILE_NAME, data: nvdmArea },
    { name: NVDM_AREA0_FILE_NAME, data: nvdmArea0 },
  ];
  if (regAttempt) {
    entries.push({ name: SECURITY_REGISTERS_FILE_NAME, data: regAttempt.bytes });
  }
  entries.push({
    name: EVIDENCE_MANIFEST_FILE_NAME,
    data: new TextEncoder().encode(JSON.stringify(manifest, null, 2)),
  });

  return {
    bundle: createZip(entries),
    fileName: EVIDENCE_BUNDLE_FILE_NAME,
    manifest,
    nvdmArea,
    nvdmArea0,
    securityRegisters: regAttempt?.bytes ?? null,
  };
}
