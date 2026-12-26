import { useId, useState, type ReactNode } from "react";
import { Bluetooth, BookmarkPlus, CircleCheck, Copy } from "lucide-react";
import { Button, Spinner } from "../components/ui";
import { ConnectHere } from "../connect/ConnectHere";
import { focusConnect } from "../connect/focusConnect";
import { needsStartPage } from "../connect/mainRoute";
import { useMainRoute } from "../connect/useMainRoute";
import { useReconnectLine } from "../connect/useReconnectLine";
import { useI18n } from "../i18n";
import { textOf } from "../lib/say";
import { useSession } from "../session";
import { refusedToast } from "../sound/refused";
import { copyLink } from "../sound/share";
import { sentences } from "../util";
import { ChangeText } from "./ChangeText";
import { encodeSetup, type NamedValues } from "./code";
import { keepSetup, MAX_MY_SETUPS, mySetups } from "./library";
import { holdLink, setupLink } from "./link";
import { chosen, type Change, type LeftOut } from "./plan";
import { readyById } from "./ready";
import { apply } from "./run";
import { idsOf, kindOf, valuesOf, type Setting, type SettingId } from "./settings";
import { SheetFooter } from "./SheetFooter";
import { closeSetup, waiting, type Source } from "./state";
import { useEarbuds, usePlanner, type Setup } from "./useSetups";

function Part({ title, help, children }: { title: string; help?: string; children: ReactNode }) {
  const id = useId();
  return (
    <section aria-labelledby={id} className="mt-5">
      <h3 id={id} className="text-[15px] font-semibold">
        {title}
      </h3>
      {help && <p className="mt-1 text-[13px] leading-snug text-ink-3">{help}</p>}
      <ul className="mt-1 divide-y divide-line">{children}</ul>
    </section>
  );
}

/** Keeps a shared setup without applying it. */
function KeepButton({ setup }: { setup: NamedValues }) {
  const { t } = useI18n();
  const { toast } = useSession();
  const [kept, setKept] = useState<string | null>(null);
  if (kept) {
    return (
      <p role="status" className="flex min-h-11 items-center gap-2 text-[13.5px] text-ink-2">
        <CircleCheck size={16} aria-hidden className="flex-none text-ok" />
        <span className="min-w-0 wrap-anywhere">{t("setups.kept", { name: kept })}</span>
      </p>
    );
  }
  const keep = () => {
    const { name, problem } = keepSetup({ ...setup, shared: true });
    if (name) {
      setKept(name);
      holdLink(null);
    } else toast(problem === "full" ? { tone: "warning", title: t("setups.full", { max: MAX_MY_SETUPS }) } : refusedToast(t));
  };
  return (
    <Button icon={BookmarkPlus} className="btn-wrap !min-h-11 w-full" onClick={keep}>
      {t("setups.keep")}
    </Button>
  );
}

/** A link that is cut off, or from a version that knows more. */
export function BrokenSetup({ error }: { error: unknown }) {
  const { t } = useI18n();
  return (
    <div className="flex min-h-full flex-col">
      <p role="alert" className="mb-5 text-[14px] leading-relaxed text-ink-2">
        {textOf(t, error)}
      </p>
      <SheetFooter>
        <Button className="!h-12 w-full" onClick={closeSetup}>
          {t("common.close")}
        </Button>
      </SheetFooter>
    </div>
  );
}

/**
 * Connects in the sheet, and the preview takes its place. What has to be asked or explained first is
 * on the start page: the sheet makes room for it and comes back once earbuds are connected.
 */
function ConnectForSetup({ source, name }: { source: Source; name: string }) {
  const { t } = useI18n();
  const { connecting, connectFailure, connectVia, setTab } = useSession();
  const { route } = useMainRoute();
  const makeRoom = () => {
    waiting.set({ source, name });
    closeSetup();
    focusConnect();
  };
  if (needsStartPage(route) && connecting === null) {
    return (
      <Button
        variant="primary"
        icon={Bluetooth}
        className="btn-wrap !min-h-12"
        onClick={() => {
          makeRoom();
          void connectVia(route);
        }}
      >
        {t("connect.connectEarbuds")}
      </Button>
    );
  }
  return (
    <>
      {connectFailure && connecting === null && (
        <div role="alert" className="notice notice-info flex-wrap items-center">
          <span className="min-w-0 basis-40 grow">
            {t(connectFailure.reason === "picker-dismissed" ? "connect2.noPickTitle" : "connect.couldntConnect")}
          </span>
          <Button
            className="!h-10"
            onClick={() => {
              makeRoom();
              setTab("home");
            }}
          >
            {t("guide.whatToTry")}
          </Button>
        </div>
      )}
      <ConnectHere className="btn-wrap !min-h-12" />
    </>
  );
}

