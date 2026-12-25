/**
 * Read-only "iPhone identity check" for AirPods Pro 3 V7 TB (project S865) and
 * AirPods Pro 2 V5.3 TB (project S705).
 *
 * At boot this firmware loads eight identity records as one set. If any one of them
 * is not stored or too long, or the first one (the Apple mode switch) holds 0, the
 * earbuds never send their device-information message to the iPhone: iOS then shows the
 * model and serial number as unknown and may hide features. ULTRA v1.7.0 and later need
 * only three of the eight (see `IdentityRules.fillsGaps`).
 *
 * This module reads those eight records from the connected bud, and from its partner
 * through the relay, and classifies what it finds. It never writes.
 *
 * Privacy: serial numbers and the build number identify a unit. Their bytes are
 * dropped as soon as the length is known, so a result holds, per record, only whether
 * it is stored and how long it is, plus the mode byte and the model number. The reads
 * are also marked private, which keeps their replies out of the packet console. Nothing
 * else can reach the screen, a log or a problem report from here.
 */

import {
  PartnerRelayRejectedError,
  RACE_CMD,
  buildWriteNvkeyFrame,
  type NvkeyReadOptions,
  type PeerDestination,
  type RaceFrame,
} from "./race";
import { StudioError } from "./say";

/** FlyCC projects the finding is verified for. Other AB157x models are not offered the check. */
export const IPHONE_IDENTITY_PROJECTS: ReadonlySet<string> = new Set(["S865", "S705"]);

export type IdentityRecordId =
  | "mode"
  | "serial"
  | "serialLeft"
  | "serialRight"
  | "model"
  | "maker"
  | "build"
  | "extra";

/** The eight records, in the order the firmware loads them. */
export const IDENTITY_RECORDS = [
  { key: 0xfb00, id: "mode" },
  { key: 0xfb01, id: "serial" },
  { key: 0xfb17, id: "serialLeft" },
  { key: 0xfb18, id: "serialRight" },
  { key: 0xfb02, id: "model" },
  { key: 0xfb07, id: "maker" },
  { key: 0xfb19, id: "build" },
  { key: 0xfb24, id: "extra" },
] as const satisfies ReadonlyArray<{ key: number; id: IdentityRecordId }>;

const MODE_KEY = 0xfb00;
const MODEL_KEY = 0xfb02;
const FW_VERSION_KEY = 0xfc06;
/**
 * What a model number looks like (`A3065`). The model record is the one value that is
 * shown and reported, so anything else stored there (a serial put in the wrong record,
 * say) is treated like the other records: present, with a length, and no value.
 */
const MODEL_NUMBER = /^A\d{4}$/;

/**
 * - `present`: the bud answered with stored bytes.
 * - `missing`: the bud answered, and the answer says nothing is stored. This is the finding.
 * - `unreadable`: no usable answer (timeout, dropped link, malformed reply). Not a finding.
 */
export type IdentityRecordState = "present" | "missing" | "unreadable";

export interface IdentityRecordResult {
  key: number;
  id: IdentityRecordId;
  state: IdentityRecordState;
  /** Stored length in bytes: 0 when missing, null when it could not be read. */
  length: number | null;
}

export interface IdentityRules {
  /**
   * Room for each record in the firmware's copy of the set. When a stored value is longer the
   * read fails, exactly as if the record were missing. Followed in the 865.10 and 705.59 code and
   * run in an emulator: 12 bytes in `0xFB01` are sent, 13 are not.
   */
  maxLength: Record<IdentityRecordId, number>;
  /**
   * True for ULTRA v1.7.0 and later. They need only the records in `REQUIRED_RECORDS` and send a
   * built-in default for any other one that is missing or too long. Every other firmware drops the
   * whole set.
   */
  fillsGaps: boolean;
}

const REQUIRED_RECORDS: ReadonlySet<IdentityRecordId> = new Set(["mode", "serial", "model"]);

