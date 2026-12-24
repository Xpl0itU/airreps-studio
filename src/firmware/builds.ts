import { SUPPORTED_MODELS, type AirRepsModelSpec } from "../lib/models";

export const MIN_BATTERY = 20;

/** Steps, ways back and results for the builds under "testers wanted". */
export const TESTER_ISSUE_URL = "https://github.com/airpodsreplicas/airreps-studio/issues/65";

export function modelOf(id: string): AirRepsModelSpec | null {
  return SUPPORTED_MODELS.find((m) => m.id === id) ?? null;
}

export function modelName(id: string): string {
  return modelOf(id)?.name ?? id;
}

/** "V310.1.865.10.ULTRA (Popup + Hi-Fi Chimes)" → code + friendly subtitle. */
export function splitVersion(version: string): {
  code: string;
  subtitle: string | null;
} {
  const m = /^(.*?)\s*\((.+)\)\s*$/.exec(version);
  return m ? { code: m[1], subtitle: m[2] } : { code: version, subtitle: null };
}
