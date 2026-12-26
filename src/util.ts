import { RACE_CMD } from "./lib/race";
import { SUPPORTED_MODELS, type AirRepsModelSpec } from "./lib/models";
import { getFlyccFotaUrls } from "./lib/airohaProject";

/** localStorage helpers — storage can be blocked, so every access is guarded. */
export function readStore(key: string): string | null {
  try {
    return window.localStorage.getItem(key);
  } catch {
    return null;
  }
}

/** False when it is not there afterwards: the storage is blocked or full. */
export function writeStore(key: string, value: string): boolean {
  try {
    window.localStorage.setItem(key, value);
  } catch {
    // What is there says it all.
  }
  return readStore(key) === value;
}

export function clamp(v: number, min: number, max: number): number {
  return Math.max(min, Math.min(max, v));
}

export function formatHz(f: number): string {
  if (f >= 1000) {
    const k = f / 1000;
    return `${k >= 10 ? Math.round(k) : Math.round(k * 10) / 10}k`;
  }
  return `${Math.round(f)}`;
}

export function formatDb(db: number, digits = 1): string {
  const v = Math.abs(db) < 0.05 ? 0 : db;
  return `${v > 0 ? "+" : ""}${v.toFixed(digits)}`;
}

export function formatBytes(n: number): string {
  if (n >= 1024 * 1024) return `${(n / (1024 * 1024)).toFixed(2)} MB`;
  if (n >= 1024) return `${(n / 1024).toFixed(1)} KB`;
  return `${n} B`;
}

export function hex16(n: number): string {
  return `0x${n.toString(16).toUpperCase().padStart(4, "0")}`;
}

export function hex32(n: number): string {
  return `0x${n.toString(16).toUpperCase().padStart(8, "0")}`;
}

export async function copyText(text: string): Promise<boolean> {
  try {
    await navigator.clipboard.writeText(text);
    return true;
  } catch {
    try {
      const ta = document.createElement("textarea");
      ta.value = text;
      ta.style.position = "fixed";
      ta.style.opacity = "0";
      document.body.appendChild(ta);
      ta.select();
      const ok = document.execCommand("copy");
      ta.remove();
      return ok;
    } catch {
      return false;
    }
  }
}

/** Resolve the AirReps model from the firmware project (e.g. V310.1.865.8 → S865, S505 → Pro 2 V5.2 TB), model number + SDK fallback, or headset capabilities. */
export function resolveModel(
  firmwareVersion: string | null,
  opts?: {
    isAirPodsMax?: boolean;
    modelNumber?: string | null;
    sdkVersion?: string | null;
    buildInfo?: string[] | null;
    fotaCompany?: string | null;
    fotaModule?: string | null;
  },
): AirRepsModelSpec | null {
  if (opts?.isAirPodsMax) {
    return SUPPORTED_MODELS.find((m) => m.id === "max-v3-tb") ?? null;
  }
  const versionOrCompany = [opts?.fotaCompany, firmwareVersion]
    .filter((s): s is string => Boolean(s && s.trim()))
    .join(" ");
  if (versionOrCompany) {
    if (
      /(?:^|[._\s-])(?:H20|H21|H22|H23|H25|H230)(?:$|[._\s-])|\bV?152\.\d+\.(?:20|21|22|23|230)\./i.test(
        versionOrCompany,
      )
    ) {
      return SUPPORTED_MODELS.find((m) => m.id === "max-v3-tb") ?? null;
    }
    const urls = getFlyccFotaUrls(
      firmwareVersion || opts?.fotaCompany || "",
      opts?.fotaCompany,
    );
    if (urls) {
      if (urls.project === "S62" || urls.project === "S65") {
        return SUPPORTED_MODELS.find((m) => m.id === "airpods4-v3-tb") ?? null;
      }
      const matched = SUPPORTED_MODELS.find((m) => m.yfyProject === urls.project);
      if (matched) return matched;
    }
  }
  const modelNum = (opts?.modelNumber ?? "").trim().toUpperCase();
  const chipBlob = [
    opts?.sdkVersion ?? "",
    ...(opts?.buildInfo ?? []),
    opts?.fotaModule ?? "",
  ].join(" ");
  if (/^(?:A2096|A3184)$/i.test(modelNum)) {
    return SUPPORTED_MODELS.find((m) => m.id === "max-v3-tb") ?? null;
  }
  if (/^A306[345]$/i.test(modelNum) && /AB1563/i.test(chipBlob)) {
    return SUPPORTED_MODELS.find((m) => m.id === "pro3-v6-tb") ?? null;
  }
  if (
    /^A269[89]$|^A2931$|^A304[789]$/i.test(modelNum) &&
    /AB1562/i.test(chipBlob)
  ) {
    return SUPPORTED_MODELS.find((m) => m.id === "pro2-v52-tb") ?? null;
  }
  if (/^A256[45]$/i.test(modelNum) && /AB1562/i.test(chipBlob)) {
    return SUPPORTED_MODELS.find((m) => m.id === "airpods3-v1e-tb") ?? null;
  }
  if (/^A203[12]$/i.test(modelNum) && /AB1562/i.test(chipBlob)) {
    return SUPPORTED_MODELS.find((m) => m.id === "airpods2-v3e-tb") ?? null;
  }
  return null;
}

const CMD_NAMES: Record<number, string> = (() => {
  const out: Record<number, string> = { 0x2c01: "FIND_ME" };
  for (const [name, id] of Object.entries(RACE_CMD)) out[id] = name;
  return out;
})();

export function raceCmdName(cmd: number): string {
  return CMD_NAMES[cmd] ?? "UNKNOWN";
}

/** A public issue about Studio. */
export const issueUrl = (issue: number): string => `https://github.com/airpodsreplicas/airreps-studio/issues/${issue}`;

export function cx(...parts: Array<string | false | null | undefined>): string {
  return parts.filter(Boolean).join(" ");
}

/** Parse "0xFB01" or "FB01" (always hex, like every NVKEY reference) into an id. */
export function parseNvkeyId(text: string): number | null {
  const t = text.trim().replace(/^0x/i, "");
  if (!/^[0-9a-f]{1,4}$/i.test(t)) return null;
  return parseInt(t, 16);
}

/** A sentence with the space that goes before the next one. A Chinese full stop brings its own. */
export const withGap = (sentence: string): string => (/[。！？：]$/.test(sentence) ? sentence : `${sentence} `);

export const sentences = (parts: readonly string[]): string => parts.map(withGap).join("").trimEnd();
