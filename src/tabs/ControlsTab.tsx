import { useEffect, useMemo, useRef, useState } from "react";
import { CircleHelp, RefreshCw, Search, X } from "lucide-react";
import { Button, ListCard, ListRow, Subpage } from "../components/ui";
import { ControlRow, controlRowId } from "../controls/ControlRow";
import { intoCards } from "../controls/cards";
import { controlsIn, useKeepFocus } from "../controls/keepFocus";
import { searchControls } from "../controls/search";
import { CONTROL_GROUPS, isUnread, type ControlGroup, type ControlItem } from "../controls/types";
import { useControlItems, useReadAgain } from "../controls/useControlItems";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { useMediaQuery } from "../useMediaQuery";
import { cx } from "../util";

/** From here on the list of pages stays next to the page. */
const WIDE_QUERY = "(min-width: 1024px)";
const FOUND_MS = 1200;

/** Lights the setting up that search opened, brings it into view and puts the focus on it. */
function useFoundRow() {
  const [found, setFound] = useState<string | null>(null);
  useEffect(() => {
    if (!found) return;
    // Opening a page scrolls to its top two frames later; this has to come after that.
    let frame = 0;
    const next = (n: number) => {
      frame = requestAnimationFrame(() => {
        if (n > 0) return next(n - 1);
        const row = document.getElementById(controlRowId(found));
        row?.scrollIntoView({ block: "center" });
        controlsIn(row)[0]?.focus({ preventScroll: true });
      });
    };
    next(3);
    const done = window.setTimeout(() => setFound(null), FOUND_MS + 200);
    return () => {
      cancelAnimationFrame(frame);
      window.clearTimeout(done);
    };
  }, [found]);
  return [found, setFound] as const;
}

const pageRowId = (id: string) => `controls-page-${id}`;

/** Back in the list the focus is on the page that was left, so the keyboard goes on from there. */
function useFocusOnReturn(open: string | undefined) {
  const left = useRef(open);
  useEffect(() => {
    if (!open && left.current) document.getElementById(pageRowId(left.current))?.focus({ preventScroll: true });
    left.current = open;
  }, [open]);
}

function SearchField({ query, onChange }: { query: string; onChange: (q: string) => void }) {
  const { t } = useI18n();
  const input = useRef<HTMLInputElement>(null);
  return (
    <div className="relative" role="search">
      <Search size={17} aria-hidden className="pointer-events-none absolute inset-y-0 start-3.5 my-auto text-ink-3" />
      <input
        ref={input}
        type="text"
        inputMode="search"
        enterKeyHint="search"
        autoComplete="off"
        spellCheck={false}
        className="input !h-11 !ps-10 !pe-11"
        placeholder={t("controls2.search")}
        aria-label={t("controls2.search")}
        value={query}
        onChange={(e) => onChange(e.target.value)}
        onKeyDown={(e) => {
          if (e.key !== "Escape" || !query) return;
          e.stopPropagation();
          onChange("");
        }}
      />
      {query && (
        <button
          type="button"
          className="icon-btn absolute inset-y-0 end-0.5 my-auto !size-10"
          aria-label={t("controls2.searchClear")}
          onClick={() => {
            onChange("");
            input.current?.focus();
          }}
        >
          <X size={16} />
        </button>
      )}
    </div>
  );
}

function Results({ items, onPick }: { items: ControlItem[]; onPick: (item: ControlItem) => void }) {
  const { t } = useI18n();
  if (!items.length) {
    return (
      <p role="status" className="px-1 py-3 text-[14px] leading-relaxed text-ink-3">
        {t("controls2.searchNone")}
      </p>
    );
  }
  return (
    <ListCard>
      {items.map((item) => (
        <ListRow
          key={item.id}
          icon={item.icon}
          title={t(item.titleKey)}
          sub={t(CONTROL_GROUPS.find((g) => g.id === item.group)!.titleKey)}
          value={item.value || undefined}
          onClick={() => onPick(item)}
        />
      ))}
    </ListCard>
  );
}

type Page = ControlGroup & { items: ControlItem[] };

/** The one setting of a page worth showing in the list. */
const PAGE_VALUE: Partial<Record<ControlGroup["id"], string>> = { noise: "noise", devices: "popup" };

function usePageValue(wide: boolean) {
  const { t } = useI18n();
  return (page: Page): string | undefined => {
    // The list next to the page is too narrow for a long name and the popup.
    if (wide && page.id !== "noise") return undefined;
    const item = page.items.find((i) => i.id === PAGE_VALUE[page.id]);
    if (item?.control.kind === "note") return undefined;
    if (item?.id === "popup" && item.control.kind === "switch" && item.control.checked !== null) {
      return t(item.control.checked ? "controls2.popup.on" : "controls2.popup.off");
    }
    return item?.value ?? undefined;
  };
}

