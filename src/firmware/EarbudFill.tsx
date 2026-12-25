import type { CSSProperties } from "react";
import { useI18n, type MessageKey } from "../i18n";
import { cx } from "../util";
import { fillOf, STEP, type FlashRun } from "./run";

/** Clips a picture to the part that is lit: from the bottom, between two sides. */
const lit = (fill: number, left = 0, right = 0): CSSProperties => ({
  clipPath: `inset(${(1 - fill) * 100}% ${right}% 0 ${left}%)`,
});

/**
 * The photo of the model, dark first and filled with light on top. A pair is one square picture
 * with empty space above and below the earbuds, which is cut off here so that the light starts
 * at their lower end.
 */
function Picture({ src, fills }: { src: string; fills: [number] | [number, number] }) {
  const [first, second] = fills;
  const picture = (className: string, style?: CSSProperties) => (
    <img
      src={src}
      alt=""
      className={cx(second === undefined ? "size-[190px]" : "h-[170px] w-[267px] max-w-none object-cover", className)}
      style={style}
    />
  );
  return (
    <span className="relative col-span-2 block justify-self-center">
      {picture("block opacity-[0.22] grayscale")}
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
    // The large number on the page already counts this earbud alone.
    const writing = step <= STEP.copy ? "fw.install.writing" : "fw.install.written";
    const other = (side === "left" ? fill.second : fill.first) ? "fw.install.updated" : "fw.install.next";
    return [
      { title: "common.leftEarbud", status: side === "left" ? writing : other },
      { title: "common.rightEarbud", status: side === "right" ? writing : other },
    ];
  }
  if (run.device.units !== "pair" || !bud) return null;
  const writing = (part: number) => (part === 1 ? "fw.install.written" : percentOf(part));
  // The second one is started after the first has been compared with the file.
  const last = step >= STEP.restart ? "fw.install.checked" : writing(fill.second);
  return [
    { title: "fw.install.first", status: bud === 1 ? writing(fill.first) : "fw.install.checked" },
    { title: "fw.install.second", status: bud === 1 ? "fw.install.next" : last },
  ];
}

/** The room for the words, before the engine says which earbud it is at. */
const COMING: [Part, Part] = [
  { title: "fw.install.first", status: "fw.install.next" },
  { title: "fw.install.second", status: "fw.install.next" },
];
const namesThemLater = ({ family, device }: FlashRun) =>
  device.units === "pair" && (family === "yfy" || family === "hr");

function Label({ part, hidden }: { part: Part; hidden: boolean }) {
  const { t } = useI18n();
  return (
    <span className={cx("block text-center", hidden && "invisible")}>
      <span className="block text-[14px] leading-tight font-medium text-ink">{t(part.title)}</span>
      <span className="mt-0.5 block text-[13px] leading-snug text-ink-2">
        {typeof part.status === "number" ? <span translate="no">{part.status}%</span> : t(part.status)}
      </span>
    </span>
  );
}

/** The earbuds of this update, filling with light as they are written. */
export function EarbudFill({ run }: { run: FlashRun }) {
  const { first, second } = fillOf(run);
  const named = earbudParts(run);
  const parts = named ?? (namesThemLater(run) ? COMING : null);
  const { image, units } = run.device;
  return (
    // Left is left, also where text runs from right to left.
    <div dir="ltr" className="grid grid-cols-[repeat(2,minmax(0,137px))] justify-center gap-x-5 gap-y-3">
      <Picture src={image} fills={units === "headset" ? [first] : [first, second]} />
      {parts && (
        <>
          <Label part={parts[0]} hidden={!named} />
          <Label part={parts[1]} hidden={!named} />
        </>
      )}
    </div>
  );
}
