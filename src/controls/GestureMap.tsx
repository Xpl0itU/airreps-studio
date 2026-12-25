import { useState } from "react";
import { Undo2 } from "lucide-react";
import { Button, Segmented } from "../components/ui";
import { useI18n } from "../i18n";
import type { KeyedOption } from "./options";
import { WrapSelect } from "./WrapSelect";

export type Side = "L" | "R";

export interface Gesture<T extends string | number> {
  id: string;
  /** How often to press; "hold" is one long press. */
  pattern: 2 | 3 | 5 | "hold";
  title: string;
  options: ReadonlyArray<KeyedOption<T>>;
  left: T | null;
  right: T | null;
  busy: boolean;
  /** Resolves to true when the earbuds took it. */
  set: (side: Side, value: T) => Promise<boolean>;
}

/**
 * The press as a picture: dots for short ones, a bar for a long one. The smallest phones need
 * its room for the words.
 */
function Pattern({ pattern }: { pattern: Gesture<string>["pattern"] }) {
  return (
    <span
      aria-hidden
      className="flex h-9 w-[52px] flex-none items-center justify-center gap-[3px] rounded-[11px] border border-line bg-well max-[359px]:hidden"
    >
      {pattern === "hold" ? (
        <span className="h-[5px] w-[22px] rounded-full bg-teal" />
      ) : (
        Array.from({ length: pattern }, (_, i) => <span key={i} className="size-[5px] rounded-full bg-teal" />)
      )}
    </span>
  );
}

const same = <T extends string | number>(g: Gesture<T>) => g.left === g.right;

/**
 * What each press does. Most people want both earbuds alike, so that is one choice per press;
 * Left and Right show one side at a time.
 */
export function GestureMap<T extends string | number>({ gestures }: { gestures: Gesture<T>[] }) {
  const { t } = useI18n();
  const [side, setSide] = useState<Side | "both">(() => (gestures.every(same) ? "both" : "L"));

  /** What left and right did before one choice for both replaced it. Nothing else remembers that. */
  const [before, setBefore] = useState<{ id: string; left: T; right: T } | null>(null);

  const pick = async (g: Gesture<T>, value: T) => {
    setBefore(null);
    if (side !== "both") {
      await g.set(side, value);
      return;
    }
    const { id, left, right } = g;
    if (left !== value && !(await g.set("L", value))) return;
    // Left took it and right did not: show the side that is different now.
    if (right !== value && !(await g.set("R", value))) return setSide("R");
    if (left !== null && right !== null && left !== right) setBefore({ id, left, right });
  };
  const changed = gestures.find((g) => g.id === before?.id);
  const putBack = async () => {
    if (!changed || !before) return;
    setBefore(null);
    if (changed.left !== before.left && !(await changed.set("L", before.left))) return;
    if (changed.right !== before.right) await changed.set("R", before.right);
  };

  return (
    <div className="grid grid-cols-1">
      <Segmented
        label={t("controls2.gesture.sideAria")}
        options={[
          { value: "both", label: t("controls2.gesture.both") },
          { value: "L", label: t("common.left") },
          { value: "R", label: t("common.right") },
        ]}
        value={side}
        onChange={setSide}
      />
      <div className="mt-1.5 divide-y divide-line">
        {gestures.map((g) => {
          const unread = g.left === null || g.right === null;
          const differ = side === "both" && !same(g);
          const value = differ ? null : side === "R" ? g.right : g.left;
          const placeholder = unread
            ? t("common.notReported")
            : differ
              ? t("controls2.gesture.differ")
              : t("common.unknownChoice", { value: String(value) });
          return (
            <div key={g.id} className="flex items-center gap-3 py-2.5">
              <Pattern pattern={g.pattern} />
              <span className="min-w-0 flex-1 text-[14px] leading-tight font-medium text-ink">{g.title}</span>
              <div className="w-1/2 flex-none max-[359px]:w-[56%]">
                <WrapSelect
                  label={g.title}
                  options={g.options}
                  value={value}
                  placeholder={placeholder}
                  pending={g.busy}
                  disabled={unread}
                  onChange={(v) => void pick(g, v)}
                />
              </div>
            </div>
          );
        })}
      </div>
      {changed && (
        <div role="status" className="well mt-1.5 flex items-center gap-3 py-1.5 ps-4 pe-2">
          <span className="min-w-0 flex-1 py-1 text-[13.5px] leading-snug text-ink-2">
            {t("controls2.gesture.wereDifferent", { press: changed.title })}
          </span>
          <Button icon={Undo2} className="!h-10 flex-none" onClick={() => void putBack()}>
            {t("common.undo")}
          </Button>
        </div>
      )}
    </div>
  );
}