/** What stays and what does not, said once per page. Only where it is known. */
function KeepsLine() {
  const { session } = useSession();
  const { t } = useI18n();
  const key =
    session?.chipset === "yfy" ? "controls2.keeps.saved" : session?.chipset === "bluetrum" ? "controls2.keeps.temporary" : null;
  return key && <p className="px-1 text-[13px] leading-snug text-ink-3">{t(key)}</p>;
}

function UnreadNotice() {
  const { t } = useI18n();
  const { reading, readAgain } = useReadAgain();
  return (
    <div className="notice notice-info flex-wrap items-center" role="status">
      <CircleHelp size={17} className="flex-none" />
      <span className="min-w-0 flex-1 basis-48">{t("controls2.unread")}</span>
      <Button size="sm" icon={RefreshCw} loading={reading} onClick={readAgain}>
        {t("controls2.readAgain")}
      </Button>
    </div>
  );
}

function PageBody({ page, found }: { page: Page; found: string | null }) {
  return (
    <>
      {page.items.some(isUnread) && <UnreadNotice />}
      {intoCards(page.items).map((card) => (
        <ListCard key={card[0].id}>
          {card.map((item) => (
            <ControlRow key={item.id} item={item} found={found === item.id} />
          ))}
        </ListCard>
      ))}
      <KeepsLine />
    </>
  );
}

/** Everything the connected earbuds can be set to, one page per subject. */
export function ControlsTab() {
  const { session, section, setTab, goUp } = useSession();
  const { t, locale } = useI18n();
  const items = useControlItems();
  const wide = useMediaQuery(WIDE_QUERY);
  const [query, setQuery] = useState("");
  const [found, setFound] = useFoundRow();
  const pageValue = usePageValue(wide);
  useKeepFocus(".subpage");

  const pages = useMemo<Page[]>(
    () =>
      CONTROL_GROUPS.map((g) => ({ ...g, items: items.filter((i) => i.group === g.id) })).filter(
        (g) => g.items.length > 0,
      ),
    [items],
  );
  const open = pages.find((p) => p.id === section) ?? (wide ? pages[0] : undefined);
  useFocusOnReturn(open?.id);
  if (!session) return null;

  const results = query.trim() ? searchControls(items, query, locale) : null;
  const pick = (item: ControlItem) => {
    setQuery("");
    setTab("controls", item.group);
    setFound(item.id);
  };
  const subtitle = (page: Page) =>
    page.items
      .filter((i) => !i.minor)
      .slice(0, 2)
      .map((i) => t(i.titleKey))
      .join(" · ");

  if (!wide) {
    if (open) {
      return (
        <Subpage title={t(open.titleKey)} intro={open.introKey && t(open.introKey)} onBack={goUp} backLabel={t("tabs.controls")}>
          <PageBody page={open} found={found} />
        </Subpage>
      );
    }
    const main = pages.filter((p) => p.id !== "expert");
    const expert = pages.filter((p) => p.id === "expert");
    return (
      <div className="grid grid-cols-1 gap-3 sm:gap-5">
        <h1 className="text-[20px] leading-tight font-semibold tracking-[-0.025em]">{t("tabs.controls")}</h1>
        <SearchField query={query} onChange={setQuery} />
        {results ? (
          <Results items={results} onPick={pick} />
        ) : (
          [main, expert]
            .filter((list) => list.length > 0)
            .map((list) => (
              <ListCard key={list[0].id}>
                {list.map((p) => (
                  <ListRow
                    key={p.id}
                    id={pageRowId(p.id)}
                    icon={p.icon}
                    title={t(p.titleKey)}
                    sub={subtitle(p)}
                    value={pageValue(p)}
                    onClick={() => setTab("controls", p.id)}
                  />
                ))}
              </ListCard>
            ))
        )}
      </div>
    );
  }

  return (
    <div className="grid grid-cols-[270px_minmax(0,720px)] items-start gap-8">
      <div className="sticky top-[88px] grid grid-cols-1 gap-3">
        <SearchField query={query} onChange={setQuery} />
        {results ? (
          <Results items={results} onPick={pick} />
        ) : (
          <nav aria-label={t("tabs.controls")} className="grid gap-1">
            {pages.map((p) => {
              const Icon = p.icon;
              const current = p.id === open?.id;
              return (
                <button
                  key={p.id}
                  type="button"
                  aria-current={current ? "page" : undefined}
                  className="side-link"
                  onClick={() => setTab("controls", p.id)}
                >
                  <Icon size={17} className={cx("flex-none", current && "text-coral")} />
                  <span className="min-w-0 flex-1">{t(p.titleKey)}</span>
                  <span className="flex-none text-[13px] text-ink-3">{pageValue(p)}</span>
                </button>
              );
            })}
          </nav>
        )}
      </div>
      {open && (
        <Subpage title={t(open.titleKey)} intro={open.introKey && t(open.introKey)}>
          <PageBody page={open} found={found} />
        </Subpage>
      )}
    </div>
  );
}
