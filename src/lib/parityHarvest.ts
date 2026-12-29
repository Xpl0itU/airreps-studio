/**
 * One-click parity evidence harvest (Task GO; refined by Task JA).
 *
 * A single run collects everything the fork's emulator / firmware work
 * can compare a real TigerBuilder device against, in phases:
 *
 *   A. Snapshot — every readable setting (via the settings-backup
 *      capture), the identity NVKEY records, battery and device info.
 *      Nothing is changed in this phase.
 *   B. Dump — read-only bulk reads through the existing dumper
 *      (RACE 0x0403 page reads): both NVDM areas + the boot region
 *      (the emulator-evidence bundle), the agent's FULL flash, and —
 *      through the 0x0D01 relay — the partner bud's identity records,
 *      DSP NVKEYs and flash legs (boot region, both NVDM areas, full
 *      flash). The full-flash legs are the one capture that can settle
 *      whether any DSP module lives outside the FOTA raw image
 *      (Task IZ): the package image spans only 0x297000 of the 8 MB
 *      flash, and the on-device DSP0 range [0x14000, 0xBC000) has
 *      never been byte-compared against the packaged segment.
 *   C. Exercise + revert — cycle the reversible settings (ANC modes,
 *      EQ preset, feature toggles), recording the observed state after
 *      each change, then restore the Phase A snapshot and verify the
 *      restore by re-read. Around the ANC cycle the harvest captures
 *      stream-state probes (the ANC status NVKEY + the packet-log
 *      high-water mark) — the host-visible shadow of the DSP stream
 *      framework's transitions. The revert runs in a finally path: a
 *      failed or aborted harvest still reverts, and still produces a
 *      (partial) bundle.
 *
 * Safety contract:
 *   - No firmware write of any kind: this module never calls a FOTA /
 *     flash-write / erase API (asserted structurally in the tests).
 *     The partner is only ever read (relayed NVKEY reads and relayed
 *     page reads); nothing is exercised or restored on the partner.
 *   - A setting is only exercised when Phase A read its current value;
 *     the revert restores exactly that captured snapshot, and each
 *     exercised item's revert is verified by re-read.
 *   - NVKEY writes happen only inside the settings restore, restoring
 *     keys this harvest itself changed, to their captured values. The
 *     Bluetooth name and the custom PEQ slots are excluded from the
 *     restore (the harvest never changes them).
 *   - Dumped material is evidence only — never a firmware build input.
 */
import {
  BOOT_REGION_FILE_NAME,
  BOOT_REGION_LENGTH,
  BOOT_REGION_START_ADDR,
  FlashDumpError,
  NVDM_AREA0_FILE_NAME,
  NVDM_AREA0_LENGTH,
  NVDM_AREA0_START_ADDR,
  NVDM_AREA_FILE_NAME,
  NVDM_AREA_LENGTH,
  NVDM_AREA_START_ADDR,
  classifyFirmwareVariant,
  dumpBootRegion,
  dumpEmulatorEvidence,
  dumpFlashRegion,
  type EvidenceManifest,
} from "./dumper";
import {
  NVKEY_A2DP_LATENCY,
  NVKEY_ANC_STATUS,
  NVKEY_CHIME_VOLUME,
  parseA2dpLatency,
  parseAncRuntimeGain,
  parseChimeVolume,
} from "./dspControls";
import { IDENTITY_RECORDS } from "./iphoneIdentity";
import { getPeqNvkeyMap, type PeqController } from "./peq";
import { toHex, type PacketLogEntry, type PeerDestination, type RaceClient } from "./race";
import {
  captureYfySettingsBackup,
  restoreYfySettingsBackup,
  serializeSettingsBackup,
  type SettingsBackupSnapshot,
} from "./settingsBackup";
import { createZip, readZip } from "./zipStore";
import {
  YFY_NVKEY,
  type AncMode,
  type DeviceInfo,
  type YfyDevice,
  type YfySettings,
} from "./yfy";

export const PARITY_HARVEST_FORMAT = "airreps-parity-harvest-v2" as const;
export const PARITY_HARVEST_FILE_NAME = "airreps-parity-harvest.zip";
export const PARITY_MANIFEST_FILE_NAME = "manifest.json";

