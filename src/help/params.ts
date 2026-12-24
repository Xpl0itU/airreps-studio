import { placeSearch, readPlace, type Place } from "../navigation";

const START: Place = { tab: "home", section: null };

/** Changes one key of the address without a new history entry; null removes it. */
export function writeParam(name: string, value: string | null): void {
  const params = new URLSearchParams(window.location.search);
  if (params.get(name) === value) return;
  if (value === null) params.delete(name);
  else params.set(name, value);
  const search = placeSearch(readPlace(window.location.search) ?? START, params.toString());
  history.replaceState(history.state, "", window.location.pathname + search);
}

export function readParam(name: string): string | null {
  return typeof window === "undefined" ? null : new URLSearchParams(window.location.search).get(name);
}

/** A link to a place in Studio that carries nothing else from this visit, for sharing. */
export function shareLink(place: Place, params: Record<string, string> = {}): string {
  return window.location.origin + window.location.pathname + placeSearch(place, new URLSearchParams(params).toString());
}