/** What this model and firmware accept. Without a project: the Pro 3 V7 TB on official firmware. */
export function identityRules(
  project?: string | null,
  firmwareVersion?: string | null,
): IdentityRules {
  const side = project === "S705" ? 12 : 18;
  return {
    maxLength: {
      mode: 1,
      serial: 12,
      serialLeft: side,
      serialRight: side,
      model: 5,
      maker: 10,
      build: 8,
      extra: 2,
    },
    fillsGaps: /^V?310\.1\.(865\.10|705\.59)\.ULTRA\.v1\.[78]/i.test((firmwareVersion ?? "").trim()),
  };
}

export function isIdentityRecordTooLong(record: IdentityRecordResult, rules: IdentityRules): boolean {
  return record.length !== null && record.length > rules.maxLength[record.id];
}

/** A record this firmware can do without: it sends a default in its place. */
export function isIdentityRecordOptional(id: IdentityRecordId, rules: IdentityRules): boolean {
  return rules.fillsGaps && !REQUIRED_RECORDS.has(id);
}

/**
 * - `ok`: every record this firmware needs is stored and the mode switch is on.
 * - `mode-off`: the mode switch is stored as 0, and no needed record is known to be missing or too long.
 * - `too-long`: a needed record is longer than the firmware accepts.
 * - `missing`: at least one needed record is not stored.
 * - `inconclusive`: nothing wrong was found, but not every record could be read.
 */
export type IdentityVerdict = "ok" | "mode-off" | "too-long" | "missing" | "inconclusive";

export interface BudIdentity {
  records: IdentityRecordResult[];
  /** First byte of the mode switch when it is stored: 0 is off, anything else is on. */
  mode: number | null;
  /** Model number when it is stored and looks like one (`A3065`). */
  model: string | null;
  missing: number[];
  /** Records that do not fit (see `IdentityRules.maxLength`). */
  tooLong: number[];
  unreadable: number[];
  verdict: IdentityVerdict;
}

/**
 * - `checked`: the partner answered at least one read.
 * - `unreachable`: no partner link, the relay was refused, or the partner never answered.
 */
export type PartnerStatus = "checked" | "unreachable";

export interface IphoneIdentityResult {
  checkedAt: number;
  connected: BudIdentity;
  /** Null when the partner could not be reached: the two buds have separate storage. */
  partner: BudIdentity | null;
  partnerStatus: PartnerStatus;
  /** The most serious verdict among the buds that were checked. */
  verdict: IdentityVerdict;
}

/** The three read-only calls the check needs. `RaceClient` satisfies it as is. */
export interface IdentityReader {
  readNvkey(
    key: number,
    timeoutMs?: number,
    opts?: NvkeyReadOptions,
  ): Promise<Uint8Array | null>;
  getPeerDestination(timeoutMs?: number): Promise<PeerDestination | null>;
  readPeerNvkey(
    key: number,
    peer: PeerDestination,
    timeoutMs?: number,
    opts?: NvkeyReadOptions,
  ): Promise<Uint8Array | null>;
}

/** Reader + guarded write interface for enabling Apple Mode (`0xFB00 = 0x01`) on ULTRA. */
export interface IdentityWriter extends IdentityReader {
  writeNvkey(
    nvkey: number,
    value: Uint8Array,
    timeoutMs?: number,
  ): Promise<boolean>;
  relayFrame(
    inner: Uint8Array,
    peer: PeerDestination,
    expectedInnerCmd?: number,
    timeoutMs?: number,
    opts?: NvkeyReadOptions,
  ): Promise<RaceFrame | null>;
}

