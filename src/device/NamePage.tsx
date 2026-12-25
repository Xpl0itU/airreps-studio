import { useId, useState } from "react";
import { CircleCheck, TriangleAlert } from "lucide-react";
import { Button, Card } from "../components/ui";
import { useI18n } from "../i18n";
import { hex16, cx } from "../util";
import { YFY_NVKEY } from "../lib/yfy";
import { useSession, type Session } from "../session";
import { StoredValue } from "./facts";
import { useNameWriter } from "./identityWrites";

const NAME_MAX = 32;
// eslint-disable-next-line no-control-regex
const CONTROL_CHARS = /[\x00-\x1f\x7f]/;

const utf8Length = (s: string) => new TextEncoder().encode(s).length;

/** Which protocol field the name lives in, for people who asked to see it. */
const NAME_TECH: Record<Session["chipset"], string | null> = {
  yfy: `NVKEY ${hex16(YFY_NVKEY.BT_DEVICE_NAME)}`,
  huilian: "StarFun 0x64",
  hr: "AT+CA",
  bluetrum: null,
};

export function NamePage({
  session,
  stored,
  onStored,
}: {
  session: Session;
  stored: string | null;
  onStored: (name: string) => void;
}) {
  const { pending, fotaLock } = useSession();
  const { t } = useI18n();
  const inputId = useId();
  const write = useNameWriter(onStored);
  const [draft, setDraft] = useState<string | null>(null);
  const [savedName, setSavedName] = useState<string | null>(null);
  /** The name from before the first change on this page. The earbuds do not keep it. */
  const [oldName, setOldName] = useState<string | null>(null);

  // TigerBuilder and Huilian earbuds store UTF-8, so their limit counts bytes.
  const countsBytes = session.chipset !== "hr";
  const mismatch = session.chipset === "yfy" && session.info.nameMismatch === true;
  const otherCopy = mismatch && session.chipset === "yfy" ? session.info.bluetoothName : null;

  const name = (draft ?? stored ?? "").trim();
  const used = countsBytes ? utf8Length(name) : name.length;
  const hasControlChars = CONTROL_CHARS.test(name);
  const invalid = name.length === 0 || used > NAME_MAX || hasControlChars;
  const unchanged = name === stored;
  const blocked = invalid || (unchanged && !mismatch) || Boolean(pending.name) || fotaLock;

  const save = async () => {
    if (blocked) return;
    const before = stored;
    const ok = await write(session, name);
    setSavedName(ok ? name : null);
    if (ok) setOldName((old) => old ?? before);
    if (ok) setDraft(null);
  };

  return (
    <Card>
      <StoredValue
        label={t("identity.storedName")}
        value={stored}
        empty={t("identity.notSet")}
        tech={NAME_TECH[session.chipset]}
        copyLabel={t("device.name.title")}
      />
      {otherCopy && otherCopy !== stored && (
        <p className="mt-1.5 text-[13px] break-words text-ink-3">{t("identity.anotherCopyReads", { name: otherCopy })}</p>
      )}
      {mismatch && (
        <div className="notice notice-warn mt-4">
          <TriangleAlert size={17} className="mt-0.5 flex-none" />
          <span>{t("identity.nameMismatchNotice")}</span>
        </div>
      )}

      <form
        className="mt-6"
        onSubmit={(e) => {
          e.preventDefault();
          void save();
        }}
      >
        <div className="mb-2 flex items-center justify-between text-[13px]">
          <label htmlFor={inputId} className="font-medium text-ink-2">
            {t("identity.newName")}
          </label>
          <span className={cx("font-mono text-[12px] tabular", used > NAME_MAX ? "text-bad" : "text-ink-3")}>
            {used}/{NAME_MAX}
          </span>
        </div>
        <div className="flex flex-col gap-2.5 sm:flex-row">
          <input
            id={inputId}
            className="input"
            value={draft ?? stored ?? ""}
            autoComplete="off"
            aria-invalid={draft !== null && invalid}
            aria-describedby={`${inputId}-help`}
            onChange={(e) => {
              setDraft(e.target.value);
              setSavedName(null);
            }}
          />
          <Button type="submit" variant="primary" loading={pending.name} disabled={blocked}>
            {t(unchanged && mismatch ? "identity.reapply" : "identity.rename")}
          </Button>
        </div>
        <p id={`${inputId}-help`} className={cx("mt-2 text-[13px]", hasControlChars || used > NAME_MAX ? "text-bad" : "text-ink-3")}>
          {hasControlChars
            ? t("identity.nameControlErr")
            : used > NAME_MAX
              ? t(countsBytes ? "identity.nameTooLong" : "identity.nameTooLongChars", { used, max: NAME_MAX })
              : t(countsBytes ? "identity.nameHelpBytes" : "identity.nameHelpChars", { max: NAME_MAX })}
        </p>
      </form>

      {savedName !== null && !mismatch && (
        <div className="notice notice-ok mt-4" role="status">
          <CircleCheck size={17} className="mt-0.5 flex-none" />
          <div>
            {/* Huilian earbuds accept the name but have no way to read it back. */}
            <div className="font-medium">
              {t(session.chipset === "huilian" ? "identity.nameAccepted" : "identity.nameSaved", { name: savedName })}
            </div>
            <div className="mt-0.5 opacity-85">{t("identity.forgetRepairHint")}</div>
            {oldName && oldName !== savedName && (
              <>
                <div className="mt-1.5 break-words">{t("identity.oldName", { name: oldName })}</div>
                <Button size="sm" className="btn-wrap mt-2 !min-h-10" onClick={() => setDraft(oldName)}>
                  {t("identity.useOldName")}
                </Button>
              </>
            )}
          </div>
        </div>
      )}
    </Card>
  );
}
