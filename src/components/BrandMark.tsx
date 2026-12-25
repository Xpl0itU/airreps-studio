import { useEffect, useRef } from "react";
import { LOGO_128, LOGO_BARS, LOGO_BG } from "../brand";
import { cx } from "../util";

/**
 * The AirReps Studio waveform icon.
 *
 * At rest it is one small picture. Hovering the nearest `.brand-hover` ancestor with a mouse
 * makes the bars "talk": a bar-less logo with the five original bars, cut out with alpha,
 * drawn over it on a canvas. Those pictures are fetched on the first hover, so phones never
 * pay for them. Each wave starts from the resting pose, and on hover-out every bar finishes
 * its current cycle and settles, so there's never a jump, however fast the pointer moves.
 */
const SRC = 256;
/** Sprite crop boxes in source px (x, y, w, h), measured from the 256 px logo. */
const BARS = [
  { x: 56, y: 101, w: 29, h: 55, peak: 2.1, dip: 0.7, dur: 760, delay: 0 },
  { x: 85, y: 76, w: 29, h: 104, peak: 1.45, dip: 0.5, dur: 680, delay: 70 },
  { x: 114, y: 50, w: 28, h: 155, peak: 1.22, dip: 0.45, dur: 820, delay: 20 },
  { x: 142, y: 76, w: 29, h: 104, peak: 1.45, dip: 0.5, dur: 640, delay: 110 },
  { x: 172, y: 101, w: 27, h: 54, peak: 2.1, dip: 0.7, dur: 720, delay: 45 },
];

const easeInOut = (t: number) =>
  t < 0.5 ? 2 * t * t : 1 - (-2 * t + 2) ** 2 / 2;

/** Bar height multiplier at phase p ∈ [0, 1): rest → peak → dip → mid → rest. */
function waveAt(p: number, peak: number, dip: number): number {
  const stops = [1, peak, dip, (peak + 1) / 2, 1];
  const seg = Math.min(3, Math.floor(p * 4));
  const t = easeInOut(p * 4 - seg);
  return stops[seg] + (stops[seg + 1] - stops[seg]) * t;
}

function loadImage(src: string): Promise<HTMLImageElement> {
  return new Promise((resolve, reject) => {
    const img = new Image();
    img.onload = () => resolve(img);
    img.onerror = reject;
    img.src = src;
  });
}

