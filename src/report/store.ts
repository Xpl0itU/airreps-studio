/**
 * Open/close state for the report form, kept outside React context so any
 * component (or a plain function) can open it with one call and no prop wiring.
 */

import { useSyncExternalStore } from "react";
import type { ReportCategory } from "./schema";

export interface ReportOpenRequest {
  /** Short tag for where the form was opened from, e.g. `header`, `connect-error`. */
  source: string;
  /** Pre-selected problem type when the entry point already knows it. */
  category?: ReportCategory;
  /**
   * The error on screen at that moment; sent (masked) with the report. For `follow-up`, the ID of
   * the report this one adds to.
   */
  message?: string;
  /** First words for the report, for a button that knows what it is about. Can be changed. */
  description?: string;
  /** Gets the ID once the report has arrived, for a page that asked for it. */
  onSent?: (id: string) => void;
}

export interface ReportUiState {
  open: boolean;
  /** The form, or only the list of what was sent from this browser. */
  view: "form" | "mine";
  request: ReportOpenRequest | null;
  /** Bumps on every open so the form can take a fresh diagnostics snapshot. */
  nonce: number;
}

/** What a test recorded, as text. It goes along with a report as a file, and its owner sees it first. */
export interface RecordedMeasurement {
  text: string;
  /** Lines the earbuds sent. */
  lines: number;
  /** For the maintainers, next to the file. */
  note: string;
}

let recorded: () => RecordedMeasurement | null = () => null;

/** For the page of a test. The form asks each time it opens. */
export function offerMeasurement(take: () => RecordedMeasurement | null): void {
  recorded = take;
}

export const takeMeasurement = (): RecordedMeasurement | null => recorded();

let state: ReportUiState = { open: false, view: "form", request: null, nonce: 0 };
const listeners = new Set<() => void>();

function set(next: ReportUiState): void {
  state = next;
  for (const cb of listeners) cb();
}

export function openReport(request: ReportOpenRequest = { source: "unknown" }): void {
  set({ open: true, view: "form", request, nonce: state.nonce + 1 });
}

/** "Your reports", for a page that knows its owner has sent one. */
export function openYourReports(): void {
  set({ open: true, view: "mine", request: null, nonce: state.nonce + 1 });
}

export function closeReport(): void {
  if (state.open) set({ ...state, open: false });
}

function subscribe(cb: () => void): () => void {
  listeners.add(cb);
  return () => listeners.delete(cb);
}

export function useReportUi(): ReportUiState {
  return useSyncExternalStore(subscribe, () => state, () => state);
}
