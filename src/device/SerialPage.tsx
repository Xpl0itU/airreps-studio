import { useState } from "react";
import { CircleCheck, TriangleAlert } from "lucide-react";
import { Button, Card } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import { extractProjectCode } from "../lib/airohaProject";
import { HR_SERIAL_MAX_LEN } from "../lib/hr";
import { SERIAL_MAX_LEN, SERIAL_MIN_LEN, YFY_NVKEY, serialBlocksIdentity } from "../lib/yfy";
import { asHr, useSession, type HrSession, type HuilianSession, type Session, type YfySession } from "../session";
import { hex16 } from "../util";
import { CopyButton, FactList, FactRow, StoredValue } from "./facts";
import {
  HR_SERIAL_FIELDS,
  changedSerials,
  draftsAfter,
  writeHrSerials,
  type HrSerialDrafts,
  type HrSerialField,
  type HrSerialResult,
} from "./hrSerials";
import { useSerialWriter, type SavedSerial } from "./identityWrites";
import { SerialInput, serialProblem } from "./serialInput";
import { useTechNames } from "../techNames";

export function SerialPage({ session }: { session: Session }) {
  if (session.chipset === "yfy") return <YfySerial key={session.id} session={session} />;
  if (session.chipset === "huilian") return <HuilianSerial session={session} />;
  if (session.chipset === "hr") return <HrSerials key={session.id} session={session} />;
  return null;
}

/** The serial number as the earbuds have it now, large enough to read out. */
function StoredSerial({ value, tech }: { value: string | null; tech: string }) {
  const { t } = useI18n();
  return (
    <StoredValue
      label={t("identity.currentSerial")}
      value={value}
      empty={t("common.notReported")}
      tech={tech}
      copyLabel={t("device.serial.title")}
      mono
    />
  );
}

/** What stood there before. Once it is overwritten, nothing else remembers it. */
function OldSerial({ value }: { value: string }) {
  const { t } = useI18n();
  return (
    <div className="flex items-center gap-1">
      <span className="min-w-0 break-words">{t("identity.oldSerial", { serial: value })}</span>
      <CopyButton label={t("identity.oldSerialLabel")} value={value} />
    </div>
  );
}

function YfySerial({ session }: { session: YfySession }) {
  const { pending, fotaLock } = useSession();
  const { t } = useI18n();
  const write = useSerialWriter();
  const [draft, setDraft] = useState<string | null>(null);
  const [saved, setSaved] = useState<SavedSerial | null>(null);
  const { info } = session;
  const stored = info.serial ?? "";
  const [original] = useState(stored);
  const typed = (draft ?? stored).trim();
  const unchanged = typed === stored;
  // The serial that is already stored is not the owner's mistake: only a changed one is judged.
  const problem = unchanged ? null : serialProblem(typed, SERIAL_MAX_LEN, t, SERIAL_MIN_LEN);
  const blocked = !typed || unchanged || problem !== null || Boolean(pending.serial) || fotaLock;

  const save = async () => {
    if (blocked) return;
    const res = await write(typed, t("identity.serialWriteFailed"));
    if (!res) return;
    setSaved(res);
    setDraft(null);
  };

  return (
    <>
      <Card>
        <StoredSerial value={info.serial} tech={`NVKEY ${hex16(YFY_NVKEY.SERIAL_MAIN)}`} />
        {/* The version names the exact model; one model card can cover several. */}
        {serialBlocksIdentity(extractProjectCode(info.firmwareVersion), info.serial) && (
          <div className="notice notice-warn mt-4">
            <TriangleAlert size={17} className="mt-0.5 flex-none" />
            <span>{t("identity.serialStoredTooLong", { count: stored.length, max: SERIAL_MAX_LEN })}</span>
          </div>
        )}
        <form
          className="mt-6"
          onSubmit={(e) => {
            e.preventDefault();
            void save();
          }}
        >
          <SerialInput
            label={t("identity.newSerial")}
            value={draft ?? stored}
            max={SERIAL_MAX_LEN}
            problem={problem}
            edited={!unchanged}
            disabled={pending.serial}
            onChange={(next) => {
              setDraft(next);
              setSaved(null);
            }}
          />
          {!problem && (
            <p className="mt-2 text-[13px] leading-relaxed text-ink-3">
              {t("identity.serialHelpYfy", { min: SERIAL_MIN_LEN, max: SERIAL_MAX_LEN })}
            </p>
          )}
          <Button type="submit" variant="primary" className="mt-4 max-sm:w-full" loading={pending.serial} disabled={blocked}>
            {t("device.serial.save")}
          </Button>
        </form>
        {saved && (
          <div className={saved.synced ? "notice notice-ok mt-4" : "notice notice-warn mt-4"} role="status">
            {saved.synced ? (
              <CircleCheck size={17} className="mt-0.5 flex-none" />
            ) : (
              <TriangleAlert size={17} className="mt-0.5 flex-none" />
            )}
            <div>
              <div className="font-medium">
                {t(saved.synced ? "identity.serialSynced" : "identity.serialNotSynced", { serial: saved.serial })}
              </div>
              {original && original !== saved.serial && <OldSerial value={original} />}
              <div className="mt-0.5 opacity-85">{t("identity.serialIosHint")}</div>
            </div>
          </div>
        )}
        {!saved && original && (
          <p className="notice notice-warn mt-5">
            <TriangleAlert size={17} className="mt-0.5 flex-none" />
            <span>{t("identity.serialBackupWarn", { serial: original })}</span>
          </p>
        )}
      </Card>
      <section>
        <h2 className="mb-2.5 text-[15px] font-semibold">{t("device.serial.fixedTitle")}</h2>
        <p className="mb-3 max-w-[62ch] text-[13px] leading-relaxed text-ink-3">{t("device.serial.fixedBody")}</p>
        <FactList>
          <FactRow label={t("device.serial.left")} value={info.serialLeft} copy={info.serialLeft} tech={hex16(YFY_NVKEY.SERIAL_LEFT)} />
          <FactRow label={t("device.serial.right")} value={info.serialRight} copy={info.serialRight} tech={hex16(YFY_NVKEY.SERIAL_RIGHT)} />
          <FactRow label={t("identity.modelNumber")} value={info.modelNumber} copy={info.modelNumber} tech={hex16(YFY_NVKEY.MODEL_NUMBER)} />
        </FactList>
      </section>
    </>
  );
}