export interface IdentityCheckOptions {
  /** What the connected model and firmware accept (see `identityRules`). */
  rules?: IdentityRules;
  /** Per-read timeout for the connected bud. */
  timeoutMs?: number;
  /** Per-read timeout for the partner bud (the relay adds a hop). */
  partnerTimeoutMs?: number;
  /** Pause before asking again for the partner link when the first lookup finds none. */
  peerRetryDelayMs?: number;
  /**
   * Asked before every read. Once it returns true the check sends nothing more and
   * rejects with `IdentityCheckStoppedError`: a firmware update that starts while the
   * check is running must have the link to itself.
   */
  shouldStop?: () => boolean;
  now?: () => number;
}

/** The check was stopped before it finished (see `IdentityCheckOptions.shouldStop`). */
export class IdentityCheckStoppedError extends Error {
  constructor() {
    super("The identity check was stopped before it finished.");
    this.name = "IdentityCheckStoppedError";
  }
}

/** A read that got no usable answer is asked once more before it counts as unreadable. */
const READ_ATTEMPTS = 2;
/** After this many unreadable records in a row the bud is taken to have stopped answering. */
const GIVE_UP_AFTER = 2;

const SEVERITY: Record<IdentityVerdict, number> = {
  ok: 0,
  inconclusive: 1,
  "mode-off": 2,
  "too-long": 3,
  missing: 4,
};

function modelText(bytes: Uint8Array): string | null {
  let out = "";
  for (const b of bytes) {
    if (b === 0) break;
    if (b < 0x20 || b > 0x7e) return null;
    out += String.fromCharCode(b);
  }
  out = out.trim();
  return MODEL_NUMBER.test(out) ? out : null;
}

/**
 * All eight are read privately, so the check adds no record contents to the packet
 * console. The two values it does keep (mode and model number) are in its result.
 */
const PRIVATE_READ: NvkeyReadOptions = { privateReply: true };

/** Verdict for one bud from its eight record results and mode byte. */
export function classifyBud(
  records: IdentityRecordResult[],
  mode: number | null,
  rules: IdentityRules = identityRules(),
): IdentityVerdict {
  // Records the firmware replaces with a default keep nothing from being sent.
  const needed = records.filter((r) => !isIdentityRecordOptional(r.id, rules));
  // One missing record is enough for the firmware to send nothing, so this holds even
  // when other records could not be read.
  if (needed.some((r) => r.state === "missing")) return "missing";
  // A record that does not fit has the same effect, and switching the mode on would not help.
  if (needed.some((r) => isIdentityRecordTooLong(r, rules))) return "too-long";
  // Likewise a mode switch stored as 0 keeps the message from being sent regardless.
  if (mode === 0) return "mode-off";
  if (needed.some((r) => r.state === "unreadable")) return "inconclusive";
  return "ok";
}

class RelayRefused extends Error {}

async function readBud(
  read: (key: number) => Promise<Uint8Array | null>,
  rules: IdentityRules,
  shouldStop: () => boolean,
): Promise<{ bud: BudIdentity; answered: boolean; relayRefused: boolean }> {
  const records: IdentityRecordResult[] = [];
  let mode: number | null = null;
  let model: string | null = null;
  let answered = false;
  let relayRefused = false;
  let failedInARow = 0;

  for (const { key, id } of IDENTITY_RECORDS) {
    let state: IdentityRecordState = "unreadable";
    let length: number | null = null;
    if (!relayRefused && failedInARow < GIVE_UP_AFTER) {
      for (let attempt = 0; attempt < READ_ATTEMPTS; attempt++) {
        if (shouldStop()) throw new IdentityCheckStoppedError();
        let bytes: Uint8Array | null;
        try {
          bytes = await read(key);
        } catch (e) {
          if (e instanceof RelayRefused) {
            relayRefused = true;
            break;
          }
          continue; // timed out or the link hiccuped: ask once more
        }
        // A reply that does not parse says nothing about the record either way.
        if (bytes === null) continue;
        answered = true;
        length = bytes.length;
        state = length > 0 ? "present" : "missing";
        if (state === "present" && key === MODE_KEY) mode = bytes[0];
        if (state === "present" && key === MODEL_KEY) model = modelText(bytes);
        // `bytes` goes out of scope here: serials and the build number are not kept.
        break;
      }
    }
    failedInARow = state === "unreadable" ? failedInARow + 1 : 0;
    records.push({ key, id, state, length });
  }

  return {
    bud: {
      records,
      mode,
      model,
      missing: records.filter((r) => r.state === "missing").map((r) => r.key),
      tooLong: records.filter((r) => isIdentityRecordTooLong(r, rules)).map((r) => r.key),
      unreadable: records.filter((r) => r.state === "unreadable").map((r) => r.key),
      verdict: classifyBud(records, mode, rules),
    },
    answered,
    relayRefused,
  };
}

