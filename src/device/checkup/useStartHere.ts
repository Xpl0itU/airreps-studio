import { useEffect, useRef } from "react";

/**
 * For the heading of each new question and of the verdict: a screen reader reads on from there,
 * and it is on the screen even when the page was scrolled down to the last answer.
 */
export function useStartHere() {
  const heading = useRef<HTMLHeadingElement>(null);
  useEffect(() => {
    heading.current?.focus({ preventScroll: true });
    heading.current?.scrollIntoView({ block: "nearest" });
  }, []);
  return heading;
}
