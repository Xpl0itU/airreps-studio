/** What the Home screen shows about the sound. Filled by the Sound section. */
export interface SoundSummary {
  /** Name of the preset or the owner's own curve. */
  name: string;
  /** Gains in dB from low to high for the small curve; null when the curve isn't known. */
  gains: number[] | null;
  /**
   * `saved`: stored on the earbuds and playing. `trying`: playing until the earbuds restart.
   * `draft`: only in this browser. `unknown`: Studio can't tell.
   */
  state: "saved" | "trying" | "draft" | "unknown";
}

export function useSoundSummary(): SoundSummary | null {
  return null;
}