/** Default full-flash span (the AB157x 8 MB part; smaller parts end at a
 *  boundary the dump reports, and the partial bytes are the whole part). */
export const FULL_FLASH_LENGTH = 0x800000;
const FLASH_SIZE_BOUNDARIES: readonly number[] = [0x200000, 0x400000, 0x800000];

const ANC_CYCLE: readonly AncMode[] = ["off", "anc", "transparency", "adaptive"];

type ToggleKey =
  | "caseChime"
  | "gameMode"
  | "conversationAwareness"
  | "adaptiveAnc"
  | "vividTransparency"
  | "inEarDetection";

const TOGGLES: ReadonlyArray<{
  key: ToggleKey;
  apply: (yfy: YfyDevice, value: boolean) => Promise<YfySettings>;
  observe: (s: YfySettings) => boolean;
}> = [
  { key: "caseChime", apply: (y, v) => y.setCaseChime(v), observe: (s) => s.caseChime },
  { key: "gameMode", apply: (y, v) => y.setGameMode(v), observe: (s) => s.gameMode },
  {
    key: "conversationAwareness",
    apply: (y, v) => y.setConversationAwareness(v),
    observe: (s) => s.conversationAwareness,
  },
  { key: "adaptiveAnc", apply: (y, v) => y.setAdaptiveAnc(v), observe: (s) => s.adaptiveAnc },
  {
    key: "vividTransparency",
    apply: (y, v) => y.setVividTransparency(v),
    observe: (s) => s.vividTransparency,
  },
  {
    key: "inEarDetection",
    apply: (y, v) => y.setInEarDetection(v),
    observe: (s) => s.inEarDetection,
  },
];

export interface HarvestIdentityRecord {
  key: string;
  id: string;
  hex: string | null;
  text: string | null;
}

export interface HarvestExerciseStep {
  item: string;
  from: unknown;
  to: unknown;
  observed: unknown;
  status: "ok" | "failed";
  error?: string;
}

export interface HarvestRevertItem {
  item: string;
  baseline: unknown;
  afterRevert: unknown;
  verified: boolean;
}

/** One read-only flash leg (agent or partner). */
export interface HarvestFlashLeg {
  status: "ok" | "failed" | "skipped";
  file: string | null;
  startAddr: number;
  /** Bytes captured (the physical part's size when a smaller part ended
   *  the full-flash leg at its boundary). */
  length: number;
  sha256: string | null;
  error?: string;
}

/** The partner bud's DSP NVKEY state, read through the relay. */
export interface HarvestPartnerDsp {
  ancStatusHex: string | null;
  ancRuntimeGain: { ancGainDb: number; passthruGainDb: number } | null;
  a2dpLatency: { normalMs: number; gameMs: number } | null;
  a2dpLatencyHex: string | null;
  chimeVolumeLevel: number | null;
  chimeVolumeHex: string | null;
  peqCustomSlots: Array<{ key: string; hex: string | null }>;
}

/**
 * A host-visible stream-state probe, taken around the ANC cycle: the
 * ANC status NVKEY (which carries the runtime gain the DSP reports)
 * and the harvest packet log's high-water mark, so the RACE traffic of
 * each transition can be located in packet-log.json afterwards. This
 * is the shadow the stream framework casts on the host surface — the
 * DSP's internal module table is not host-readable (docs/parity-harvest.md).
 */
export interface HarvestStreamStateCapture {
  point: string;
  ancStatusHex: string | null;
  ancRuntimeGain: { ancGainDb: number; passthruGainDb: number } | null;
  packetLogEntries: number;
}

