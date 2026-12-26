import { ChevronRight } from "lucide-react";
import { Tile } from "../components/ui";
import { useMark } from "../controls/marks";
import type { ControlItem } from "../controls/types";
import { useI18n } from "../i18n";
import { useSession } from "../session";

/** What people switch most, in this order. Home shows the first four the pair has. */
const TILE_ORDER = [
  "popup",
  "conversation",
  "inEar",
  "game",
  "spatial",
  "siri",
  "personalVolume",
  "loudSound",
  "wind",
];
const TILE_COUNT = 4;

/** The on/off side of a setting; null when it has none, or nobody can tell which side it is on. */
function switchOf(item: ControlItem) {
  const control = item.tile ?? (item.control.kind === "switch" ? item.control : null);
  return item.writeOnly && control?.checked === null ? null : control;
}

export function tileItems(items: ControlItem[]): ControlItem[] {
  return TILE_ORDER.flatMap((id) => items.find((i) => i.id === id && switchOf(i)) ?? []).slice(0, TILE_COUNT);
}

function SettingTile({ item }: { item: ControlItem }) {
  const { t } = useI18n();
  const { pending, setTab } = useSession();
  const mark = useMark(item.key);
  const title = t(item.titleKey);
  const control = switchOf(item)!;

  if (item.blocked) {
    const { state, open } = item.blocked;
    const Icon = item.icon;
    return (
      <button type="button" className="tile cursor-pointer text-start" onClick={() => setTab(open)}>
        <span className="tile-icon">
          <Icon size={17} />
        </span>
        <ChevronRight size={17} aria-hidden className="justify-self-end text-ink-3 rtl:rotate-180" />
        <span className="col-span-2 min-w-0 self-end">
          <span className="block text-[14px] leading-tight font-medium text-ink">{title}</span>
          <span className="mt-0.5 block text-[12.5px] text-warn">{state}</span>
        </span>
      </button>
    );
  }
  const { checked } = control;
  const state =
    checked === null
      ? t("common.notReported")
      : mark === "sent"
        ? t("home.tile.notConfirmed")
        : item.tile
          ? (item.value ?? "")
          : t(checked ? "controls2.on" : "common.off");
  return (
    <Tile
      icon={item.icon}
      title={title}
      state={state}
      checked={checked ?? false}
      pending={Boolean(pending[item.key])}
      disabled={item.disabled}
      onChange={checked === null ? undefined : control.set}
    />
  );
}

/** The daily switches. Each one is the same setting as its row in Controls. */
export function Tiles({ items }: { items: ControlItem[] }) {
  const { t } = useI18n();
  const tiles = tileItems(items);
  if (!tiles.length) return null;
  return (
    <section aria-label={t("home.tiles")} className="home-tiles rise grid grid-cols-2 gap-3 md:grid-cols-4 lg:gap-5">
      {tiles.map((item) => (
        <SettingTile key={item.id} item={item} />
      ))}
    </section>
  );
}
