import { dumpFlashRegion, getDumpPresetsForDevice, type DumpPreset } from "../lib/dumper";
import type { Session } from "../session";
import type { ReportAttachment } from "./submit";

/** The start-up area Studio can read from TigerBuilder earbuds: bootloader and partition table. */
export function bootDumpPreset(session: Session | null): DumpPreset | null {
  if (session?.chipset !== "yfy") return null;
  const { sdkVersion, fotaModule, fotaCompany, buildInfo, firmwareVersion } = session.info;
  const hint = [sdkVersion ?? "", fotaModule ?? "", fotaCompany ?? "", ...buildInfo].join(" ");
  return getDumpPresetsForDevice(hint, firmwareVersion).find((p) => p.id === "bootloader") ?? null;
}

/** The flash range, as the maintainers see it next to the file. */
export function bootDumpNote({ startAddr, length }: DumpPreset): string {
  const hex = (n: number) => `0x${n.toString(16).toUpperCase().padStart(6, "0")}`;
  return `${hex(startAddr)}-${hex(startAddr + length)}`;
}

/** Reads the area. Read-only. Null when there is nothing to read any more. */
export async function readBootDump(
  session: Session | null,
  signal: AbortSignal,
  onPercent: (percent: number) => void,
): Promise<ReportAttachment | null> {
  const preset = bootDumpPreset(session);
  if (session?.chipset !== "yfy" || !preset) return null;
  const bytes = await dumpFlashRegion(session.race, preset.startAddr, preset.length, {
    signal,
    onProgress: (p) => onPercent(p.percent),
  });
  return {
    kind: "bootdump",
    blob: new Blob([bytes as BlobPart], { type: "application/octet-stream" }),
    note: bootDumpNote(preset),
  };
}