/** Without earbuds nobody can say what would change, only what the setup is about. */
export function OfflineSetup({ setup, source }: { setup: Setup; source: Source }) {
  const { t } = useI18n();
  const { toast } = useSession();
  const { route } = useMainRoute();
  const reconnectLine = useReconnectLine();
  const { name, values } = setup;
  // Where nothing can be connected, the link has to go to a place that can.
  const elsewhere = { "get-bluefy": "sound.incomingIphone", none: "setups.otherBrowser" } as const;
  const why = values && (route === "get-bluefy" || route === "none") ? elsewhere[route] : null;
  return (
    <div className="flex min-h-full flex-col">
      <p className="text-[14px] leading-relaxed text-ink-2">{setup.about}</p>
      <p className="mt-2 text-[14px] leading-relaxed text-ink-2">{t(why ?? "setups.sharedOffline")}</p>
      {reconnectLine && (
        <p role="status" className="mt-2 text-[14px] leading-relaxed text-ink-2">
          {reconnectLine}
        </p>
      )}
      {values && (
        <Part title={t("setups.sets")}>
          {idsOf(values).map((id) => (
            <li key={id} className="py-2.5 text-[14px] leading-snug">
              {t(kindOf(id).titleKey)}
            </li>
          ))}
        </Part>
      )}
      <div className="h-5" />
      <SheetFooter>
        <div className="grid gap-2">
          {why && values ? (
            <Button
              variant="primary"
              icon={Copy}
              className="btn-wrap !min-h-12"
              onClick={() => void copyLink(setupLink(encodeSetup({ name, values })), t, toast)}
            >
              {t("common.copyLink")}
            </Button>
          ) : (
            <ConnectForSetup source={source} name={name} />
          )}
          {source.kind === "link" && values && <KeepButton setup={{ name, values }} />}
        </div>
      </SheetFooter>
    </div>
  );
}

export function AskingEarbuds() {
  const { t } = useI18n();
  return (
    <p role="status" className="flex min-h-24 items-center justify-center gap-2.5 text-[14px] text-ink-3">
      <Spinner /> {t("common.reading")}
    </p>
  );
}

function ChangeRow({
  change,
  why,
  on,
  locked,
  onToggle,
}: {
  change: Change;
  why: string | null;
  on: boolean;
  /** Does nothing, because the switch it needs is not ticked. */
  locked: boolean;
  onToggle: () => void;
}) {
  const { t } = useI18n();
  return (
    <li>
      <label className="flex min-h-14 cursor-pointer items-start gap-3 py-3 has-disabled:cursor-default has-disabled:opacity-50">
        <input
          type="checkbox"
          className="mt-px size-[18px] flex-none accent-coral"
          checked={on && !locked}
          disabled={locked}
          onChange={onToggle}
        />
        <span className="min-w-0 flex-1">
          <span className="block text-[14.5px] leading-tight font-medium">{change.title}</span>
          <ChangeText lines={change.lines} scale={change.scale} />
          {change.again && <span className="mt-1 block text-[13px] leading-snug text-warn">{t("setups.step.sent")}</span>}
          {why && <span className="mt-1 block text-[13px] leading-snug text-ink-3">{why}</span>}
          {!change.from && <span className="mt-1 block text-[13px] leading-snug text-warn">{t("setups.noUndo")}</span>}
        </span>
      </label>
    </li>
  );
}

/** What is not changed, by the reason for it: a setup from another model has many with the same one. */
function LeftOutPart({ leftOut }: { leftOut: LeftOut[] }) {
  const { t } = useI18n();
  const reasons = [...new Set(leftOut.map((l) => l.why))];
  return (
    <Part title={t("setups.leftOut")}>
      {reasons.map((why) => (
        <li key={why} className="py-2.5">
          <span className="block text-[14px] leading-snug text-ink-2">
            {leftOut.filter((l) => l.why === why).map((l) => l.title).join("\u00a0· ")}
          </span>
          <span className="mt-0.5 block text-[13px] leading-snug text-ink-3">{why}</span>
        </li>
      ))}
    </Part>
  );
}

