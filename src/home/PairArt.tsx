import { Zap } from "lucide-react";
import type { DeviceView } from "../deviceView";
import { cx } from "../util";
import type { BatteryPart, Together } from "./pair";

/**
 * The connected earbuds. The picture holds both of them on one square, so each half can be shown
 * on its own: one that charges sits lower, one that does not answer is only an outline.
 */
export function PairArt({
  view,
  parts,
  together,
  arriving,
}: {
  view: DeviceView;
  parts: BatteryPart[];
  together: Together;
  /** Just connected: the two move in from the sides, once. */
  arriving: boolean;
}) {
  if (view.singleUnit) {
    return (
      <div className="pair-art" role="img" aria-label={view.modelName}>
        <span className="pair-whole" style={{ backgroundImage: `url("${view.image}")` }} />
      </div>
    );
  }
  return (
    <div className="pair-art" role="img" aria-label={view.modelName} data-arriving={arriving || undefined}>
      {(["left", "right"] as const).map((side) => {
        const missing = together === side;
        const charging = !missing && parts.some((p) => p.id === side && p.charging === true);
        return (
          <span
            key={side}
            className={cx("pair-half", side === "right" && "pair-right")}
            data-missing={missing || undefined}
            data-charging={charging || undefined}
          >
            <span
              className="pair-bud"
              style={
                missing
                  ? { maskImage: `url("${view.image}")`, WebkitMaskImage: `url("${view.image}")` }
                  : { backgroundImage: `url("${view.image}")` }
              }
            />
            {charging && (
              <span className="pair-bolt">
                <Zap size={13} strokeWidth={2.4} fill="currentColor" />
              </span>
            )}
          </span>
        );
      })}
    </div>
  );
}
