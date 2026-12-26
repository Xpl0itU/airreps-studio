import type { ReactNode } from "react";
import { cx } from "../util";

/** One of these is on screen at a time, and it is also the name of the whole layer. */
export const UPDATE_HEADING = "update-heading";

/** Where every screen of an update is read out from. */
export function UpdateHeading({
  className = "text-[26px] leading-tight font-semibold tracking-[-0.03em]",
  describedBy,
  children,
}: {
  className?: string;
  /** What belongs to it right away, further down the screen. */
  describedBy?: string;
  children: ReactNode;
}) {
  return (
    <h1
      id={UPDATE_HEADING}
      tabIndex={-1}
      data-autofocus
      aria-describedby={describedBy || undefined}
      className={cx("outline-none", className)}
    >
      {children}
    </h1>
  );
}
