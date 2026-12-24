/** What someone has typed so far, so that closing the form by accident loses nothing. */

import type { ReportOpenRequest } from "./store";
import { REPORT_CATEGORIES, REPORT_LIMITS, type ReportCategory } from "./schema";

const KEY = "airreps.reportDraft";

export interface Draft {
  category: ReportCategory | null;
  description: string;
  contact: string;
  /** Name of the model picked from the list, or empty. */
  model: string;
}

const EMPTY: Draft = { category: null, description: "", contact: "", model: "" };

function text(value: unknown, max: number): string {
  return typeof value === "string" ? value.slice(0, max) : "";
}

function loadDraft(): Draft {
  try {
    const v = JSON.parse(window.sessionStorage.getItem(KEY) ?? "{}") as Record<string, unknown>;
    return {
      category: (REPORT_CATEGORIES as readonly unknown[]).includes(v.category)
        ? (v.category as ReportCategory)
        : null,
      description: text(v.description, REPORT_LIMITS.descriptionMax),
      contact: text(v.contact, REPORT_LIMITS.contactMax),
      model: text(v.model, 80),
    };
  } catch {
    return EMPTY;
  }
}

export function saveDraft(draft: Draft | null): void {
  try {
    if (draft && Object.values(draft).some(Boolean)) {
      window.sessionStorage.setItem(KEY, JSON.stringify(draft));
    } else window.sessionStorage.removeItem(KEY);
  } catch {
    // storage blocked: the draft still lives in memory while the form is open
  }
}

/** The saved draft, with what the button that opened the form already knows. */
export function startDraft(request: ReportOpenRequest | null): Draft {
  const saved = loadDraft();
  const opening = request?.description;
  return {
    ...saved,
    category: request?.category ?? saved.category,
    description:
      opening && !saved.description.startsWith(opening) ? `${opening} ${saved.description}` : saved.description,
  };
}
