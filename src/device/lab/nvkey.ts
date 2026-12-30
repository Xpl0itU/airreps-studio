import type { MessageKey } from "../../i18n";
import { extractProjectCode } from "../../lib/airohaProject";
import { iphoneIdentityCheckApplies } from "../../lib/appleModeBuilds";
import { IDENTITY_RECORDS, filledLength, identityRules } from "../../lib/iphoneIdentity";
import { isIdentityNvkey, type CustomNvkeyWriteResult } from "../../lib/yfy";

export const QUICK_KEYS: Array<{ key: number; label?: MessageKey }> = [
  { key: 0xfb01, label: "lab.qkSerial" },
  { key: 0xfc06, label: "lab.qkFwVersion" },
  // New in 865.10. Nobody has shown what they do, so they have no name here.
  { key: 0xfc08 },
  { key: 0xfc0c },
  // 0xF204 is the AAC codec switch (`YFY_NVKEY.AAC_ENABLE`), not the multipoint flag
  // it was once labelled as. Off means the earbuds fall back to SBC.
  { key: 0xf204, label: "lab.qkAacCodec" },
  { key: 0xf203, label: "lab.qkBtName" },
  { key: 0xfb02, label: "lab.qkModel" },
];

/** Caution shown in the inspector while a key with a known side effect is selected. */
export function nvkeyCautionKey(key: number | null): MessageKey | null {
  if (key === 0xf204) return "lab.f204Notice";
  if (key === 0xfc06) return "lab.fc06Notice";
  if (isIdentityNvkey(key)) return "lab.identityKeyNotice";
  return null;
}

/** A value on screen, and the connection it was read over. */
export interface NvkeyRead {
  sessionId: number;
  key: number;
  length: number;
}

/**
 * Extra gate for writing an iPhone identity key (0xFB00–0xFB24) from the inspector.
 * A community report: one 1-byte write, relayed by default, replaced the serial on both
 * buds. Such a key must be read first, from the pair that is connected now, and a value of
 * a different length than the one read needs the key id typed out.
 */
export function identityWriteGate(i: {
  sessionId: number | null;
  key: number | null;
  lastRead: NvkeyRead | null;
  newLength: number;
  typed: string;
}): { needsRead: boolean; needsTyped: boolean; cleared: boolean } {
  if (!isIdentityNvkey(i.key)) return { needsRead: false, needsTyped: false, cleared: true };
  if (!i.lastRead || i.lastRead.key !== i.key || i.lastRead.sessionId !== i.sessionId) {
    return { needsRead: true, needsTyped: false, cleared: false };
  }
  if (i.lastRead.length === i.newLength) {
    return { needsRead: false, needsTyped: false, cleared: true };
  }
  const want = (i.key ?? 0).toString(16).toUpperCase().padStart(4, "0");
  const got = i.typed.trim().toUpperCase().replace(/^0X/, "");
  return { needsRead: false, needsTyped: true, cleared: got === want };
}

/**
 * How many characters this text needs on the connected earbuds when `bytes` has fewer, otherwise
 * null: a short one shifts the serial numbers a Mac shows (see `IdentityRules.fullLength`).
 */
export function lengthNeeded(key: number | null, bytes: Uint8Array | null, firmwareVersion: string | null): number | null {
  const project = extractProjectCode(firmwareVersion);
  const id = IDENTITY_RECORDS.find((r) => r.key === key)?.id;
  if (!id || !bytes?.length || !iphoneIdentityCheckApplies(project, firmwareVersion)) return null;
  const needed = identityRules(project).fullLength[id];
  return needed && filledLength(bytes) < needed ? needed : null;
}

/** The same text with spaces behind it. That is how the maker fills up a short one. */
export function filledUp(bytes: Uint8Array, length: number): Uint8Array {
  const out = new Uint8Array(length).fill(0x20);
  out.set(bytes.subarray(0, Math.min(length, filledLength(bytes))));
  return out;
}

/** Toast copy for a Lab NVKEY write, from what the partner really holds afterwards. */
export function nvkeyWriteOutcome(
  partner: CustomNvkeyWriteResult["partner"],
): { tone: "success" | "warning"; body: MessageKey } {
  switch (partner) {
    case "verified":
      return { tone: "success", body: "lab.relayedPartner" };
    case "not-relayed":
      return { tone: "success", body: "lab.primaryOnly" };
    case "no-partner":
      return { tone: "warning", body: "lab.relayNoPartner" };
    case "mismatch":
      return { tone: "warning", body: "lab.relayMismatch" };
    case "unreadable":
      return { tone: "warning", body: "lab.relayUnreadable" };
    case "relay-failed":
      return { tone: "warning", body: "lab.relayFailed" };
  }
}
