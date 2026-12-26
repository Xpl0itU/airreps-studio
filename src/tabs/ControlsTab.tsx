import { useEffect, useMemo, useRef, useState } from "react";
import { CircleHelp, RefreshCw, Search, X } from "lucide-react";
import { Button, ListCard, ListRow, Subpage } from "../components/ui";
import { ControlRow, controlRowId } from "../controls/ControlRow";
import { intoCards } from "../controls/cards";
import { controlsIn, useKeepFocus } from "../controls/keepFocus";
import { OTHER_SECTIONS, missingFeatures, searchControls } from "../controls/search";
import { settingToShow, showSetting } from "../controls/shown";
import { CONTROL_GROUPS, isUnread, type ControlGroup, type ControlItem } from "../controls/types";
import { useControlItems, useReadAgain } from "../controls/useControlItems";
import { canChime } from "../home/FindEarbuds";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { SETUPS_PAGE } from "../setups/entry";
import { SetupsPage } from "../setups/SetupsPage";
import { useHasSetups, useReadySetups } from "../setups/useSetups";
import { useMediaQuery } from "../useMediaQuery";
import { cx } from "../util";

/** From here on the list of pages stays next to the page. */
const WIDE_QUERY = "(min-width: 1024px)";
/** By then the settings that are read when their page opens have arrived. */
const SETTLED_MS = 3000;
const TAKES_OVER = ["pointerdown", "wheel", "keydown"] as const;

/**
 * Lights the setting up that search or another section opened, brings it into view and puts the
 * focus on it. The page may still grow above it, so this is repeated until nothing changes or
 * somebody takes over.
 */
function useFoundRow() {
  const [found, setFound] = useState(settingToShow);
  useEffect(() => {
    if (!found) return;
    showSetting(null);
    const land = () => {
      const row = document.getElementById(controlRowId(found));
      row?.scrollIntoView({ block: "center" });
      if (!row?.contains(document.activeElement)) controlsIn(row)[0]?.focus({ preventScroll: true });
    };
    const page = new MutationObserver(land);
    // Opening a page scrolls to its top two frames later; this has to come after that.
    let frame = 0;
    const next = (n: number) => {
      frame = requestAnimationFrame(() => {
        if (n > 0) return next(n - 1);
        land();
        const subpage = document.querySelector(".subpage");
        if (subpage) page.observe(subpage, { childList: true, subtree: true });
      });
    };
    next(3);
    const stop = () => page.disconnect();
    TAKES_OVER.forEach((e) => window.addEventListener(e, stop, { passive: true }));
    const settled = window.setTimeout(() => setFound(null), SETTLED_MS);
    return () => {
      cancelAnimationFrame(frame);
      stop();
      TAKES_OVER.forEach((e) => window.removeEventListener(e, stop));
      window.clearTimeout(settled);
    };
  }, [found]);
  return [found, setFound] as const;
}

const pageRowId = (id: string) => `controls-page-${id}`;

/**
 * Back in the list the focus is on the row that was pressed, so the keyboard goes on from there:
 * the page that was left, or the search result, whose id goes into the ref.
 */
function useFocusOnReturn(open: string | undefined) {
  const left = useRef(open);
  const result = useRef("");
  useEffect(() => {
    if (!open && left.current) {
      const row = document.getElementById(result.current) ?? document.getElementById(pageRowId(left.current));
      row?.focus({ preventScroll: true });
    }
    left.current = open;
  }, [open]);
  return result;
}

/** Long enough that nobody hears the results of half a word. */
const TELL_AFTER_MS = 700;

function SearchField({
  query,
  count,
  onChange,
}: {
  query: string;
  /** How much was found. Null without a search. */
  count: number | null;
  onChange: (q: string) => void;
}) {
  const { t } = useI18n();
  const input = useRef<HTMLInputElement>(null);
  const outcome = count === null ? "" : count ? t("controls2.searchCount", { n: count }) : t("controls2.searchNone");
  const [told, setTold] = useState(outcome);
  useEffect(() => {
    const timer = window.setTimeout(() => setTold(outcome), TELL_AFTER_MS);
    return () => window.clearTimeout(timer);
  }, [query, outcome]);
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
      <p role="status" className="sr-only">
        {told}
      </p>
    </div>
  );
}

/** Setups are a page without settings of its own. */
type Page = (ControlGroup | typeof SETUPS_PAGE) & { items: ControlItem[] };
type Found = Page | (typeof OTHER_SECTIONS)[number] | ControlItem | ReturnType<typeof missingFeatures>[number];

/** A page and a setting on it may have the same id. */
const resultId = (found: Found) => `controls-found-${"items" in found ? "page-" : ""}${found.id}`;

