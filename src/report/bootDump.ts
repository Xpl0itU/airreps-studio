import type { MessageKey } from "../i18n";
import { dumpFlashRegion, FlashDumpError, getDumpPresetsForDevice, type DumpPreset } from "../lib/dumper";
import type { Session } from "../session";
import type { ReportAttachment } from "./submit";

/**
 * Firmware the manufacturer's server does not hand out and that needs a fix of its own, which can
 * only be built from the code on a real headset. `length` is the end of the firmware slot, counted
 * from the start of the memory. The settings, with the serial number, lie behind it.
 */
const WANTED_FIRMWARE = [{ company: "H22_cc pro max", version: "152.6.22.33", length: 0x131000 }] as const;

/** What a report can bring along from the memory of the earbuds. */
export interface ReportDump extends Pick<DumpPreset, "startAddr" | "length"> {
  /** The start-up area, or everything up to the end of the firmware. */
  part: "startup" | "firmware";
}

/** How the form speaks about what it can read from the earbuds. */
export const DUMP_TEXT = {
  startup: {
    label: "report.dumpLabel",
    hint: "report.dumpHint",
    reading: "report.readingDump",
  },
  firmware: {
    label: "report.codeLabel",
    hint: "report.codeHint",
    reading: "report.readingCode",
  },
} as const satisfies Record<ReportDump["part"], Record<string, MessageKey>>;

/** What Studio can read from TigerBuilder earbuds: bootloader and partition table, or more when we need the firmware. */
export function bootDumpPreset(session: Session | null): ReportDump | null {
  if (session?.chipset !== "yfy") return null;
  const { sdkVersion, fotaModule, fotaCompany, buildInfo, firmwareVersion } = session.info;
  const wanted = WANTED_FIRMWARE.find((f) => f.company === fotaCompany && f.version === firmwareVersion);
  if (wanted) return { part: "firmware", startAddr: 0, length: wanted.length };
  const hint = [sdkVersion ?? "", fotaModule ?? "", fotaCompany ?? "", ...buildInfo].join(" ");
  const preset = getDumpPresetsForDevice(hint, firmwareVersion).find((p) => p.id === "bootloader");
  return preset ? { part: "startup", startAddr: preset.startAddr, length: preset.length } : null;
}

/** The flash range, as the maintainers see it next to the file. */
export function bootDumpNote({ startAddr, length }: Pick<ReportDump, "startAddr" | "length">): string {
  const hex = (n: number) => `0x${n.toString(16).toUpperCase().padStart(6, "0")}`;
  return `${hex(startAddr)}-${hex(startAddr + length)}`;
}

/**
 * As much of the firmware as was read, until the page is closed. It takes minutes, so a dropped
 * connection or a server that does not answer must not cost all of it: the next try goes on here.
 */
let kept: { version: string | null; bytes: Uint8Array } | null = null;

/** Reads the area. Read-only. Null when there is nothing to read any more. */
export async function readBootDump(
  session: Session | null,
  signal: AbortSignal,
  onPercent: (percent: number) => void,
): Promise<ReportAttachment | null> {
  const preset = bootDumpPreset(session);
  if (session?.chipset !== "yfy" || !preset) return null;
  const version = session.info.firmwareVersion;
  const resumes = preset.part === "firmware";
  const before = resumes && kept?.version === version ? kept.bytes : new Uint8Array(0);
  const withBefore = (more: Uint8Array) => {
    const bytes = new Uint8Array(before.length + more.length);
    bytes.set(before);
    bytes.set(more, before.length);
    if (resumes) kept = { version, bytes };
    return bytes;
  };
  let bytes = before;
  if (before.length < preset.length) {
    try {
      const rest = await dumpFlashRegion(session.race, preset.startAddr + before.length, preset.length - before.length, {
        signal,
        onProgress: (p) => onPercent(Math.round(((before.length + p.bytesRead) / preset.length) * 100)),
      });
      bytes = withBefore(rest);
    } catch (e) {
      if (e instanceof FlashDumpError && e.partialBytes) withBefore(e.partialBytes);
      throw e;
    }
  }
  return {
    kind: "bootdump",
    blob: new Blob([bytes as BlobPart], { type: "application/octet-stream" }),
    note: bootDumpNote(preset),
  };
}