/** What a setup would change on this pair. Writes nothing until Apply is pressed. */
export function SetupPreview({ setup, source, settings }: { setup: Setup; source: Source; settings: Setting[] }) {
  const { t } = useI18n();
  const earbuds = useEarbuds();
  const plan = usePlanner(settings);
  const mine = mySetups.use();
  const [off, setOff] = useState<ReadonlySet<SettingId>>(new Set());
  const [keeping, setKeeping] = useState(true);
  const [notKept, setNotKept] = useState(false);
  const { name, values } = setup;
  if (!values) return null;
  const { changes, same, leftOut } = plan(values);
  const picked = chosen(changes, off);
  // Only a value that is known can come back.
  const undoable = picked.some((c) => c.from && !c.again);
  const wishes = source.kind === "ready" ? readyById(source.id).wishes : [];
  const why = (id: SettingId) => {
    const wish = wishes.find((w) => w.id === id);
    return wish ? t(wish.whyKey) : null;
  };
  const toggle = (id: SettingId) => {
    const next = new Set(off);
    if (!next.delete(id)) next.add(id);
    setOff(next);
  };
  const rows = (leftBy: string | null) =>
    changes
      .filter((c) => c.leftBy === leftBy)
      .map((c) => (
        <ChangeRow
          key={c.id}
          change={c}
          why={why(c.id)}
          on={!off.has(c.id)}
          locked={c.needs !== null && off.has(c.needs)}
          onToggle={() => toggle(c.id)}
        />
      ));
  const own = rows(null);
  const earlier = [...new Set(changes.flatMap((c) => c.leftBy ?? []))];

  // Undo ends with the connection. Whoever never saved how the earbuds were set needs a way back after that.
  const usual = valuesOf(settings);
  const saved = mine.some((s) => !s.shared) || mine.length >= MAX_MY_SETUPS;
  const offerUsual = changes.length > 0 && source.kind !== "mine" && !saved && idsOf(usual).length > 0;
  const write = () => {
    if (!earbuds) return;
    const kept = offerUsual && keeping ? keepSetup({ name: t("setups.defaultName"), values: usual }) : null;
    // Going on without that way back is up to the owner.
    if (kept?.problem) return setNotKept(true);
    void apply(earbuds, name, picked, kept?.name);
  };
  return (
    <div className="flex min-h-full flex-col">
      {setup.about && <p className="text-[14px] leading-relaxed text-ink-2">{setup.about}</p>}
      {own.length > 0 && (
        <Part title={t("setups.changes")} help={t("setups.changesHelp")}>
          {own}
        </Part>
      )}
      {!changes.length && <p className="notice notice-ok mt-4">{t(same.length ? "setups.nothingToDo" : "setups.nothingHere")}</p>}
      {earlier.map((by) => (
        <Part key={by} title={t("setups.leftBy", { name: by })} help={t("setups.leftByHelp")}>
          {rows(by)}
        </Part>
      ))}
      {offerUsual && (
        <label className="well mt-4 flex cursor-pointer items-start gap-3 p-3.5">
          <input
            type="checkbox"
            className="mt-px size-[18px] flex-none accent-coral"
            checked={keeping}
            onChange={() => {
              setKeeping(!keeping);
              setNotKept(false);
            }}
          />
          <span className="min-w-0 flex-1">
            <span className="block text-[14.5px] leading-tight font-medium">{t("setups.usual")}</span>
            <span className="mt-1 block text-[13px] leading-snug text-ink-3">{t("setups.usualHelp", { name: t("setups.defaultName") })}</span>
          </span>
        </label>
      )}
      {same.length > 0 && (
        <Part title={t("setups.same")}>
          {same.map((s) => (
            <li key={s.id} className="flex items-baseline justify-between gap-4 py-2.5 text-[14px] leading-snug">
              <span className="min-w-0 text-ink-2">{s.title}</span>
              <span className="max-w-[55%] text-end text-[13px] text-ink-3">{s.text}</span>
            </li>
          ))}
        </Part>
      )}
      {leftOut.length > 0 && <LeftOutPart leftOut={leftOut} />}
      <div className="h-5" />
      <SheetFooter>
        {offerUsual && notKept && (
          <p role="alert" className="notice notice-warn mb-3">
            {t("setups.usualRefused", { option: t("setups.usual") })}
          </p>
        )}
        {changes.length > 0 && (
          <p className="mb-3 text-[13px] leading-snug text-ink-3">
            {sentences([t("setups.applyHint"), ...(undoable ? [t("setups.applyUndo")] : [])])}
          </p>
        )}
        <div className="grid gap-2">
          {changes.length > 0 ? (
            <Button variant="primary" className="!h-12" disabled={!picked.length} onClick={write}>
              {t("setups.apply")}
            </Button>
          ) : (
            <Button className="!h-12" onClick={closeSetup}>
              {t("common.close")}
            </Button>
          )}
          {source.kind === "link" && <KeepButton setup={{ name, values }} />}
        </div>
      </SheetFooter>
    </div>
  );
}