/** The first settings or setups of a page, by name. */
function usePageSummary() {
  const { t } = useI18n();
  const setups = useReadySetups();
  return (page: Page) => {
    const names = page.id === SETUPS_PAGE.id ? setups.slice(0, 3) : page.items.filter((i) => !i.minor).slice(0, 2);
    return names.map((i) => t(i.titleKey)).join(" · ");
  };
}

function Results({ found, onPick }: { found: Found[]; onPick: (found: Found) => void }) {
  const { t } = useI18n();
  const summary = usePageSummary();
  if (!found.length) {
    return <p className="px-1 py-3 text-[14px] leading-relaxed text-ink-3">{t("controls2.searchNone")}</p>;
  }
  const sub = (f: Found) =>
    "items" in f ? summary(f) : "group" in f ? t(CONTROL_GROUPS.find((g) => g.id === f.group)!.titleKey) : t(f.subKey);
  return (
    <ListCard>
      {found.map((f) => (
        <ListRow
          key={resultId(f)}
          id={resultId(f)}
          icon={f.icon}
          title={t(f.titleKey)}
          sub={sub(f)}
          value={("value" in f && f.value) || undefined}
          onClick={() => onPick(f)}
        />
      ))}
    </ListCard>
  );
}

/** The one setting of a page worth showing in the list. */
const PAGE_VALUE: Partial<Record<Page["id"], string>> = { noise: "noise", devices: "popup" };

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

/**
 * What stays and what does not, said once per page. Only where it is known, and not next to a
 * setting that this firmware forgets.
 */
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
  if (page.id === SETUPS_PAGE.id) return <SetupsPage />;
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
      {!page.items.some((i) => i.blocked) && <KeepsLine />}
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
  const summary = usePageSummary();
  useKeepFocus(".subpage");

  // The open page stays when its last setup is deleted: it has the way back.
  const hasSetups = useHasSetups() || section === SETUPS_PAGE.id;
  const pages = useMemo<Page[]>(
    () => [
      ...(hasSetups ? [{ ...SETUPS_PAGE, items: [] }] : []),
      ...CONTROL_GROUPS.map((g) => ({ ...g, items: items.filter((i) => i.group === g.id) })).filter(
        (g) => g.items.length > 0,
      ),
    ],
    [items, hasSetups],
  );
  const open = pages.find((p) => p.id === section) ?? (wide ? pages.find((p) => p.items.length > 0) : undefined);
  const pressed = useFocusOnReturn(open?.id);
  if (!session) return null;

  // Whole pages before the single settings that match just as well.
  const elsewhere = OTHER_SECTIONS.filter((s) => s.id !== "home" || canChime(session));
  const results = query.trim()
    ? searchControls<Found>([...pages, ...elsewhere, ...items, ...missingFeatures(session)], query, locale)
    : null;
  const pick = (picked: Found) => {
    pressed.current = resultId(picked);
    if ("items" in picked) setTab("controls", picked.id);
    else if ("group" in picked) {
      setTab("controls", picked.group);
      setFound(picked.id);
    } else if ("missing" in picked) setTab("identity", "supports");
    else setTab(picked.id);
  };

  if (!wide) {
    if (open) {
      return (
        <Subpage
          title={t(open.titleKey)}
          intro={open.introKey && t(open.introKey)}
          onBack={goUp}
          // Setups are opened from Home as well.
          backLabel={open.id === SETUPS_PAGE.id ? t("common.back") : t("tabs.controls")}
        >
          <PageBody page={open} found={found} />
        </Subpage>
      );
    }
    // Setups and expert settings have a card of their own, before and after the rest.
    const cards = [
      pages.filter((p) => p.id === "setups"),
      pages.filter((p) => p.id !== "setups" && p.id !== "expert"),
      pages.filter((p) => p.id === "expert"),
    ];
    return (
      <div className="grid grid-cols-1 gap-3 sm:gap-5">
        <h1 className="text-[20px] leading-tight font-semibold tracking-[-0.025em]">{t("tabs.controls")}</h1>
        <SearchField query={query} count={results?.length ?? null} onChange={setQuery} />
        {results ? (
          <Results found={results} onPick={pick} />
        ) : (
          cards
            .filter((list) => list.length > 0)
            .map((list) => (
              <ListCard key={list[0].id}>
                {list.map((p) => (
                  <ListRow
                    key={p.id}
                    id={pageRowId(p.id)}
                    icon={p.icon}
                    title={t(p.titleKey)}
                    sub={summary(p)}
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
        <SearchField query={query} count={results?.length ?? null} onChange={setQuery} />
        {results ? (
          <Results found={results} onPick={pick} />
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
