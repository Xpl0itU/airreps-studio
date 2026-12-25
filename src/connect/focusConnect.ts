import { afterArrival } from "../help/page";

/**
 * The button that was pressed is gone. Goes on at the one that connects (`data-connect`) instead of
 * at the top of the page, unless something that has more to say took the focus.
 */
export function focusConnect(): void {
  afterArrival(() => {
    // The page itself takes it when nothing on it does.
    if (!document.activeElement?.matches("body, [data-section]")) return;
    document.querySelector<HTMLElement>("[data-connect]")?.focus({ preventScroll: true });
  });
}
