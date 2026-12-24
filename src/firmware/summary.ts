/** What the Home screen shows about the firmware. Filled by the Firmware section. */
export interface FirmwareSummary {
  /** Short name of what is installed, e.g. "ULTRA v1.7.0" or "865.8". */
  installed: string | null;
  /** The build recommended for this exact pair, when it is not installed. */
  recommended: string | null;
  /** `latest` only when the recommended build is known to be installed. */
  state: "update" | "latest" | "none" | "unknown";
}

export function useFirmwareSummary(): FirmwareSummary | null {
  return null;
}