/**
 * Read the eight identity records from the connected bud and, when it can be
 * reached, from the partner bud. Read-only. Does not throw for a record or a
 * partner that fails to answer: that is part of the result. Rejects only when
 * `shouldStop` asks it to stop.
 */
export async function runIphoneIdentityCheck(
  reader: IdentityReader,
  options: IdentityCheckOptions = {},
): Promise<IphoneIdentityResult> {
  const timeoutMs = options.timeoutMs ?? 1500;
  const partnerTimeoutMs = options.partnerTimeoutMs ?? 2500;
  const rules = options.rules ?? identityRules();
  const now = options.now ?? Date.now;
  const shouldStop = options.shouldStop ?? (() => false);
  const stopIfAsked = () => {
    if (shouldStop()) throw new IdentityCheckStoppedError();
  };

  const connected = (
    await readBud((key) => reader.readNvkey(key, timeoutMs, PRIVATE_READ), rules, shouldStop)
  ).bud;

  stopIfAsked();
  let peer = await reader.getPeerDestination();
  if (!peer) {
    // The partner link can take a moment to come back after a role swap.
    await new Promise((resolve) => setTimeout(resolve, options.peerRetryDelayMs ?? 250));
    stopIfAsked();
    peer = await reader.getPeerDestination();
  }

  let partner: BudIdentity | null = null;
  if (peer) {
    const dst = peer;
    const read = await readBud(async (key) => {
      try {
        return await reader.readPeerNvkey(key, dst, partnerTimeoutMs, PRIVATE_READ);
      } catch (e) {
        if (e instanceof PartnerRelayRejectedError) throw new RelayRefused();
        throw e;
      }
    }, rules, shouldStop);
    // A partner that never answered was not checked: its records are not "unreadable
    // findings", they are simply unknown.
    if (read.answered) partner = read.bud;
  }

  const verdict =
    partner && SEVERITY[partner.verdict] > SEVERITY[connected.verdict]
      ? partner.verdict
      : connected.verdict;

  return {
    checkedAt: now(),
    connected,
    partner,
    partnerStatus: partner ? "checked" : "unreachable",
    verdict,
  };
}

/** Whether the check applies to a device, by its resolved FlyCC project. */
export function iphoneIdentityCheckApplies(project: string | null | undefined): boolean {
  return project != null && IPHONE_IDENTITY_PROJECTS.has(project);
}

/**
 * One line for a problem report's context: verdicts and record ids only, never values.
 * Example: `iPhone identity check: connected missing 0xFB19; partner ok`.
 */
export function summarizeIdentityResult(result: IphoneIdentityResult): string {
  const hex = (keys: number[]) =>
    keys.map((k) => `0x${k.toString(16).toUpperCase().padStart(4, "0")}`).join(", ");
  const bud = (b: BudIdentity) => {
    const parts: string[] = [];
    if (b.missing.length) parts.push(`missing ${hex(b.missing)}`);
    if (b.tooLong.length) parts.push(`too long ${hex(b.tooLong)}`);
    if (b.mode === 0) parts.push("mode off");
    if (b.unreadable.length) parts.push(`could not read ${hex(b.unreadable)}`);
    return parts.length ? parts.join(", ") : "ok";
  };
  return `iPhone identity check: connected ${bud(result.connected)}; partner ${
    result.partner ? bud(result.partner) : "not reached"
  }`;
}