export interface ParityHarvestManifest {
  format: typeof PARITY_HARVEST_FORMAT;
  createdAt: string;
  partial: boolean;
  errors: string[];
  /** Dumped material is evidence for comparison only — never a build input. */
  evidenceOnly: true;
  /** The retained packet log: snapshot + exercise traffic (the bulk
   *  dump page reads are counted in `dumpOmitted`, not retained — see
   *  `packetLog` in runParityHarvest). */
  packetLog: { retained: number; dumpOmitted: number };
  device: {
    firmwareVersion: string | null;
    variant: ReturnType<typeof classifyFirmwareVariant>;
    sdkVersion: string | null;
    buildInfo: string[];
    modelNumber: string | null;
    bluetoothName: string | null;
    serial: string | null;
    serialLeft: string | null;
    serialRight: string | null;
  };
  phases: {
    snapshot: { status: "ok" | "failed"; identityRecords: number; hasSettings: boolean };
    dump: {
      evidence: EvidenceManifest | null;
      bootRegion: HarvestFlashLeg;
      fullFlash: HarvestFlashLeg;
    };
    partner: {
      status: "ok" | "partial" | "no-partner";
      peer: { type: number; id: number } | null;
      identityRecords: number;
      dsp: HarvestPartnerDsp | null;
      legs: {
        bootRegion: HarvestFlashLeg;
        nvdmArea: HarvestFlashLeg;
        nvdmArea0: HarvestFlashLeg;
        fullFlash: HarvestFlashLeg;
      };
    };
    streamState: HarvestStreamStateCapture[];
    exercise: { skipped: boolean; steps: HarvestExerciseStep[] };
    revert: { attempted: boolean; verifiedAll: boolean | null; items: HarvestRevertItem[] };
  };
  files: string[];
}

export interface ParityHarvestDeps {
  yfy: YfyDevice;
  race: RaceClient;
  peq: PeqController;
  info: DeviceInfo;
}

export interface ParityHarvestOptions {
  signal?: AbortSignal;
  onProgress?: (phase: string, detail: string) => void;
  /** Full-flash span to read per bud (default: the 8 MB part). Tests
   *  pass a smaller span; the leg logic is identical. */
  fullFlashLength?: number;
}

export interface ParityHarvestResult {
  bundle: Uint8Array;
  fileName: string;
  manifest: ParityHarvestManifest;
}

function decodeText(raw: Uint8Array | null): string | null {
  if (!raw || raw.length === 0) return null;
  const text = new TextDecoder().decode(raw).replace(/\0+$/, "");
  return text.length > 0 && /^[\x20-\x7e]*$/.test(text) ? text : null;
}

function errText(e: unknown): string {
  return e instanceof Error ? e.message : String(e);
}

async function sha256Hex(bytes: Uint8Array): Promise<string> {
  const digest = await crypto.subtle.digest("SHA-256", bytes as BufferSource);
  return Array.from(new Uint8Array(digest), (b) => b.toString(16).padStart(2, "0")).join("");
}

function skippedLeg(startAddr: number): HarvestFlashLeg {
  return { status: "skipped", file: null, startAddr, length: 0, sha256: null };
}

const IDENTITY_EXTRA: ReadonlyArray<{ key: number; id: string }> = [
  { key: YFY_NVKEY.BT_LE_NAME, id: "btLeName" },
  { key: YFY_NVKEY.BT_DEVICE_NAME, id: "btDeviceName" },
  { key: YFY_NVKEY.APPLE_NAME, id: "appleName" },
  { key: YFY_NVKEY.USER_CONFIG, id: "userConfig" },
  { key: YFY_NVKEY.FW_VERSION, id: "fwVersion" },
];

const ALL_IDENTITY_RECORDS = [...IDENTITY_RECORDS, ...IDENTITY_EXTRA];

/**
 * Run the full harvest. Never throws for device-side failures: the
 * result is a (possibly partial) bundle whose manifest records what
 * failed. Throws only when not even a bundle can be assembled.
 */
