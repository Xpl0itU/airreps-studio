import { afterArrival } from "../help/parts";

/**
 * The button that was pressed is gone. Goes on at the one that connects (`data-connect`) instead of
 * at the top of the page, unless something that has more to say took the focus.
 */
export function focusConnect(): void {
  afterArrival(() => {
    if (document.activeElement !== document.body) return;
    document.querySelector<HTMLElement>("[data-connect]")?.focus({ preventScroll: true });
  });
}