/**
 * True only for S865 ULTRA builds (where `0x08263b0c` is patched to return 1 so
 * `0xFB00 = 0x01` activates AACP `0x1D` Accessory Info cleanly). Unpatched stock
 * `865.10` returns false and is never offered the one-click repair.
 */
export function isS865UltraFirmware(
  firmwareVersion: string | null | undefined,
  partnerFirmwareVersion?: string | null,
): boolean {
  const isUltra = (v: string | null | undefined) =>
    /^V?310\.1\.865\.10\.ULTRA\b/i.test((v ?? "").trim());
  if (!isUltra(firmwareVersion)) return false;
  if (partnerFirmwareVersion && partnerFirmwareVersion.trim() && !isUltra(partnerFirmwareVersion)) {
    return false;
  }
  return true;
}

/**
 * True for S705 ULTRA v1.7.0 and later, test builds included (`v1.7T1`, `v1.8T1`): they all load the
 * identity records with the same code. On official 705.59 the switch alone leaves the earbuds half
 * changed: `0xFB00` is on, but Bluetooth still describes a device that is not from Apple.
 */
export function isS705RepairableUltra(
  firmwareVersion: string | null | undefined,
  partnerFirmwareVersion?: string | null,
): boolean {
  const isUltra = (v: string) => /^V?310\.1\.705\.59\.ULTRA\.v1\.[78](\.\d+|T\d+)\b/i.test(v.trim());
  if (!isUltra(firmwareVersion ?? "")) return false;
  return !partnerFirmwareVersion?.trim() || isUltra(partnerFirmwareVersion);
}

function repairFirmwareOk(input: {
  project: string | null | undefined;
  firmwareVersion: string | null | undefined;
  partnerFirmwareVersion?: string | null;
}): boolean {
  const check = input.project === "S705" ? isS705RepairableUltra : isS865UltraFirmware;
  return check(input.firmwareVersion, input.partnerFirmwareVersion);
}

/** Whether Studio can switch Apple mode on for this model and firmware. */
export function canRepairAppleModeOn(
  project: string | null | undefined,
  firmwareVersion: string | null | undefined,
): boolean {
  return iphoneIdentityCheckApplies(project) && repairFirmwareOk({ project, firmwareVersion });
}

export type AppleModeRepairEligibility =
  | { ok: true }
  | {
      ok: false;
      reason: "unsupported-model" | "not-ultra" | "no-check" | "partner-unreachable" | "not-mode-off";
    };

/**
 * True when the Apple mode switch is the only thing that keeps the iPhone from getting the
 * earbuds' details: it is 0 or not stored on at least one bud, and every other record this
 * firmware needs was read there and fits. The vendor's own setter creates the record in the
 * same way when it is not there yet.
 */
export function appleModeIsOnlyFault(result: IphoneIdentityResult, rules: IdentityRules): boolean {
  const buds = [result.connected, result.partner].filter((b): b is BudIdentity => b !== null);
  const othersFine = (bud: BudIdentity) =>
    bud.records.every((r) => {
      if (isIdentityRecordOptional(r.id, rules)) return true;
      if (isIdentityRecordTooLong(r, rules) || r.state === "unreadable") return false;
      return r.id === "mode" || r.state === "present";
    });
  return buds.every(othersFine) && buds.some((bud) => !bud.mode);
}

/**
 * Strict gate for the one-click "Enable Apple Mode (`0xFB00 = 0x01`)" repair:
 * - S865 on ULTRA (`v1.5.0` and later) or S705 on ULTRA `v1.7.0`, never official firmware.
 * - Both connected and partner buds must have been read (`partnerStatus === "checked"`).
 * - The switch must be the only fault (`appleModeIsOnlyFault`).
 */
