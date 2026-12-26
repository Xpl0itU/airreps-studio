import { useId, type ReactNode } from "react";
import { Check } from "lucide-react";
import { useI18n } from "../i18n";
import { useSession } from "../session";
import { Segmented, SettingRow, Switch } from "../components/ui";
import { cx } from "../util";
import { useMark } from "./marks";
import { isUnread, type ControlItem } from "./types";
import { WrapSelect } from "./WrapSelect";

export const controlRowId = (id: string) => `control-${id}`;

/**
 * The short check after a change, right behind the last word of the title: it takes no room of its
 * own, so a long title keeps its one line. Read out by screen readers, because no toast says it.
 */
export function DoneMark({ markKey }: { markKey: string }) {
  const { t } = useI18n();
  const done = useMark(markKey) === "done";
  return (
    <span role="status" className="inline-flex h-4 w-0 items-center align-text-bottom">
      {done && (
        <>
          <Check size={15} strokeWidth={2.6} aria-hidden className="done-mark ms-2 flex-none text-ok" />
          <span className="sr-only">{t("controls2.mark.done")}</span>
        </>
      )}
    </span>
  );
}

/** Stays under a control whose last change nobody confirmed. */
export function SentNote({ markKey }: { markKey: string }) {
  const { t } = useI18n();
  if (useMark(markKey) !== "sent") return null;
  return (
    <p role="status" className="px-4 pb-3 text-[13px] leading-snug text-warn sm:px-[22px]">
      {t("controls2.mark.sent")}
    </p>
  );
}

/** One setting from the list, with whatever its kind needs. */
export function ControlRow({ item, found }: { item: ControlItem; found?: boolean }) {
  const { t } = useI18n();
  const { pending } = useSession();
  const { control } = item;
  const title = t(item.titleKey);
  const busy = Boolean(pending[item.key] || (item.busyWith && pending[item.busyWith]));
  const unread = isUnread(item);
  const disabled = item.disabled || unread;
  const notReported = <span className="flex-none text-[13px] text-ink-3">{t("common.notReported")}</span>;
  const buttons = control.kind === "choice" && !control.list;
  const stack = control.kind === "custom" || buttons;
  const helpId = useId();
  const describedBy = item.help ? helpId : undefined;

  let body: ReactNode = null;
  if (control.kind === "switch") {
    // Without knowing, "off" would be a guess: offer both and mark neither.
    body = unread ? (
      notReported
    ) : control.checked === null ? (
      <Segmented
        label={title}
        describedBy={describedBy}
        className="!w-[132px] flex-none"
        options={[
          { value: "off", label: t("common.off") },
          { value: "on", label: t("controls2.on") },
        ]}
        value={null}
        pending={busy}
        disabled={disabled}
        onChange={(v) => control.set(v === "on")}
      />
    ) : (
      <Switch
        label={title}
        checked={control.checked}
        pending={busy}
        disabled={disabled}
        onChange={control.set}
      />
    );
  } else if (control.kind === "choice" && control.list) {
    body = (
      <div className="w-[46%] max-w-[300px] flex-none">
        <WrapSelect
          label={title}
          describedBy={describedBy}
          options={control.options}
          value={control.value}
          placeholder={t("common.notReported")}
          pending={busy}
          disabled={disabled}
          onChange={control.set}
        />
      </div>
    );
  } else if (control.kind === "choice") {
    body = (
      <>
        <Segmented
          label={title}
          describedBy={describedBy}
          options={control.options}
          value={control.value}
          tall={control.tall}
          pending={busy}
          disabled={disabled}
          onChange={control.set}
        />
        {item.help && (
          <div id={helpId} className="text-[13px] leading-snug text-ink-3">
            {item.help}
          </div>
        )}
      </>
    );
  } else if (control.kind === "custom") {
    body = control.body;
  } else if (control.badge) {
    body = control.badge;
  }

  const wrapper = {
    id: controlRowId(item.id),
    className: cx("setting-item", found && "setting-found"),
    "data-control": item.id,
  };
  if (control.kind === "custom" && control.bare) return <div {...wrapper}>{body}</div>;

  return (
    <div {...wrapper}>
      <SettingRow
        title={
          <span className="min-w-0">
            {title}
            <DoneMark markKey={item.key} />
          </span>
        }
        badge={stack && unread && notReported}
        // Often about the option that is picked, so for buttons it comes after them.
        help={buttons ? undefined : item.help}
        helpId={helpId}
        tech={item.tech}
        stack={stack}
        group={item.card && control.kind === "custom"}
      >
        {body}
      </SettingRow>
      <SentNote markKey={item.key} />
      {item.below && <div className="px-4 pb-4 sm:px-[22px]">{item.below}</div>}
    </div>
  );
}
