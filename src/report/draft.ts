/** What someone has written so far, so that closing the form by accident loses nothing. */

import { REPORT_CATEGORIES, REPORT_LIMITS, type ReportCategory } from "./schema";
import type { ReportOpenRequest } from "./store";

export interface Draft {
  category: ReportCategory | null;
  description: string;
  contact: string;
  /** Name of the model picked from the list, one of the other answers there, or empty. */
  model: string;
  /** What the shop called them, for a model that is not in the list. */
  shopName: string;
  /** Too big for the browser's storage, so it is only kept until the page is reloaded. */
  image: Blob | null;
}

const images = new Map<string, Blob>();

/** An answer to our question belongs to one report, and never mixes with a new one. */
function keyFor(request: ReportOpenRequest | null): string {
  return request?.source === "follow-up" ? `airreps.reportDraft.${request.message}` : "airreps.reportDraft";
}

function text(value: unknown, max: number): string {
  return typeof value === "string" ? value.slice(0, max) : "";
}

/** The saved draft, with what the button that opened the form already knows. */
export function startDraft(request: ReportOpenRequest | null): Draft {
  const key = keyFor(request);
  let saved: Partial<Record<keyof Draft, unknown>> = {};
  try {
    saved = (JSON.parse(window.sessionStorage.getItem(key) ?? "{}") ?? {}) as typeof saved;
  } catch {
    // storage blocked, or not ours: start empty
  }
  return {
    category:
      request?.category ?? REPORT_CATEGORIES.find((category) => category === saved.category) ?? null,
    description: text(saved.description, REPORT_LIMITS.descriptionMax) || (request?.description ?? ""),
    contact: text(saved.contact, REPORT_LIMITS.contactMax),
    model: text(saved.model, REPORT_LIMITS.modelNameMax),
    shopName: text(saved.shopName, REPORT_LIMITS.modelNameMax),
    image: images.get(key) ?? null,
  };
}

export function saveDraft(request: ReportOpenRequest | null, draft: Draft | null): void {
  const key = keyFor(request);
  const { image = null, ...written }: Partial<Draft> = draft ?? {};
  // Only what somebody wrote is kept. The words of a button would be wrong in the next report.
  if (written.description === request?.description) delete written.description;
  if (image) images.set(key, image);
  else images.delete(key);
  try {
    if (Object.values(written).some(Boolean)) window.sessionStorage.setItem(key, JSON.stringify(written));
    else window.sessionStorage.removeItem(key);
  } catch {
    // storage blocked: the draft still lives in memory while the form is open
  }
}
