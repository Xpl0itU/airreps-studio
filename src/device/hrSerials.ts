/** The three serial numbers of HR earbuds. Each is written and read back on its own. */
export const HR_SERIAL_FIELDS = ["case", "left", "right"] as const;
export type HrSerialField = (typeof HR_SERIAL_FIELDS)[number];

export type HrSerials = Record<HrSerialField, string>;
/** What the owner typed; a field without an entry shows what the earbuds have. */
export type HrSerialDrafts = Partial<HrSerials>;

export interface HrSerialResult {
  field: HrSerialField;
  wanted: string;
  /** What the earbuds answered afterwards; null when the write failed or they did not answer. */
  stored: string | null;
  /** Nothing was sent. */
  failed: boolean;
}

/** What became of one write. Null: it failed. */
type Answer = Pick<HrSerialResult, "stored"> | null;

/** The fields whose text differs from what the earbuds have. */
export function changedSerials(stored: HrSerials, drafts: HrSerialDrafts): HrSerialField[] {
  return HR_SERIAL_FIELDS.filter((field) => {
    const draft = drafts[field]?.trim();
    return draft !== undefined && draft !== stored[field];
  });
}

/**
 * Writes the changed serial numbers one after the other. It stops at the first failed write:
 * the rest would most likely fail for the same reason, and stay on screen as not saved.
 */
export async function writeHrSerials(
  fields: HrSerialField[],
  drafts: HrSerialDrafts,
  write: (field: HrSerialField, value: string) => Promise<Answer>,
): Promise<HrSerialResult[]> {
  const results: HrSerialResult[] = [];
  for (const field of fields) {
    const wanted = (drafts[field] ?? "").trim();
    const answer = await write(field, wanted);
    results.push({ field, wanted, stored: answer?.stored ?? null, failed: !answer });
    if (!answer) break;
  }
  return results;
}

/** Drops the drafts the earbuds now hold. Everything else stays as typed. */
export function draftsAfter(drafts: HrSerialDrafts, results: HrSerialResult[]): HrSerialDrafts {
  const next = { ...drafts };
  for (const { field, wanted, stored } of results) if (stored === wanted) delete next[field];
  return next;
}