export function BrandMark({
  size = 36,
  className,
}: {
  size?: number;
  className?: string;
}) {
  const root = useRef<HTMLSpanElement>(null);
  const canvasRef = useRef<HTMLCanvasElement>(null);
  const stillRef = useRef<HTMLImageElement>(null);
  const bgRef = useRef<HTMLImageElement>(null);

  useEffect(() => {
    const el = root.current;
    const canvas = canvasRef.current;
    const still = stillRef.current;
    const bgImg = bgRef.current;
    const ctx = canvas?.getContext("2d");
    const host = el?.closest<HTMLElement>(".brand-hover") ?? el;
    if (!el || !canvas || !ctx || !host || !still || !bgImg) return;
    const reduce = window.matchMedia?.("(prefers-reduced-motion: reduce)");

    let pictures: Promise<void> | null = null;
    let bars: HTMLImageElement[] = [];
    let disposed = false;
    let raf: number | null = null;
    let hovering = false;
    /** Per bar: when its current wave run started (incl. delay), and the cycle it must end on. */
    const runs: Array<{ start: number; endCycle: number } | null> = BARS.map(
      () => null,
    );

    // Bars only: composited at native 256 px off-screen, then one high-quality downscale
    // to the canvas' device-pixel size. The squircle underneath is a plain <img>.
    const src = document.createElement("canvas");
    src.width = SRC;
    src.height = SRC;
    const sctx = src.getContext("2d");
    const fit = () => {
      const px = Math.round(size * (window.devicePixelRatio || 1));
      if (canvas.width !== px) {
        canvas.width = px;
        canvas.height = px;
      }
    };

    const draw = (scales: number[]) => {
      if (!sctx) return;
      sctx.clearRect(0, 0, SRC, SRC);
      bars.forEach((img, i) => {
        const b = BARS[i];
        const cy = b.y + b.h / 2;
        sctx.save();
        sctx.translate(0, cy);
        sctx.scale(1, scales[i]);
        sctx.translate(0, -cy);
        sctx.drawImage(img, b.x, b.y, b.w, b.h);
        sctx.restore();
      });
      fit();
      ctx.clearRect(0, 0, canvas.width, canvas.height);
      ctx.imageSmoothingEnabled = true;
      ctx.imageSmoothingQuality = "high";
      ctx.drawImage(src, 0, 0, canvas.width, canvas.height);
    };

    const tick = (now: number) => {
      raf = null;
      const scales = BARS.map((b, i) => {
        const run = runs[i];
        if (!run) return 1;
        const t = now - run.start;
        if (t <= 0) return 1;
        const cycle = Math.floor(t / b.dur);
        if (!hovering && cycle >= run.endCycle) {
          runs[i] = null; // finished its last cycle exactly at rest
          return 1;
        }
        return waveAt((t % b.dur) / b.dur, b.peak, b.dip);
      });
      draw(scales);
      const moving = runs.some(Boolean);
      // At rest the untouched logo is shown; it only steps aside while the wave runs,
      // and both swaps happen with every bar at its resting height.
      // Only one stack is ever visible: stacking both would double the anti-aliased rim.
      still.style.visibility = moving ? "hidden" : "visible";
      bgImg.style.visibility = moving ? "visible" : "hidden";
      canvas.style.visibility = moving ? "visible" : "hidden";
      if (moving) raf = requestAnimationFrame(tick);
    };

    const loadPictures = () =>
      Promise.all([loadImage(LOGO_BG), ...LOGO_BARS.map(loadImage)]).then(([bg, ...rest]) => {
        bgImg.src = bg.src;
        bars = rest;
      });

    const onEnter = async (e: PointerEvent) => {
      if (reduce?.matches || e.pointerType !== "mouse") return;
      hovering = true;
      if (!bars.length) {
        pictures ??= loadPictures();
        try {
          await pictures;
        } catch {
          pictures = null; // the still logo stays; the next hover tries again
        }
        if (disposed || !hovering || !bars.length) return;
      }
      const now = performance.now();
      BARS.forEach((b, i) => {
        // Already waving (or settling): just keep going — no restart, no jump.
        if (!runs[i]) runs[i] = { start: now + b.delay, endCycle: Infinity };
      });
      if (raf === null) raf = requestAnimationFrame(tick);
    };

    const onLeave = () => {
      hovering = false;
      const now = performance.now();
      BARS.forEach((b, i) => {
        const run = runs[i];
        if (!run) return;
        const t = now - run.start;
        // Still in its start delay → never moved; otherwise finish the current cycle.
        runs[i] =
          t <= 0 ? null : { ...run, endCycle: Math.floor(t / b.dur) + 1 };
      });
    };

    host.addEventListener("pointerenter", onEnter);
    host.addEventListener("pointerleave", onLeave);
    return () => {
      disposed = true;
      if (raf !== null) cancelAnimationFrame(raf);
      still.style.visibility = "visible";
      bgImg.style.visibility = "hidden";
      canvas.style.visibility = "hidden";
      host.removeEventListener("pointerenter", onEnter);
      host.removeEventListener("pointerleave", onLeave);
    };
  }, [size]);

  return (
    <span
      ref={root}
      aria-hidden
      className={cx("relative block flex-none", className)}
      style={{ width: size, height: size }}
    >
      <img
        ref={bgRef}
        style={{ visibility: "hidden" }}
        alt=""
        width={size}
        height={size}
        className="absolute inset-0 size-full"
      />
      <canvas
        ref={canvasRef}
        width={size * 2}
        height={size * 2}
        className="absolute inset-0 size-full"
        style={{ visibility: "hidden" }}
      />
      {/* The untouched logo, on top whenever the bars are at rest. */}
      <img
        ref={stillRef}
        src={LOGO_128}
        alt=""
        width={size}
        height={size}
        className="absolute inset-0 size-full"
      />
    </span>
  );
}
