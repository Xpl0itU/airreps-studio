import type { CSSProperties } from "react";
import { cx } from "../util";

/** Tint any monochrome SVG with `currentColor` (so black Apple glyphs read on dark UI). */
export function Glyph({
  src,
  width,
  height,
  className,
  style,
  label,
}: {
  src: string;
  width: number;
  height: number;
  className?: string;
  style?: CSSProperties;
  label?: string;
}) {
  const mask = `url("${src}") center / contain no-repeat`;
  return (
    <span
      role={label ? "img" : undefined}
      aria-label={label}
      aria-hidden={label ? undefined : true}
      className={cx("inline-block flex-none bg-current", className)}
      style={{ width, height, WebkitMask: mask, mask, ...style }}
    />
  );
}

/**
 * One bud from the Apple-style AirPods Pro glyph pair (`airpods-pro.svg`). The pair is drawn from the
 * inner side, tips towards the viewer, so its left half is the right earbud (the tip points forwards).
 */
export function BudGlyph({
  side,
  size = 22,
  className,
}: {
  side: "L" | "R";
  size?: number;
  className?: string;
}) {
  const mask = `url("./buds/airpods-pro.svg") ${side === "L" ? "100%" : "0%"} 50% / 200% 100% no-repeat`;
  return (
    <span
      aria-hidden
      className={cx("inline-block flex-none bg-current", className)}
      style={{ width: size * (20 / 29), height: size, WebkitMask: mask, mask }}
    />
  );
}

/**
 * Real product render on a dark surface: soft spotlight behind, contact shadow below,
 * crisp drop shadow on the object.
 */
export function ProductRender({
  src,
  alt,
  size = 160,
  className,
}: {
  src: string;
  alt: string;
  size?: number;
  className?: string;
}) {
  return (
    <div
      className={cx("relative isolate grid flex-none place-items-center", className)}
      style={{ width: size, height: size }}
    >
      <span
        aria-hidden
        className="absolute inset-0 -z-10 rounded-full"
        style={{
          background:
            "radial-gradient(closest-side, rgb(255 255 255 / 0.15), rgb(92 169 190 / 0.10) 48%, rgb(236 100 93 / 0.05) 68%, transparent 100%)",
        }}
      />
      <span
        aria-hidden
        className="absolute -z-10 rounded-[50%]"
        style={{
          left: "18%",
          right: "18%",
          bottom: "13%",
          height: "9%",
          background: "radial-gradient(closest-side, rgb(0 0 0 / 0.65), transparent)",
          filter: "blur(3px)",
        }}
      />
      <img
        src={src}
        alt={alt}
        width={size}
        height={size}
        draggable={false}
        className="size-full object-contain select-none"
        style={{
          filter: "drop-shadow(0 10px 18px rgb(0 0 0 / 0.5)) drop-shadow(0 1px 1px rgb(0 0 0 / 0.35))",
        }}
      />
    </div>
  );
}
