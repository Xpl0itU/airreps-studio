import { useEffect, useRef } from "react";

/**
 * For the heading of each new question and of the verdict: a screen reader reads on from there,
 * and it is on the screen even when the page was scrolled down to the last answer. `screen`
 * names what is shown, for a heading that stays while the rest changes.
 */
export function useStartHere(screen = "") {
  const heading = useRef<HTMLHeadingElement>(null);
  useEffect(() => {
    heading.current?.focus({ preventScroll: true });
    heading.current?.scrollIntoView({ block: "nearest" });
  }, [screen]);
  return heading;
}
