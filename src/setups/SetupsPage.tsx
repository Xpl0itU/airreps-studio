import { useState, type FormEvent, type ReactNode } from "react";
import { BookmarkPlus, CircleCheck, Ellipsis, Link2, PencilLine, Share2, Trash2 } from "lucide-react";
import { DeletedRow } from "../components/DeletedRow";
import { Button, ListCard, ListRow, Menu, Modal } from "../components/ui";
import { useI18n } from "../i18n";
import { textOf } from "../lib/say";
import { useSession } from "../session";
import { NameDialog } from "../sound/dialogs";
import { refusedToast } from "../sound/refused";
import { shareLink } from "../sound/share";
import { decodeSetup, encodeSetup } from "./code";
import { keepSetup, MAX_MY_SETUPS, mySetups, removeSetup, renameSetup, type MySetup } from "./library";
import { setupLink } from "./link";
import { readyFor, readyValues } from "./ready";
import { idsOf, valuesOf, type Setting, type Values } from "./settings";
import { openSetup } from "./state";
import { UndoRow } from "./UndoRow";
import { useAsking, useEarbuds, usePlanner, useSettings } from "./useSetups";

function Heading({ children, help }: { children: ReactNode; help?: string }) {
  return (
    <div className="mt-3 px-1">
      <h2 className="text-[16px] font-semibold tracking-[-0.01em]">{children}</h2>
      {help && <p className="mt-0.5 text-[13px] leading-snug text-ink-3">{help}</p>}
    </div>
  );
}

function AlreadySet() {
  const { t } = useI18n();
  return <span className="flex-none text-[13px] text-ok">{t("setups.alreadySet")}</span>;
}

function MyRow({ setup, isSet, onRename, onDelete }: { setup: MySetup; isSet: boolean; onRename: () => void; onDelete: () => void }) {
  const { t } = useI18n();
  const { toast } = useSession();
  const { id, name, values } = setup;
  const share = () =>
    shareLink({ title: name, text: t("setups.shareText", { name }), url: setupLink(encodeSetup(setup)) }, t, toast);
  return (
    <li className="list-row list-row-plain !gap-1 !py-0 !pe-1.5">
      <button
        type="button"
        className="flex min-h-[66px] min-w-0 flex-1 cursor-pointer items-center gap-3 py-3 text-start"
        onClick={() => openSetup({ kind: "mine", id })}
      >
        <span className="min-w-0 flex-1">
          <span className="block text-[15px] leading-tight font-medium wrap-anywhere">{name}</span>
          <span className="mt-1 block text-[13px] text-ink-3">{t("setups.count", { count: idsOf(values).length })}</span>
        </span>
        {isSet && <AlreadySet />}
      </button>
      <Menu
        label={t("sound.moreFor", { name })}
        trigger={<Ellipsis size={18} />}
        triggerClassName="icon-btn !size-11"
        items={[
          { icon: PencilLine, label: t("sound.rename"), onSelect: onRename },
          { icon: Share2, label: t("sound.shareLink"), onSelect: () => void share() },
          { icon: Trash2, label: t("sound.delete"), onSelect: onDelete },
        ]}
      />
    </li>
  );
}

/** For a link that can't be opened by itself, such as in the Bluefy app. */
function OpenLink({ onClose }: { onClose: () => void }) {
  const { t } = useI18n();
  const [text, setText] = useState("");
  const [error, setError] = useState<unknown>(null);
  const show = (e: FormEvent) => {
    e.preventDefault();
    try {
      decodeSetup(text);
    } catch (why) {
      setError(why);
      return;
    }
    onClose();
    openSetup({ kind: "link", text });
  };
  return (
    <Modal open onClose={onClose} title={t("setups.openLink")} width={440}>
      <form onSubmit={show}>
        <p className="text-[14px] leading-relaxed text-ink-2">{t("setups.openLinkHelp")}</p>
        <label className="mt-4 block text-[13px] text-ink-2">
          {t("setups.openLinkLabel")}
          <input
            type="text"
            inputMode="url"
            autoComplete="off"
            spellCheck={false}
            className="input mt-2 !h-11"
            value={text}
            onChange={(e) => {
              setText(e.target.value);
              setError(null);
            }}
          />
        </label>
        {error !== null && (
          <p role="alert" className="mt-2 text-[13px] leading-snug text-bad">
            {textOf(t, error)}
          </p>
        )}
        <Button type="submit" variant="primary" className="mt-4 !h-11 w-full" disabled={!text.trim()}>
          {t("setups.openLinkOpen")}
        </Button>
      </form>
    </Modal>
  );
}

/** The page "Setups" of Controls. */
export function SetupsPage() {
  const settings = useSettings();
  return settings && <Setups settings={settings} />;
}