function HuilianSerial({ session }: { session: HuilianSession }) {
  const { t } = useI18n();
  return (
    <Card>
      <StoredSerial value={session.info.serial || null} tech="StarFun 0x51" />
      <p className="mt-4 text-[13px] leading-relaxed text-ink-3">{t("identity.hlSerialReadOnly")}</p>
    </Card>
  );
}

const HR_FIELD: Record<HrSerialField, { label: MessageKey; tech: string }> = {
  case: { label: "common.case", tech: "AT+SN" },
  left: { label: "device.serial.left", tech: "AT+SNL" },
  right: { label: "device.serial.right", tech: "AT+SNR" },
};

function HrSerials({ session }: { session: HrSession }) {
  const { act, patchHrInfo, pending, fotaLock } = useSession();
  const { t } = useI18n();
  const showTech = useTechNames();
  const { info } = session;
  const [drafts, setDrafts] = useState<HrSerialDrafts>({});
  const [results, setResults] = useState<HrSerialResult[]>([]);

  const stored = { case: info.serial ?? "", left: info.serialLeft ?? "", right: info.serialRight ?? "" };
  const [original] = useState(stored);
  const changed = changedSerials(stored, drafts);
  const problems = Object.fromEntries(
    changed.map((field) => [
      field,
      drafts[field]?.trim() ? serialProblem(drafts[field], HR_SERIAL_MAX_LEN, t) : t("device.serial.empty"),
    ]),
  );
  const blocked = changed.length === 0 || changed.some((field) => problems[field]) || Boolean(pending.serial) || fotaLock;

  const writeOne = async (field: HrSerialField, value: string): Promise<{ stored: string | null } | null> => {
    const res = await act(
      "serial",
      (s) => {
        const { hr } = asHr(s);
        return field === "case" ? hr.setSerial(value) : field === "left" ? hr.setSerialLeft(value) : hr.setSerialRight(value);
      },
      { errorTitle: t("identity.serialWriteFailed") },
    );
    if (res === undefined) return null;
    // Without an answer the old one stays on screen, and so does what was typed.
    if (res) patchHrInfo(field === "case" ? { serial: res } : field === "left" ? { serialLeft: res } : { serialRight: res });
    return { stored: res };
  };

  const save = async () => {
    if (blocked) return;
    const written = await writeHrSerials(changed, drafts, writeOne);
    setResults(written);
    setDrafts((typed) => draftsAfter(typed, written));
  };

  return (
    <Card>
      <form
        className="grid gap-5"
        onSubmit={(e) => {
          e.preventDefault();
          void save();
        }}
      >
        {HR_SERIAL_FIELDS.map((field) => (
          <SerialInput
            key={field}
            label={t(HR_FIELD[field].label)}
            tech={showTech ? HR_FIELD[field].tech : null}
            value={drafts[field] ?? stored[field]}
            max={HR_SERIAL_MAX_LEN}
            problem={problems[field] ?? null}
            note={changed.includes(field) ? t("device.serial.notSaved") : null}
            edited={changed.includes(field)}
            placeholder={t("common.notReported")}
            disabled={pending.serial}
            onChange={(next) => {
              setDrafts((typed) => ({ ...typed, [field]: next }));
              setResults((all) => all.filter((r) => r.field !== field));
            }}
          />
        ))}
        <p className="text-[13px] leading-relaxed text-ink-3">{t("identity.serialHelpHr", { max: HR_SERIAL_MAX_LEN })}</p>
        <Button type="submit" variant="primary" className="sm:justify-self-start" loading={pending.serial} disabled={blocked}>
          {t(changed.length > 1 ? "device.serial.saveAll" : "device.serial.save")}
        </Button>
      </form>
      {results.length > 0 && (
        <ul className="mt-4 grid gap-2" role="status">
          {results.map(({ field, wanted, stored: now, failed }) => {
            const label = t(HR_FIELD[field].label);
            const ok = now === wanted;
            return (
              <li key={field} className={ok ? "notice notice-ok" : "notice notice-warn"}>
                {ok ? (
                  <CircleCheck size={17} className="mt-0.5 flex-none" />
                ) : (
                  <TriangleAlert size={17} className="mt-0.5 flex-none" />
                )}
                <div className="min-w-0 break-words">
                  {ok
                    ? t("identity.hrSerialVerified", { label, val: now })
                    : now === null
                      ? t(failed ? "identity.hrSerialFailed" : "identity.hrSerialUnanswered", { label })
                      : t("identity.hrSerialMismatch", { label, actual: now, expected: wanted })}
                  {ok && original[field] && original[field] !== now && <OldSerial value={original[field]} />}
                </div>
              </li>
            );
          })}
        </ul>
      )}
      {original.case && stored.case === original.case && (
        <p className="notice notice-warn mt-5">
          <TriangleAlert size={17} className="mt-0.5 flex-none" />
          <span>{t("identity.caseSerialBackupWarn", { serial: original.case })}</span>
        </p>
      )}
    </Card>
  );
}
