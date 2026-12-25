/** Scrolls until it can be seen and no further, without the ride where people asked for less motion. */
export function bringIntoView(el: Element | null): void {
  const calm = window.matchMedia("(prefers-reduced-motion: reduce)").matches;
  el?.scrollIntoView({ behavior: calm ? "auto" : "smooth", block: "nearest" });
}