export function canEnableAppleMode(input: {
  project: string | null | undefined;
  firmwareVersion: string | null | undefined;
  partnerFirmwareVersion?: string | null;
  result: IphoneIdentityResult | null;
}): AppleModeRepairEligibility {
  if (!iphoneIdentityCheckApplies(input.project)) {
    return { ok: false, reason: "unsupported-model" };
  }
  if (!repairFirmwareOk(input)) {
    return { ok: false, reason: "not-ultra" };
  }
  if (!input.result) {
    return { ok: false, reason: "no-check" };
  }
  if (input.result.partnerStatus !== "checked" || !input.result.partner) {
    return { ok: false, reason: "partner-unreachable" };
  }
  const rules = identityRules(input.project, input.firmwareVersion);
  if (!appleModeIsOnlyFault(input.result, rules)) {
    return { ok: false, reason: "not-mode-off" };
  }
  return { ok: true };
}

export interface EnableAppleModeResult {
  before: IphoneIdentityResult;
  after: IphoneIdentityResult;
  wroteConnected: boolean;
  wrotePartner: boolean;
  verified: boolean;
  /** Why the second earbud did not get it; null when it answered. */
  failure: unknown;
}

/** The partner's own firmware version (`0xFC06`), or null when it does not say. */
async function readPartnerFirmware(
  io: IdentityReader,
  options: IdentityCheckOptions,
): Promise<string | null> {
  try {
    const peer = await io.getPeerDestination();
    if (!peer) return null;
    const bytes = await io.readPeerNvkey(FW_VERSION_KEY, peer, options.partnerTimeoutMs ?? 2500);
    return bytes ? new TextDecoder().decode(bytes).split("\0")[0].trim() || null : null;
  } catch {
    return null;
  }
}

/** Writes the Apple mode switch of the other earbud. It can be gone for a moment, so it is looked for twice. */
async function writePartnerMode(io: IdentityWriter, value: 0 | 1, options: IdentityCheckOptions): Promise<void> {
  const stopIfAsked = () => {
    if (options.shouldStop?.()) throw new IdentityCheckStoppedError();
  };
  stopIfAsked();
  let peer = await io.getPeerDestination();
  if (!peer) {
    await new Promise((resolve) => setTimeout(resolve, options.peerRetryDelayMs ?? 250));
    stopIfAsked();
    peer = await io.getPeerDestination();
  }
  if (!peer) throw new StudioError("identity.repair.partnerGone");
  await io.relayFrame(
    buildWriteNvkeyFrame(MODE_KEY, new Uint8Array([value])),
    peer,
    RACE_CMD.NVKEY_WRITE,
    options.partnerTimeoutMs ?? 2500,
  );
}

/**
 * Guarded one-click repair for ULTRA units whose `0xFB00` is `0x00` (stealth / non-Apple mode)
 * or not stored,
 * while the identity records the firmware needs are intact on both buds (`canEnableAppleMode`).
 *
 * Writes ONLY 1 byte `[0x01]` to `0xFB00` on whichever bud(s) read `mode !== 1`, never
 * touches `0xFB01..0xFB24` or BT names (`0xF202`/`0xF203`), and verifies via read-back.
 */
