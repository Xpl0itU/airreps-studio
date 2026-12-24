import type { CSSProperties } from "react";
import { Glyph } from "../components/Earbuds";
import { useI18n, type MessageKey } from "../i18n";
import { cx } from "../util";
import { fillOf, STEP, type FlashRun } from "./run";

/** Clips a picture to the part that is lit: from the bottom, between two sides. */
const lit = (fill: number, left = 0, right = 0): CSSProperties => ({
  clipPath: `inset(${(1 - fill) * 100}% ${right}% 0 ${left}%)`,
});

const DIM = "block opacity-[0.22] grayscale";

function ProBud({ fill, mirrored }: { fill: number; mirrored?: boolean }) {
  const picture = (className: string, style?: CSSProperties) => (
    <img src="./buds/pro-bud.webp" alt="" className={cx("h-[170px] w-auto", className)} style={style} />
  );
  return (
    <span className={cx("relative block justify-self-center", mirrored && "-scale-x-100")}>
      {picture(DIM)}
      {picture("bud-lit absolute inset-0 block", lit(fill))}
    </span>
  );
}

/** Other models are drawn: a headset in one piece, or both earbuds side by side. */
function Drawing({ src, fills }: { src: string; fills: [number] | [number, number] }) {
  const picture = (className: string, style?: CSSProperties) => (
    <Glyph src={src} width={210} height={170} className={cx("text-ink", className)} style={style} />
  );
  const [first, second] = fills;
  return (
    <span className="relative col-span-2 block justify-self-center">
      {picture(DIM)}
      {second === undefined ? (
        picture("bud-lit absolute inset-0", lit(first))
      ) : (
        <>
          {picture("bud-lit absolute inset-0", lit(first, 0, 50))}
          {picture("bud-lit absolute inset-0", lit(second, 50, 0))}
        </>
      )}
    </span>
  );
}

interface Part {
  title: MessageKey;
  /** A sentence, or how much of this earbud is written. */
  status: MessageKey | number;
}

const percentOf = (fill: number) => Math.floor(fill * 100);

/** What is said under each earbud. Only where one is written after the other. */
export function earbudParts(run: FlashRun): [Part, Part] | null {
  const { step, bud, side } = run.progress;
  const fill = fillOf(run);
  if (run.device.units === "one-by-one") {
    if (side !== "left" && side !== "right") return null;
    const writing = step <= STEP.copy ? percentOf(side === "left" ? fill.first : fill.second) : "fw.install.written";
    const other = run.otherSideDone ? "fw.install.updated" : "fw.install.next";
    return [
      { title: "fw.side.left", status: side === "left" ? writing : other },
      { title: "fw.side.right", status: side === "right" ? writing : other },
    ];
  }
  if (run.device.units !== "pair" || !bud) return null;
  // The second one is started after the first has been compared with the file.
  const last = step >= STEP.restart ? "fw.install.checked" : step === STEP.compare ? "fw.install.written" : null;
  return [
    { title: "fw.install.first", status: bud === 1 ? percentOf(fill.first) : "fw.install.checked" },
    { title: "fw.install.second", status: bud === 1 ? "fw.install.next" : (last ?? percentOf(fill.second)) },
  ];
}

function Label({ part }: { part: Part }) {
  const { t } = useI18n();
  return (
    <span className="block text-center">
      <span className="block text-[14px] leading-tight font-medium text-ink">{t(part.title)}</span>
      <span className="mt-0.5 block text-[13px] leading-snug text-ink-2">
        {typeof part.status === "number" ? `${part.status}%` : t(part.status)}
      </span>
    </span>
  );
}

/** The earbuds of this update, filling with light as they are written. */
export function EarbudFill({ run }: { run: FlashRun }) {
  const { first, second } = fillOf(run);
  const parts = earbudParts(run);
  const { drawing, units } = run.device;
  return (
    // Left is left, also where text runs from right to left.
    <div dir="ltr" className="grid grid-cols-[repeat(2,minmax(0,137px))] justify-center gap-x-5 gap-y-3">
      {units === "headset" ? (
        <Drawing src={drawing} fills={[first]} />
      ) : drawing.includes("airpods-pro") ? (
        <>
          <ProBud fill={first} />
          <ProBud fill={second} mirrored />
        </>
      ) : (
        <Drawing src={drawing} fills={[first, second]} />
      )}
      {parts && (
        <>
          <Label part={parts[0]} />
          <Label part={parts[1]} />
        </>
      )}
    </div>
  );
}
