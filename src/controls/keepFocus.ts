import { useEffect } from "react";

/** No text fields: a phone would open its keyboard for them. */
const CONTROLS = "button, select, input[type=range], a[href]";

const off = (el: Element) => !el.isConnected || el.matches(":disabled");

/** What Tab would stop at in here. */
export function controlsIn(place: Element | null): HTMLElement[] {
  const all = Array.from(place?.querySelectorAll<HTMLElement>(CONTROLS) ?? []);
  return all.filter((el) => !off(el) && el.tabIndex >= 0);
}

/** The control before the one that switched off; the first one when that is gone altogether. */
function nearest(lost: HTMLElement, row: Element): HTMLElement | undefined {
  const all = controlsIn(row);
  const before = lost.isConnected
    ? all.filter((el) => lost.compareDocumentPosition(el) & Node.DOCUMENT_POSITION_PRECEDING)
    : [];
  return before.at(-1) ?? all[0];
}

/**
 * Keeps the keyboard focus in `area` when the button it was on goes away or switches off:
 * "Save" with nothing left to save, a notice that was put away. Browsers just drop the focus
 * then. Here it moves to the next control of the same setting, else to the top of the area.
 */
export function useKeepFocus(area: string) {
  useEffect(() => {
    const main = document.querySelector("main");
    if (!main) return;
    let last: HTMLElement | null = null;
    let row = "";
    const onFocus = (e: FocusEvent) => {
      const el = e.target as HTMLElement;
      last = el.closest(area) ? el : null;
      row = el.closest(".setting-item")?.id ?? "";
    };
    // A click on an empty spot also leaves the button, but on purpose. The browser reports a
    // removed button before it is gone, so look a moment later.
    const onBlur = () =>
      window.setTimeout(() => {
        if (last && !off(last) && document.activeElement !== last) last = null;
      });
    const observer = new MutationObserver(() => {
      const focused = document.activeElement;
      if (!last || !off(last) || (focused !== last && focused !== document.body)) return;
      const setting = document.getElementById(row);
      const place = setting
        ? // Nothing while the setting is being read. Its next change comes back here.
          nearest(last, setting)
        : (document.querySelector<HTMLElement>(`${area} h1`) ??
          controlsIn(document.querySelector(area))[0] ??
          controlsIn(main)[0]);
      place?.focus({ preventScroll: true });
    });
    document.addEventListener("focusin", onFocus);
    document.addEventListener("focusout", onBlur);
    observer.observe(main, { subtree: true, childList: true, attributeFilter: ["disabled"] });
    return () => {
      observer.disconnect();
      document.removeEventListener("focusin", onFocus);
      document.removeEventListener("focusout", onBlur);
    };
  }, [area]);
}
