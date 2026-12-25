import { shownVersionAfterUpdate } from "../lib/models";
import { sameVersion } from "./builds";

/**
 * What the reported version says about an update that was sent.
 * - `confirmed`: the earbuds report the new version, or their memory was compared and holds it.
 * - `changed`: another number than before, for a file whose own number Studio cannot foresee.
 * - `same-number`: this build shows the same number before and after, so it proves nothing.
 * - `old`: this build brings a new number, and the earbuds still report the old one.
 * - `other`: neither the old number nor the expected one.
 * - `unread`: a version is missing, so there is nothing to compare.
 */
export type Verdict = "confirmed" | "changed" | "same-number" | "old" | "other" | "unread";

/**
 * The version the earbuds should report after this package, or null when it cannot be
 * foreseen. A sound pack leaves the number alone, and older chips leave out additions
 * such as ULTRA.
 */
export function expectedVersion(
  packageVersion: string | null | undefined,
  soundsOnly: boolean,
  before: string | null,
): string | null {
  if (soundsOnly) return before;
  if (!packageVersion) return null;
  return shownVersionAfterUpdate(packageVersion) ?? packageVersion;
}

export function judgeUpdate(v: {
  before: string | null;
  after: string | null;
  expected: string | null;
  /** The memory of the earbuds was compared with this build, and it is the same. */
  matches?: boolean;
}): Verdict {
  const { before, after, expected, matches } = v;
  if (matches) return "confirmed";
  if (!after) return "unread";
  if (sameVersion(before, after)) return !expected || sameVersion(after, expected) ? "same-number" : "old";
  if (expected) return sameVersion(after, expected) ? "confirmed" : "other";
  // Without a number from before there is nothing to compare this one with.
  return before ? "changed" : "unread";
}
