import type { I18nContextValue, MessageKey } from "../../i18n";
import { buildDualCupDumpFilename, type DumpPreset, type DumpSide } from "../../lib/dumper";
import type { YfySession } from "../../session";
import { formatBytes, hex32 } from "../../util";

type Translate = I18nContextValue["t"];

export const CUSTOM_DUMP_PRESET_ID = "custom";

/** One earbud, or the only chip there is. */
export type DumpTarget = DumpSide | "single";

export const targetLabel = (target: DumpTarget, t: Translate): string =>
  target === "single" ? "" : t(target === "left" ? "lab.dumpSideLeft" : "lab.dumpSideRight");

/** What a region holds is the same on every chip. Only its address and size differ. */
function presetPart(id: string): { label: MessageKey; desc: MessageKey } {
  if (id === "rofs-chimes") return { label: "lab.dump.chimes", desc: "lab.dump.chimesDesc" };
  if (id === "nvdm-config") return { label: "lab.dump.settings", desc: "lab.dump.settingsDesc" };
  if (id === "bootloader") return { label: "lab.dump.boot", desc: "lab.dump.bootDesc" };
  if (id.startsWith("full-")) return { label: "lab.dump.full", desc: "lab.dump.fullDesc" };
  return { label: "lab.dump.custom", desc: "lab.dump.customDesc" };
}

/** Regions are whole KB or MB, so "8 MB" and not "8.00 MB". */
export function regionSize(length: number): string {
  if (length % 0x100000 === 0) return `${length / 0x100000} MB`;
  return length % 0x400 === 0 ? `${length / 0x400} KB` : formatBytes(length);
}

export function dumpPresetText(p: Pick<DumpPreset, "id" | "length">, t: Translate) {
  const part = presetPart(p.id);
  return { label: t(part.label, { size: regionSize(p.length) }), description: t(part.desc) };
}

/** Bytes per second real earbuds reached over Bluetooth, rounded down. */
const DUMP_RATE = 40_000;

/** Where a region starts, how big it is and roughly how long it takes. */
export function dumpRegionText(p: Pick<DumpPreset, "startAddr" | "length">, t: Translate): string {
  const seconds = Math.ceil(p.length / DUMP_RATE);
  const region = { start: formatHexStart(p.startAddr), size: regionSize(p.length) };
  return seconds < 50
    ? t("lab.dump.regionSec", { ...region, n: seconds })
    : t("lab.dump.regionMin", { ...region, n: Math.ceil(seconds / 60) });
}

export function formatHexStart(addr: number): string {
  return `0x${addr.toString(16).toUpperCase().padStart(6, "0")}`;
}

export function formatHexLength(length: number): string {
  return `0x${length.toString(16).toUpperCase()}`;
}

export function customDumpPresetId(startAddr: number, length: number): string {
  return `custom-${formatHexStart(startAddr)}-${formatHexLength(length)}`;
}

export function dumpFileName(info: YfySession["info"], preset: DumpPreset, target: DumpTarget): string {
  if (target !== "single") {
    return buildDualCupDumpFilename({
      fotaCompany: info.fotaCompany,
      fotaModule: info.fotaModule,
      firmwareVersion: info.firmwareVersion,
      side: target,
      presetId: preset.id,
    });
  }
  const fw = (info.firmwareVersion ?? "airoha").replace(/[^a-z0-9.]+/gi, "-");
  return `airreps-${fw}-${preset.id}-${hex32(preset.startAddr)}.bin`;
}

export function buildPartialDumpFilename(completeFileName: string, byteLength: number): string {
  if (completeFileName.endsWith("_dump.bin")) {
    return `${completeFileName.slice(0, -"_dump.bin".length)}_partial_${byteLength}B_dump.bin`;
  }
  if (completeFileName.endsWith(".bin")) {
    return `${completeFileName.slice(0, -".bin".length)}-partial-${byteLength}B.bin`;
  }
  return `${completeFileName}-partial-${byteLength}B.bin`;
}

export function saveBytes(bytes: Uint8Array, name: string): void {
  const copy = new Uint8Array(bytes);
  const url = URL.createObjectURL(new Blob([copy], { type: "application/octet-stream" }));
  const a = document.createElement("a");
  a.href = url;
  a.download = name;
  document.body.appendChild(a);
  a.click();
  a.remove();
  window.setTimeout(() => URL.revokeObjectURL(url), 4000);
}