export async function enableAppleMode(
  io: IdentityWriter,
  input: {
    project: string | null | undefined;
    firmwareVersion: string | null | undefined;
    partnerFirmwareVersion?: string | null;
  },
  opts: IdentityCheckOptions = {},
): Promise<EnableAppleModeResult> {
  const options = { ...opts, rules: identityRules(input.project, input.firmwareVersion) };
  const shouldStop = options.shouldStop ?? (() => false);
  const stopIfAsked = () => {
    if (shouldStop()) throw new IdentityCheckStoppedError();
  };
  if (!iphoneIdentityCheckApplies(input.project)) {
    throw new StudioError("identity.repair.wrongModel");
  }
  if (!repairFirmwareOk(input)) {
    throw new StudioError("identity.repair.needsUltra");
  }

  // Fresh live pre-check on both buds before writing a single byte.
  const before = await runIphoneIdentityCheck(io, options);
  const gate = canEnableAppleMode({ ...input, result: before });
  if (!gate.ok) {
    if (gate.reason === "partner-unreachable") {
      throw new StudioError("identity.repair.needsBoth");
    }
    throw new StudioError(before.verdict === "ok" ? "identity.repair.alreadyOn" : "identity.repair.otherGaps");
  }

  // On the S705 both buds must say that they run ULTRA v1.7 or later: official firmware takes the
  // switch only halfway.
  if (input.project === "S705") {
    stopIfAsked();
    const partner = await readPartnerFirmware(io, options);
    if (!partner || !isS705RepairableUltra(input.firmwareVersion, partner)) {
      throw new StudioError(partner ? "identity.repair.otherFirmware" : "identity.repair.noVersion");
    }
  }

  stopIfAsked();
  let wroteConnected = false;
  let wrotePartner = false;
  let failure: unknown = null;

  if (before.connected.mode !== 1) {
    const ok = await io.writeNvkey(MODE_KEY, new Uint8Array([1]), options.timeoutMs ?? 1800);
    if (!ok) throw new StudioError("identity.repair.refused");
    wroteConnected = true;
  }

  if (before.partner && before.partner.mode !== 1) {
    try {
      await writePartnerMode(io, 1, options);
      wrotePartner = true;
    } catch (e) {
      // With the first one changed this is no longer "nothing happened": look at what there is now.
      if (!wroteConnected || e instanceof IdentityCheckStoppedError) throw e;
      failure = e;
    }
  }

  stopIfAsked();
  const after = await runIphoneIdentityCheck(io, options);
  const verified =
    after.verdict === "ok" &&
    after.partnerStatus === "checked" &&
    after.connected.mode === 1 &&
    after.partner?.mode === 1;

  return { before, after, wroteConnected, wrotePartner, verified, failure };
}

/** Whether one earbud says that Apple mode is on and the other does not. */
export function isAppleModeHalfOn(result: IphoneIdentityResult): boolean {
  return [result.connected, result.partner].filter((bud) => bud?.mode === 1).length === 1;
}

/** Off means stored as 0 or not stored at all. A switch that could not be read is neither. */
function isModeOff(bud: BudIdentity): boolean {
  return bud.mode === 0 || bud.missing.includes(MODE_KEY);
}

/**
 * The way back when `enableAppleMode` reached only one of two earbuds that were both off: writes
 * `[0x00]` to `0xFB00` wherever it reads 1. By value and not by side, because the earbuds may
 * have swapped roles. A switch that was never stored stays stored as 0, which means the same.
 */
export async function undoAppleMode(
  io: IdentityWriter,
  input: { project: string | null | undefined; firmwareVersion: string | null | undefined },
  opts: IdentityCheckOptions = {},
): Promise<{ after: IphoneIdentityResult; undone: boolean }> {
  const options = { ...opts, rules: identityRules(input.project, input.firmwareVersion) };
  const now = await runIphoneIdentityCheck(io, options);
  const connectedOn = now.connected.mode === 1;
  if (connectedOn) {
    if (options.shouldStop?.()) throw new IdentityCheckStoppedError();
    const ok = await io.writeNvkey(MODE_KEY, new Uint8Array([0]), options.timeoutMs ?? 1800);
    if (!ok) throw new StudioError("identity.repair.refused");
  }
  if (now.partner?.mode === 1) await writePartnerMode(io, 0, options);
  const after = await runIphoneIdentityCheck(io, options);
  // An earbud that stays silent is only fine when the changed one was the other.
  const partnerOff = after.partner ? isModeOff(after.partner) : connectedOn;
  return { after, undone: isModeOff(after.connected) && partnerOff };
}
