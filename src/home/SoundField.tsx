import { useEffect, useId, useRef } from "react";
import type { NoiseMode } from "../controls/options";

/** Drawn once at this size; the stage scales it down on phones. */
const W = 1000;
const H = 250;
const CX = W / 2;
const CY = H / 2 - 6;
const SHELL = { rx: 172, ry: 104 };

/** The waves left (−1) and right (1) of the earbuds. Ring 0 is the first outside the shell. */
function arc(ring: number, side: -1 | 1): string {
  const r = SHELL.rx * 0.98 + 14 + ring * 36;
  const x = CX + side * r * 0.84;
  const half = r * 0.62;
  return `M${x} ${CY - half}A${r} ${r} 0 0 ${side === 1 ? 1 : 0} ${x} ${CY + half}`;
}

const OUTER = [0, 1, 2, 3, 4, 5, 6];
const INNER = [-1, -2, -3];
/** Wind blows past in lines that bend around the shell, above and below it. */
const STREAKS = [0, 1, 2].flatMap((n) =>
  ([-1, 1] as const).map((side) => {
    const rest = CY + side * (22 + n * 34);
    const crest = CY + side * (SHELL.ry + 12 + n * 15);
    const reach = SHELL.rx + 64 + n * 22;
    return {
      n,
      d: `M0 ${rest}H${CX - reach}C${CX - reach + 78} ${rest} ${CX - 128} ${crest} ${CX} ${crest}S${CX + reach - 78} ${rest} ${CX + reach} ${rest}H${W}`,
    };
  }),
);

/** Stops the loop while nobody sees it. */
function usePausedOffScreen() {
  const ref = useRef<HTMLDivElement>(null);
  useEffect(() => {
    const field = ref.current;
    if (!field || typeof IntersectionObserver === "undefined") return;
    const seen = new IntersectionObserver(([entry]) => field.toggleAttribute("data-paused", !entry.isIntersecting));
    seen.observe(field);
    return () => seen.disconnect();
  }, []);
  return ref;
}

/**
 * What the current noise mode does with the world outside, around the earbuds: the waves stop at
 * a shell (ANC), run through to the ears (Transparency), or bend around it (Wind). The shell is
 * dashed while a change is on its way. Decoration: the sentence under it says the same in words.
 */
export function SoundField({ mode, pending }: { mode: NoiseMode | null; pending: boolean }) {
  const ref = usePausedOffScreen();
  const id = useId();
  return (
    <div ref={ref} aria-hidden className="sound-field" data-mode={mode ?? "unknown"} data-pending={pending || undefined}>
      <svg viewBox={`0 0 ${W} ${H}`} fill="none">
        <defs>
          <linearGradient id={`${id}shell`} x1="0" x2="1">
            <stop stopColor="#5ca9be" stopOpacity="0.9" />
            <stop offset="0.5" stopColor="#fff" stopOpacity="0.18" />
            <stop offset="1" stopColor="#ec645d" stopOpacity="0.9" />
          </linearGradient>
          <radialGradient id={`${id}calm`}>
            <stop stopColor="#ec645d" stopOpacity="0.2" />
            <stop offset="1" stopColor="#ec645d" stopOpacity="0" />
          </radialGradient>
        </defs>
        <g className="field-outer">
          {OUTER.map((ring) => (
            <g key={ring} style={{ opacity: 1 - ring * 0.13 }}>
              <path className="field-wave" d={`${arc(ring, -1)}${arc(ring, 1)}`} style={{ animationDelay: `${-ring * 0.55}s` }} />
            </g>
          ))}
        </g>
        <g className="field-inner">
          {INNER.map((ring) => (
            <path
              key={ring}
              className="field-wave"
              d={`${arc(ring, -1)}${arc(ring, 1)}`}
              style={{ animationDelay: `${-ring * 0.55}s` }}
            />
          ))}
        </g>
        <g className="field-streaks">
          {STREAKS.map(({ n, d }, i) => (
            <path key={i} className="field-wave" d={d} style={{ animationDelay: `${n * -0.7}s` }} />
          ))}
        </g>
        <g className="field-shell">
          <ellipse cx={CX} cy={CY} rx={SHELL.rx} ry={SHELL.ry} fill={`url(#${id}calm)`} />
          <ellipse className="field-line" cx={CX} cy={CY} rx={SHELL.rx} ry={SHELL.ry} stroke={`url(#${id}shell)`} />
        </g>
      </svg>
    </div>
  );
}
