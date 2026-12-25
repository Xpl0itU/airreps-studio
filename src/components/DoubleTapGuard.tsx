import { useEffect, useRef, type MouseEvent, type ReactNode } from "react";

/** A second tap in the same place this soon after the screen changed was meant for the old one. */
const TOO_SOON_MS = 500;
const SAME_PLACE_PX = 24;

/**
 * The buttons of the check follow each other in the same place: a double tap on an answer
 * would also answer the next question, and one on "Fix it" would undo the fix. The second tap
 * is swallowed here, the keyboard and taps anywhere else are not. `screen` names what is shown.
 */
export function DoubleTapGuard({ screen, children }: { screen: string; children: ReactNode }) {
  const changedAt = useRef(-Infinity);
  const last = useRef({ x: -Infinity, y: -Infinity });
  useEffect(() => {
    changedAt.current = performance.now();
  }, [screen]);

  const stop = (e: MouseEvent) => {
    // The keyboard presses buttons without a place on the screen.
    if (e.detail === 0) return;
    const { x, y } = last.current;
    const near = Math.hypot(e.clientX - x, e.clientY - y) < SAME_PLACE_PX;
    if (near && performance.now() - changedAt.current < TOO_SOON_MS) {
      e.preventDefault();
      e.stopPropagation();
    } else last.current = { x: e.clientX, y: e.clientY };
  };
  return (
    <div className="contents" onClickCapture={stop}>
      {children}
    </div>
  );
}