export async function runParityHarvest(
  deps: ParityHarvestDeps,
  options: ParityHarvestOptions = {},
): Promise<ParityHarvestResult> {
  const { yfy, race, peq, info } = deps;
  const progress = options.onProgress ?? (() => {});
  const aborted = () => options.signal?.aborted === true;
  const fullFlashLength = options.fullFlashLength ?? FULL_FLASH_LENGTH;
  const errors: string[] = [];
  const entries: Array<{ name: string; data: Uint8Array }> = [];
  const enc = new TextEncoder();

  // The harvest's own RACE traffic log — one of the evidence kinds the
  // emulator work compares against. Capped so a long run stays sane.
  // The bulk dump page reads are NOT retained: a full harvest issues
  // tens of thousands of them, and first-in-first-kept retention would
  // fill the log with page traffic long before the exercise phase —
  // the stream-state probes segment this log at the ANC transitions,
  // so the traffic that must survive is the snapshot's and the
  // exercise's. Dump frames arriving while a dump read runs are
  // counted instead (`dumpLogOmitted` in the manifest); the dumped
  // bytes themselves are the .bin files, hashed per leg.
  const packetLog: PacketLogEntry[] = [];
  let dumpLogOmitted = 0;
  let inDumpRead = false;
  const offLog = race.onLog((e) => {
    if (inDumpRead) {
      dumpLogOmitted++;
      return;
    }
    if (packetLog.length < 20000) packetLog.push(e);
  });

  let baseline: SettingsBackupSnapshot | null = null;
  let identity: HarvestIdentityRecord[] = [];
  let evidenceManifest: EvidenceManifest | null = null;
  let bootLeg: HarvestFlashLeg = {
    status: "failed",
    file: BOOT_REGION_FILE_NAME,
    startAddr: BOOT_REGION_START_ADDR,
    length: 0,
    sha256: null,
    error: "not attempted",
  };
  let fullFlashLeg: HarvestFlashLeg = skippedLeg(0);
  const partnerLegs: ParityHarvestManifest["phases"]["partner"]["legs"] = {
    bootRegion: skippedLeg(BOOT_REGION_START_ADDR),
    nvdmArea: skippedLeg(NVDM_AREA_START_ADDR),
    nvdmArea0: skippedLeg(NVDM_AREA0_START_ADDR),
    fullFlash: skippedLeg(0),
  };
  let partnerPeer: PeerDestination | null = null;
  let partnerAborted = false;
  let partnerIdentity: HarvestIdentityRecord[] = [];
  let partnerDsp: HarvestPartnerDsp | null = null;
  const streamState: HarvestStreamStateCapture[] = [];
  const steps: HarvestExerciseStep[] = [];
  const exercised: Array<{ item: string; baseline: unknown }> = [];
  let revertAttempted = false;
  const revertItems: HarvestRevertItem[] = [];
  let finalSnapshot: SettingsBackupSnapshot | null = null;

  /** Read one flash region (direct or relayed) into the bundle as a leg. */
  const captureLeg = async (
    fileFor: (length: number) => string,
    startAddr: number,
    length: number,
    legOptions: { peer?: PeerDestination; targetLabel?: string; detail: string },
  ): Promise<HarvestFlashLeg> => {
    let bytes: Uint8Array | null = null;
    inDumpRead = true;
    try {
      bytes = await dumpFlashRegion(race, startAddr, length, {
        signal: options.signal,
        peer: legOptions.peer,
        targetLabel: legOptions.targetLabel,
        onProgress: (p) => progress("dump", `${legOptions.detail} ${p.percent}%`),
      });
    } catch (e) {
      // A smaller physical part ends a from-zero full-flash read at its
      // size boundary with every byte before it captured: those partial
      // bytes ARE the whole part, not a failed leg.
      if (
        e instanceof FlashDumpError &&
        startAddr === 0 &&
        e.partialBytes !== null &&
        e.failedAddr !== null &&
        FLASH_SIZE_BOUNDARIES.includes(e.failedAddr) &&
        e.partialBytes.length === e.failedAddr
      ) {
        bytes = e.partialBytes;
      } else if (
        e instanceof FlashDumpError &&
        e.partialBytes !== null &&
        e.partialBytes.length > 0
      ) {
        // A leg that died mid-way (a page that stayed unanswered, an
        // abort): the pages already read are evidence too. Keep them
        // under a `.partial` name — never under the complete leg's
        // name, which would claim a whole region was captured — and
        // record the leg as failed with the truncation in its error.
        const partial = e.partialBytes;
        const file = `${fileFor(partial.length)}.partial`;
        entries.push({ name: file, data: partial });
        return {
          status: "failed",
          file,
          startAddr,
          length: partial.length,
          sha256: await sha256Hex(partial),
          error: `${errText(e)} — partial capture kept (${partial.length} of ${length} bytes)`,
        };
      } else {
        return {
          status: "failed",
          file: null,
          startAddr,
          length: 0,
          sha256: null,
          error: errText(e),
        };
      }
    } finally {
      inDumpRead = false;
    }
    const file = fileFor(bytes.length);
    entries.push({ name: file, data: bytes });
    return {
      status: "ok",
      file,
      startAddr,
      length: bytes.length,
      sha256: await sha256Hex(bytes),
    };
  };

  /** One stream-state probe (read-only; failures record as nulls). */
  const captureStreamState = async (point: string): Promise<void> => {
    let ancStatusHex: string | null = null;
    let ancRuntimeGain: HarvestStreamStateCapture["ancRuntimeGain"] = null;
    try {
      const raw = await race.readNvkey(NVKEY_ANC_STATUS, 1500).catch(() => null);
      if (raw && raw.length > 0) {
        ancStatusHex = toHex(raw);
        if (raw.length >= 8) {
          try {
            const gain = parseAncRuntimeGain(raw);
            ancRuntimeGain = {
              ancGainDb: gain.ancGainDb,
              passthruGainDb: gain.passthruGainDb,
            };
          } catch {
            ancRuntimeGain = null;
          }
        }
      }
    } catch {
      // A failed probe never fails the harvest.
    }
    streamState.push({ point, ancStatusHex, ancRuntimeGain, packetLogEntries: packetLog.length });
  };

  try {
    // ---- Phase A: snapshot (read-only) ----
    progress("snapshot", "Reading device identity, settings and battery");
    try {
      baseline = await captureYfySettingsBackup(yfy, race, peq, info);
      entries.push({
        name: "settings-baseline.json",
        data: enc.encode(serializeSettingsBackup(baseline)),
      });
    } catch (e) {
      errors.push(`snapshot settings: ${errText(e)}`);
    }
    try {
      const records: HarvestIdentityRecord[] = [];
      for (const r of ALL_IDENTITY_RECORDS) {
        const raw = await race
          .readNvkey(r.key, 1500, { privateReply: true })
          .catch(() => null);
        records.push({
          key: `0x${r.key.toString(16).padStart(4, "0")}`,
          id: r.id,
          hex: raw ? toHex(raw) : null,
          text: decodeText(raw),
        });
      }
      identity = records;
      entries.push({ name: "identity.json", data: enc.encode(JSON.stringify(records, null, 2)) });
    } catch (e) {
      errors.push(`snapshot identity: ${errText(e)}`);
    }
    try {
      const battery = await yfy.readBatterySnapshot();
      entries.push({ name: "battery.json", data: enc.encode(JSON.stringify(battery, null, 2)) });
    } catch (e) {
      errors.push(`snapshot battery: ${errText(e)}`);
    }

    // ---- Phase B: bulk dumps (read-only) ----
    if (!aborted()) {
      progress("dump", "Dumping NVDM areas and boot region");
      inDumpRead = true;
      try {
        const ev = await dumpEmulatorEvidence(race, {
          signal: options.signal,
          identity: {
            firmwareVersion: info.firmwareVersion,
            sdkVersion: info.sdkVersion,
            buildInfo: info.buildInfo,
          },
          onProgress: (p) => progress("dump", `NVDM areas ${p.percent}%`),
        });
        evidenceManifest = ev.manifest;
        entries.push({ name: "emulator-evidence.zip", data: ev.bundle });
      } catch (e) {
        errors.push(`dump nvdm: ${errText(e)}`);
      }
      try {
        const boot = await dumpBootRegion(race, {
          signal: options.signal,
          onProgress: (p) => progress("dump", `Boot region ${p.percent}%`),
        });
        bootLeg = {
          status: "ok",
          file: BOOT_REGION_FILE_NAME,
          startAddr: BOOT_REGION_START_ADDR,
          length: boot.length,
          sha256: await sha256Hex(boot),
        };
        entries.push({ name: BOOT_REGION_FILE_NAME, data: boot });
      } catch (e) {
        bootLeg = {
          status: "failed",
          file: BOOT_REGION_FILE_NAME,
          startAddr: BOOT_REGION_START_ADDR,
          length: 0,
          sha256: null,
          error: errText(e),
        };
        errors.push(`dump boot region: ${errText(e)}`);
      }
      inDumpRead = false;
      // The agent's full flash — the capture that settles what lives
      // outside the FOTA raw image (Task IZ).
      fullFlashLeg = await captureLeg(
        (len) => `flash-full_0x000000-0x${len.toString(16).padStart(6, "0")}.bin`,
        0,
        fullFlashLength,
        { detail: "Full flash" },
      );
      if (fullFlashLeg.status !== "ok") {
        errors.push(`dump full flash: ${fullFlashLeg.error ?? "failed"}`);
      }

      // ---- Partner bud (read-only, through the 0x0D01 relay) ----
      progress("partner", "Locating the partner bud");
      if (aborted()) {
        // An abort must stop the run, not just the current leg: without
        // this check the whole partner phase (identity, DSP, four flash
        // legs) would still run to completion after the user stopped.
        partnerAborted = true;
        errors.push("aborted before the partner phase");
      } else {
        partnerPeer = await race.currentPeer(info.peer ?? null).catch(() => null);
      }
      if (partnerPeer) {
        const peer: PeerDestination = partnerPeer;
        try {
          const records: HarvestIdentityRecord[] = [];
          for (const r of ALL_IDENTITY_RECORDS) {
            const raw = await race
              .readPeerNvkey(r.key, peer, 2500, { privateReply: true })
              .catch(() => null);
            records.push({
              key: `0x${r.key.toString(16).padStart(4, "0")}`,
              id: r.id,
              hex: raw ? toHex(raw) : null,
              text: decodeText(raw),
            });
          }
          partnerIdentity = records;
          entries.push({
            name: "partner-identity.json",
            data: enc.encode(JSON.stringify(records, null, 2)),
          });
        } catch (e) {
          errors.push(`partner identity: ${errText(e)}`);
        }
        try {
          const read = (key: number) =>
            race.readPeerNvkey(key, peer, 2500, { privateReply: true }).catch(() => null);
          const dsp: HarvestPartnerDsp = {
            ancStatusHex: null,
            ancRuntimeGain: null,
            a2dpLatency: null,
            a2dpLatencyHex: null,
            chimeVolumeLevel: null,
            chimeVolumeHex: null,
            peqCustomSlots: [],
          };
          const ancRaw = await read(NVKEY_ANC_STATUS);
          if (ancRaw && ancRaw.length > 0) {
            dsp.ancStatusHex = toHex(ancRaw);
            if (ancRaw.length >= 8) {
              try {
                const gain = parseAncRuntimeGain(ancRaw);
                dsp.ancRuntimeGain = {
                  ancGainDb: gain.ancGainDb,
                  passthruGainDb: gain.passthruGainDb,
                };
              } catch {
                dsp.ancRuntimeGain = null;
              }
            }
          }
          const latencyRaw = await read(NVKEY_A2DP_LATENCY);
          if (latencyRaw && latencyRaw.length > 0) {
            dsp.a2dpLatencyHex = toHex(latencyRaw);
            try {
              const latency = parseA2dpLatency(latencyRaw);
              dsp.a2dpLatency = { normalMs: latency.normalMs, gameMs: latency.gameMs };
            } catch {
              dsp.a2dpLatency = null;
            }
          }
          const chimeRaw = await read(NVKEY_CHIME_VOLUME);
          if (chimeRaw && chimeRaw.length > 0) {
            dsp.chimeVolumeHex = toHex(chimeRaw);
            try {
              dsp.chimeVolumeLevel = parseChimeVolume(chimeRaw).level;
            } catch {
              dsp.chimeVolumeLevel = null;
            }
          }
          const peqMap = getPeqNvkeyMap("ab157x");
          for (let slot = 0; slot < 4; slot++) {
            const key = peqMap.customCoefBase + slot;
            const raw = await read(key);
            dsp.peqCustomSlots.push({
              key: `0x${key.toString(16).padStart(4, "0")}`,
              hex: raw ? toHex(raw) : null,
            });
          }
          partnerDsp = dsp;
          entries.push({
            name: "partner-dsp.json",
            data: enc.encode(JSON.stringify(dsp, null, 2)),
          });
        } catch (e) {
          errors.push(`partner dsp: ${errText(e)}`);
        }
        // Partner flash legs, relayed page reads only.
        // Partner flash legs, relayed page reads only. An abort leaves
        // the legs not yet attempted at "skipped" instead of running
        // each one into its cancellation error.
        if (!aborted()) {
          partnerLegs.bootRegion = await captureLeg(
            () => `partner-${BOOT_REGION_FILE_NAME}`,
            BOOT_REGION_START_ADDR,
            BOOT_REGION_LENGTH,
            { peer, targetLabel: "partner chip", detail: "Partner boot region" },
          );
        }
        if (!aborted()) {
          partnerLegs.nvdmArea = await captureLeg(
            () => `partner-${NVDM_AREA_FILE_NAME}`,
            NVDM_AREA_START_ADDR,
            NVDM_AREA_LENGTH,
            { peer, targetLabel: "partner chip", detail: "Partner NVDM area" },
          );
        }
        if (!aborted()) {
          partnerLegs.nvdmArea0 = await captureLeg(
            () => `partner-${NVDM_AREA0_FILE_NAME}`,
            NVDM_AREA0_START_ADDR,
            NVDM_AREA0_LENGTH,
            { peer, targetLabel: "partner chip", detail: "Partner NVDM area 0" },
          );
        }
        if (!aborted()) {
          partnerLegs.fullFlash = await captureLeg(
            (len) => `partner-flash-full_0x000000-0x${len.toString(16).padStart(6, "0")}.bin`,
            0,
            fullFlashLength,
            { peer, targetLabel: "partner chip", detail: "Partner full flash" },
          );
        }
        for (const [name, leg] of Object.entries(partnerLegs)) {
          if (leg.status === "failed") {
            errors.push(`partner dump ${name}: ${leg.error ?? "failed"}`);
          }
        }
      }
    } else {
      errors.push("aborted before the dump phase");
    }

    // ---- Phase C: exercise (only with a captured baseline) ----
    if (baseline && !aborted()) {
      progress("exercise", "Cycling ANC modes, EQ preset and feature toggles");
      const base = baseline.settings;
      await captureStreamState("before-cycle");
      const run = async (
        item: string,
        from: unknown,
        apply: () => Promise<YfySettings>,
        observe: (s: YfySettings) => unknown,
        to: unknown,
      ) => {
        if (aborted()) return;
        try {
          const next = await apply();
          const observed = observe(next);
          steps.push({ item, from, to, observed, status: "ok" });
          exercised.push({ item, baseline: from });
        } catch (e) {
          steps.push({ item, from, to, observed: null, status: "failed", error: errText(e) });
          exercised.push({ item, baseline: from });
        }
      };
      if (base.ancMode !== undefined) {
        for (const mode of ANC_CYCLE) {
          if (mode !== base.ancMode) {
            await run("ancMode", base.ancMode, () => yfy.setAncMode(mode), (s) => s.ancMode, mode);
            await captureStreamState(`mode:${mode}`);
          }
        }
      }
      if (base.eqPresetIndex !== undefined) {
        const current = await yfy.readSettings().catch(() => null);
        const count = current?.eqPresetCount ?? 0;
        if (count > 1) {
          const target = (base.eqPresetIndex + 1) % count;
          await run(
            "eqPresetIndex",
            base.eqPresetIndex,
            () => yfy.setEqPreset(target),
            (s) => s.eqPresetIndex,
            target,
          );
        }
      }
      for (const t of TOGGLES) {
        const from = base[t.key];
        if (from !== undefined) {
          await run(t.key, from, () => t.apply(yfy, !from), t.observe, !from);
        }
      }
    }
  } finally {
    // ---- Revert: always, whenever anything was exercised ----
    if (baseline && exercised.length > 0) {
      revertAttempted = true;
      progress("revert", "Restoring the Phase A snapshot and verifying");
      try {
        const res = await restoreYfySettingsBackup(baseline, yfy, race, peq, {
          restoreBluetoothName: false,
          restoreCustomPeq: false,
        });
        for (const f of res.failed) {
          errors.push(`revert ${f.item}: ${f.error}`);
        }
      } catch (e) {
        errors.push(`revert: ${errText(e)}`);
      }
      try {
        finalSnapshot = await captureYfySettingsBackup(yfy, race, peq, info);
        entries.push({
          name: "settings-after-revert.json",
          data: enc.encode(serializeSettingsBackup(finalSnapshot)),
        });
        const after = finalSnapshot.settings as Record<string, unknown>;
        for (const ex of exercised) {
          const value = after[ex.item];
          revertItems.push({
            item: ex.item,
            baseline: ex.baseline,
            afterRevert: value ?? null,
            verified: value === ex.baseline,
          });
        }
      } catch (e) {
        errors.push(`revert verify: ${errText(e)}`);
        for (const ex of exercised) {
          revertItems.push({ item: ex.item, baseline: ex.baseline, afterRevert: null, verified: false });
        }
      }
      await captureStreamState("after-revert");
    }
    offLog();
  }

  entries.push({ name: "packet-log.json", data: enc.encode(JSON.stringify(packetLog, null, 2)) });
  entries.push({
    name: "stream-state.json",
    data: enc.encode(JSON.stringify(streamState, null, 2)),
  });

  // Identity counts in the manifest count the records actually read
  // (a record whose read returned nothing is in identity.json with a
  // null hex, but it was not captured and must not be counted as one).
  const identityCaptured = identity.filter((r) => r.hex !== null).length;
  const partnerIdentityCaptured = partnerIdentity.filter((r) => r.hex !== null).length;
  const partnerStatus: ParityHarvestManifest["phases"]["partner"]["status"] = partnerAborted
    ? "partial"
    : !partnerPeer
      ? "no-partner"
      : Object.values(partnerLegs).some((l) => l.status === "failed") ||
          partnerIdentityCaptured === 0
        ? "partial"
        : "ok";
  const partial =
    errors.length > 0 || steps.some((s) => s.status === "failed") || evidenceManifest === null;
  const manifest: ParityHarvestManifest = {
    format: PARITY_HARVEST_FORMAT,
    createdAt: new Date().toISOString(),
    partial,
    errors,
    evidenceOnly: true,
    packetLog: { retained: packetLog.length, dumpOmitted: dumpLogOmitted },
    device: {
      firmwareVersion: info.firmwareVersion ?? null,
      variant: classifyFirmwareVariant(info.firmwareVersion ?? null),
      sdkVersion: info.sdkVersion ?? null,
      buildInfo: info.buildInfo ?? [],
      modelNumber: info.modelNumber ?? null,
      bluetoothName: info.bluetoothName ?? null,
      serial: info.serial ?? null,
      serialLeft: info.serialLeft ?? null,
      serialRight: info.serialRight ?? null,
    },
    phases: {
      snapshot: {
        status: baseline ? "ok" : "failed",
        identityRecords: identityCaptured,
        hasSettings: baseline !== null,
      },
      dump: { evidence: evidenceManifest, bootRegion: bootLeg, fullFlash: fullFlashLeg },
      partner: {
        status: partnerStatus,
        peer: partnerPeer ? { type: partnerPeer.type, id: partnerPeer.id } : null,
        identityRecords: partnerIdentityCaptured,
        dsp: partnerDsp,
        legs: partnerLegs,
      },
      streamState,
      exercise: { skipped: !baseline || exercised.length === 0, steps },
      revert: {
        attempted: revertAttempted,
        verifiedAll: revertAttempted
          ? revertItems.length > 0 && revertItems.every((i) => i.verified)
          : null,
        items: revertItems,
      },
    },
    files: entries.map((e) => e.name),
  };
  entries.push({
    name: PARITY_MANIFEST_FILE_NAME,
    data: enc.encode(JSON.stringify(manifest, null, 2)),
  });

  const stamp = manifest.createdAt.replace(/[:.]/g, "-");
  return {
    bundle: createZip(entries),
    fileName: `airreps-parity-harvest-${stamp}.zip`,
    manifest,
  };
}

/** Re-read a bundle's manifest (used by tests and future intake tooling). */
export function readParityHarvestManifest(bundle: Uint8Array): ParityHarvestManifest | null {
  const raw = readZip(bundle).get(PARITY_MANIFEST_FILE_NAME);
  if (!raw) return null;
  try {
    return JSON.parse(new TextDecoder().decode(raw)) as ParityHarvestManifest;
  } catch {
    return null;
  }
}
