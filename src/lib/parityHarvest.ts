/**
 * One-click parity evidence harvest (Task GO).
 *
 * A single run collects everything the fork's emulator / firmware work
 * can compare a real TigerBuilder device against, in three phases:
 *
 *   A. Snapshot — every readable setting (via the settings-backup
 *      capture), the identity NVKEY records, battery and device info.
 *      Nothing is changed in this phase.
 *   B. Dump — read-only bulk reads: both NVDM areas + the boot region
 *      through the existing dumper (RACE 0x0403 page reads).
 *   C. Exercise + revert — cycle the reversible settings (ANC modes,
 *      EQ preset, feature toggles), recording the observed state after
 *      each change, then restore the Phase A snapshot and verify the
 *      restore by re-reading. The revert runs in a finally path: a
 *      failed or aborted harvest still reverts, and still produces a
 *      (partial) bundle.
 *
 * Safety contract:
 *   - No firmware write of any kind: this module never calls a FOTA /
 *     flash-write / erase API (asserted structurally in the tests).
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
  classifyFirmwareVariant,
  dumpBootRegion,
  dumpEmulatorEvidence,
  type EvidenceManifest,
} from "./dumper";
import { IDENTITY_RECORDS } from "./iphoneIdentity";
import type { PeqController } from "./peq";
import { toHex, type PacketLogEntry, type RaceClient } from "./race";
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

export const PARITY_HARVEST_FORMAT = "airreps-parity-harvest-v1" as const;
export const PARITY_HARVEST_FILE_NAME = "airreps-parity-harvest.zip";
export const PARITY_MANIFEST_FILE_NAME = "manifest.json";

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

export interface ParityHarvestManifest {
  format: typeof PARITY_HARVEST_FORMAT;
  createdAt: string;
  partial: boolean;
  errors: string[];
  /** Dumped material is evidence for comparison only — never a build input. */
  evidenceOnly: true;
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
      bootRegion: { status: "ok" | "failed"; file: string; length: number; error?: string };
    };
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

const IDENTITY_EXTRA: ReadonlyArray<{ key: number; id: string }> = [
  { key: YFY_NVKEY.BT_LE_NAME, id: "btLeName" },
  { key: YFY_NVKEY.BT_DEVICE_NAME, id: "btDeviceName" },
  { key: YFY_NVKEY.APPLE_NAME, id: "appleName" },
  { key: YFY_NVKEY.USER_CONFIG, id: "userConfig" },
  { key: YFY_NVKEY.FW_VERSION, id: "fwVersion" },
];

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
  const errors: string[] = [];
  const entries: Array<{ name: string; data: Uint8Array }> = [];
  const enc = new TextEncoder();

  // The harvest's own RACE traffic log — one of the evidence kinds the
  // emulator work compares against. Capped so a long dump stays sane.
  const packetLog: PacketLogEntry[] = [];
  const offLog = race.onLog((e) => {
    if (packetLog.length < 20000) packetLog.push(e);
  });

  let baseline: SettingsBackupSnapshot | null = null;
  let identity: HarvestIdentityRecord[] = [];
  let evidenceManifest: EvidenceManifest | null = null;
  let bootLeg: ParityHarvestManifest["phases"]["dump"]["bootRegion"] = {
    status: "failed",
    file: BOOT_REGION_FILE_NAME,
    length: 0,
    error: "not attempted",
  };
  const steps: HarvestExerciseStep[] = [];
  const exercised: Array<{ item: string; baseline: unknown }> = [];
  let revertAttempted = false;
  const revertItems: HarvestRevertItem[] = [];
  let finalSnapshot: SettingsBackupSnapshot | null = null;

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
      for (const r of [...IDENTITY_RECORDS, ...IDENTITY_EXTRA]) {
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
        bootLeg = { status: "ok", file: BOOT_REGION_FILE_NAME, length: boot.length };
        entries.push({ name: BOOT_REGION_FILE_NAME, data: boot });
      } catch (e) {
        bootLeg = { status: "failed", file: BOOT_REGION_FILE_NAME, length: 0, error: errText(e) };
        errors.push(`dump boot region: ${errText(e)}`);
      }
    } else {
      errors.push("aborted before the dump phase");
    }

    // ---- Phase C: exercise (only with a captured baseline) ----
    if (baseline && !aborted()) {
      progress("exercise", "Cycling ANC modes, EQ preset and feature toggles");
      const base = baseline.settings;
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
    }
    offLog();
  }

  entries.push({ name: "packet-log.json", data: enc.encode(JSON.stringify(packetLog, null, 2)) });

  const partial =
    errors.length > 0 || steps.some((s) => s.status === "failed") || evidenceManifest === null;
  const manifest: ParityHarvestManifest = {
    format: PARITY_HARVEST_FORMAT,
    createdAt: new Date().toISOString(),
    partial,
    errors,
    evidenceOnly: true,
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
        identityRecords: identity.length,
        hasSettings: baseline !== null,
      },
      dump: { evidence: evidenceManifest, bootRegion: bootLeg },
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
