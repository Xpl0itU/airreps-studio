/**
 * Commands of test builds: a write to setting 33 with values that setting does not have. No other
 * firmware knows them, and there setting 33 is Conversation Awareness, so `YfyDevice.testCommand`
 * sends them to the build they belong to only.
 */

export const TEST_SETTING_ID = 33;

export interface TestBuild<T> {
  /** For error messages, as in "a nod command". */
  name: string;
  /** Whether earbuds with this version know the commands. */
  runs: (version: string | null | undefined) => boolean;
  /** The line the earbuds send for a command, apart from the usual answer. Null for any other line. */
  answer: (payload: Uint8Array) => T | null;
  /** Whether the same line comes once more, when the other earbud has had its say. */
  more?: (line: T, code: number) => boolean;
}

const isVersion =
  (version: RegExp) =>
  (said: string | null | undefined): boolean =>
    version.test(said?.trim() ?? "");

// Here and not with their commands: Studio asks this for every pair that connects.
/** ULTRA v1.8T8, v1.9T1, v1.9.0 and v1.9T2 for Pro 2 V5.3 TB (S705), which correct nods: `nodCorrection.ts`. */
export const isNodTestBuild = isVersion(/^V?310\.1\.705\.59\.ULTRA\.v1\.(8T8|9T[12]|9\.0)$/i);
/** ULTRA v1.8T12 for the same earbuds, which tries three repairs for two devices: `twoDevices.ts`. */
export const isTwoDevicesBuild = isVersion(/^V?310\.1\.705\.59\.ULTRA\.v1\.8T12$/i);