function Setups({ settings }: { settings: Setting[] }) {
  const { t } = useI18n();
  const { toast } = useSession();
  const earbuds = useEarbuds();
  // Without what the earbuds only tell when asked, a setup would never count as set.
  useAsking(true);
  const plan = usePlanner(settings);
  const isSet = (values: Values) => {
    const { changes, same, leftOut } = plan(values);
    return same.length > 0 && !changes.length && !leftOut.length;
  };
  const ready = readyFor(settings);
  const mine = mySetups.use();
  const full = mine.length >= MAX_MY_SETUPS;
  const [linking, setLinking] = useState(false);
  const [naming, setNaming] = useState<MySetup | "new" | null>(null);
  const renamed = naming === "new" ? null : naming;
  const [removed, setRemoved] = useState<{ id: string; at: number; name: string; restore: () => boolean } | null>(null);
  const [saved, setSaved] = useState<string | null>(null);

  const refused = () => toast(refusedToast(t));
  const save = async (name: string) => {
    const now = await earbuds?.read();
    if (!now) return;
    const values = valuesOf(now);
    if (!idsOf(values).length) return toast({ tone: "warning", title: t("setups.notSaved"), body: t("setups.notSavedBody") });
    const { name: saved = null, problem } = keepSetup({ name: name || t("setups.defaultName"), values });
    setSaved(saved);
    if (problem === "refused") refused();
  };
  const remove = ({ id, name }: MySetup, at: number) => {
    setSaved(null);
    const restore = removeSetup(id);
    if (restore) setRemoved({ id, at, name, restore });
    else refused();
  };

  const rows = mine.map((s, at) => (
    <MyRow
      key={s.id}
      setup={s}
      isSet={isSet(s.values)}
      onRename={() => setNaming(s)}
      onDelete={() => remove(s, at)}
    />
  ));
  // Its place can be taken by now: what makes room for the new one is not to come back.
  if (removed && !full) {
    const undo = () => {
      if (removed.restore()) setRemoved(null);
      else refused();
    };
    rows.splice(removed.at, 0, <DeletedRow key={removed.id} className="list-row list-row-plain" name={removed.name} onUndo={undo} />);
  }

  return (
    <>
      <UndoRow settings={settings} />
      {ready.length > 0 && (
        <ListCard>
          {ready.map((r) => (
            <ListRow
              key={r.id}
              icon={r.icon}
              title={t(r.titleKey)}
              sub={t(r.aboutKey)}
              value={isSet(readyValues(r, settings)) && <AlreadySet />}
              onClick={() => openSetup({ kind: "ready", id: r.id })}
            />
          ))}
        </ListCard>
      )}

      <Heading help={t(mine.length ? "setups.mineHelp" : "setups.mineEmpty")}>{t("setups.mine")}</Heading>
      {rows.length > 0 && (
        // A menu hangs over the edge of its card.
        <ListCard className="!overflow-visible">
          <ul>{rows}</ul>
        </ListCard>
      )}
      <div className="flex flex-wrap gap-2">
        <Button icon={BookmarkPlus} className="btn-wrap !min-h-11 grow sm:grow-0" disabled={full} onClick={() => setNaming("new")}>
          {t("setups.save")}
        </Button>
        <Button icon={Link2} className="btn-wrap !min-h-11 grow sm:grow-0" onClick={() => setLinking(true)}>
          {t("setups.openLink")}
        </Button>
      </div>
      {/* Not in a message at the lower edge: that would cover the new row and its menu. */}
      <p role="status" className="flex items-center gap-2 px-1 text-[13.5px] text-ink-2 empty:hidden">
        {saved && (
          <>
            <CircleCheck size={16} aria-hidden className="flex-none text-ok" />
            <span className="min-w-0 wrap-anywhere">{t("setups.saved", { name: saved })}</span>
          </>
        )}
      </p>
      {full && <p className="px-1 text-[13px] leading-snug text-ink-3">{t("setups.full", { max: MAX_MY_SETUPS })}</p>}
      <p className="mt-1 px-1 text-[13px] leading-relaxed text-ink-3">{t("setups.scope")}</p>

      {linking && <OpenLink onClose={() => setLinking(false)} />}
      <NameDialog
        open={naming !== null}
        title={t("setups.nameTitle")}
        save={renamed ? undefined : t("setups.saveSetup")}
        name={renamed?.name ?? t("setups.defaultName")}
        onClose={() => setNaming(null)}
        onDone={(name) => {
          if (!renamed) void save(name);
          else if (!renameSetup(renamed.id, name)) refused();
        }}
      />
    </>
  );
}
