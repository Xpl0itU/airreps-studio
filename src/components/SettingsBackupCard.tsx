import { useRef, useState } from "react";
import {
  CircleCheck,
  Download,
  FileUp,
  RotateCcw,
  TriangleAlert,
  X,
} from "lucide-react";
import { shortVersion } from "../firmware/builds";
import { textOf } from "../lib/say";
import { asYfy, useSession } from "../session";
import {
  captureYfySettingsBackup,
  parseSettingsBackup,
  restoreYfySettingsBackup,
  serializeSettingsBackup,
  type RestoreBackupResult,
  type SettingsBackupSnapshot,
} from "../lib/settingsBackup";
import { useTechNames } from "../techNames";
import { cx } from "../util";
import { RestoreProblems } from "./RestoreProblems";
import { Button, Card, Switch } from "./ui";
import { useI18n, type MessageKey } from "../i18n";

function triggerJsonDownload(filename: string, content: string): void {
  const blob = new Blob([content], { type: "application/json;charset=utf-8" });
  const url = URL.createObjectURL(blob);
  const a = document.createElement("a");
  a.href = url;
  a.download = filename;
  document.body.appendChild(a);
  a.click();
  a.remove();
  window.setTimeout(() => URL.revokeObjectURL(url), 1000);
}

const MAX_BACKUP_FILE_BYTES = 256 * 1024;

/** For what turns up under a button: on a phone it would start behind the tab bar. */
const intoView = (el: HTMLElement | null) => el?.scrollIntoView({ block: "nearest" });

/** What a restore did, in one sentence. */
const outcome = ({ failed, restored }: RestoreBackupResult): MessageKey =>
  failed.length > 0 ? "backup.partly" : restored.length > 0 ? "backup.done" : "backup.nothingToDo";

/** Saves everything TigerBuilder earbuds remember to a file, and puts such a file back. */
export function SettingsBackupCard() {
  const { session, act, pending, setSettings, patchInfo, toast, fotaLock } =
    useSession();
  const { t, locale } = useI18n();
  const tech = useTechNames();
  const fileRef = useRef<HTMLInputElement | null>(null);
  const sessionIdRef = useRef<number | null>(session?.id ?? null);
  sessionIdRef.current = session?.id ?? null;
  const [loaded, setLoaded] = useState<SettingsBackupSnapshot | null>(null);
  const [loadError, setLoadError] = useState<string | null>(null);
  const [restoreName, setRestoreName] = useState(true);
  const [report, setReport] = useState<RestoreBackupResult | null>(null);

  if (!session || session.chipset !== "yfy") return null;

  const busy = Boolean(pending.backupExport || pending.backupRestore || fotaLock);

  const exportBackup = async () => {
    setReport(null);
    const snapshot = await act(
      "backupExport",
      (s) => {
        const y = asYfy(s);
        return captureYfySettingsBackup(y.yfy, y.race, y.peq, y.info);
      },
      { errorTitle: t("backup.exportFailed") },
    );
    if (!snapshot) return;
    const stamp = snapshot.createdAt.slice(0, 10);
    const tag = (snapshot.device.modelNumber ?? snapshot.device.chipFamily)
      .toLowerCase()
      .replace(/[^a-z0-9]+/g, "-");
    triggerJsonDownload(
      `airreps-settings-${tag}-${stamp}.json`,
      serializeSettingsBackup(snapshot),
    );
    toast({
      tone: "success",
      title: t("backup.exportSuccess"),
    });
  };

  const runRestore = async () => {
    if (!loaded || !session) return;
    const activeSessionId = session.id;
    setReport(null);
    const res = await act(
      "backupRestore",
      (s) => {
        const y = asYfy(s);
        return restoreYfySettingsBackup(loaded, y.yfy, y.race, y.peq, {
          restoreBluetoothName: restoreName,
        });
      },
      { errorTitle: t("backup.restoreFailed") },
    );
    if (!res || sessionIdRef.current !== activeSessionId) return;
    setSettings(res.settings);
    if (res.bluetoothNameRestored) {
      patchInfo({ bluetoothName: res.bluetoothNameRestored, nameMismatch: false });
    }
    setReport(res);
  };

  const readFile = async (file: File) => {
    setReport(null);
    setLoaded(null);
    if (file.size > MAX_BACKUP_FILE_BYTES) {
      setLoadError(t("backup.fileTooLarge"));
      return;
    }
    try {
      const parsed = parseSettingsBackup(await file.text());
      setLoaded(parsed);
      setRestoreName(Boolean(parsed.device.bluetoothName));
      setLoadError(null);
    } catch (err) {
      setLoadError(textOf(t, err));
    }
  };

  return (
    <>
      <Card title={t("backup.saveTitle")}>
        <p className="text-[14px] leading-relaxed text-ink-2">{t("backup.desc")}</p>
        <Button
          variant="primary"
          className="mt-4 max-sm:w-full"
          icon={Download}
          disabled={busy}
          loading={pending.backupExport}
          onClick={() => void exportBackup()}
        >
          {t("backup.exportBtn")}
        </Button>
      </Card>

      <Card title={t("backup.loadTitle")}>
        <p className="text-[14px] leading-relaxed text-ink-2">{t("backup.loadDesc")}</p>
        <input
          ref={fileRef}
          type="file"
          accept=".json,application/json"
          className="hidden"
          aria-label={t("common.chooseFile")}
          onChange={(e) => {
            const file = e.target.files?.[0];
            e.target.value = "";
            if (file) void readFile(file);
          }}
        />
        <Button className="mt-4 max-sm:w-full" icon={FileUp} disabled={busy} onClick={() => fileRef.current?.click()}>
          {t("common.chooseFile")}
        </Button>

        {loadError && (
          <div ref={intoView} className="notice notice-bad mt-4 scroll-mb-28" role="alert">
            <TriangleAlert size={17} className="mt-0.5 flex-none" />
            <span>{loadError}</span>
          </div>
        )}

        {loaded && (
          <div ref={intoView} className="well mt-4 grid scroll-mb-28 gap-4 p-4">
            <div className="flex items-start justify-between gap-3">
              <div className="min-w-0">
                <div className="text-[15px] font-medium break-words">
                  {loaded.device.bluetoothName ?? loaded.device.modelNumber ?? t("backup.unnamed")}
                </div>
                <div className="mt-1 text-[13px] leading-snug text-ink-3">
                  {t("backup.loadedMeta", {
                    date: new Date(loaded.createdAt).toLocaleDateString(locale, { dateStyle: "medium" }),
                    settings: Object.keys(loaded.settings).length + Object.keys(loaded.dsp ?? {}).length,
                    eqSlots: loaded.customPeqSlots?.length ?? 0,
                  })}
                </div>
                {loaded.device.firmwareVersion && (
                  <div className="mt-1 text-[13px] leading-snug text-ink-3">
                    {t("backup.loadedFirmware", {
                      version: tech ? loaded.device.firmwareVersion : shortVersion(loaded.device.firmwareVersion),
                    })}
                  </div>
                )}
              </div>
              <button
                type="button"
                aria-label={t("common.close")}
                className="icon-btn"
                disabled={busy}
                onClick={() => {
                  setLoaded(null);
                  setReport(null);
                }}
              >
                <X size={16} />
              </button>
            </div>

            {loaded.device.bluetoothName && (
              <div className="flex items-center justify-between gap-3 text-[14px]">
                <span className="min-w-0 break-words">
                  {t("backup.restoreNameOption", { name: loaded.device.bluetoothName })}
                </span>
                <Switch
                  checked={restoreName}
                  disabled={busy}
                  onChange={setRestoreName}
                  label={t("backup.restoreNameOption", { name: loaded.device.bluetoothName })}
                />
              </div>
            )}

            <Button
              variant="primary"
              icon={RotateCcw}
              disabled={busy}
              loading={pending.backupRestore}
              onClick={() => void runRestore()}
            >
              {t("backup.restoreBtn")}
            </Button>
          </div>
        )}

        {report && (
          <div
            ref={intoView}
            className={cx("notice mt-4 scroll-mb-28", report.failed.length > 0 ? "notice-warn" : "notice-ok")}
            role="status"
          >
            {report.failed.length > 0 ? (
              <TriangleAlert size={17} className="mt-0.5 flex-none" />
            ) : (
              <CircleCheck size={17} className="mt-0.5 flex-none" />
            )}
            <div className="grid min-w-0 gap-1">
              <div className="font-medium">{t(outcome(report))}</div>
              {report.restored.length + report.failed.length > 0 && (
                <div className="text-[13px] opacity-85">
                  {t("backup.counts", { restored: report.restored.length, unchanged: report.unchanged.length })}
                </div>
              )}
              {report.skipped.length > 0 && (
                <div className="text-[13px] opacity-85">{t("backup.skipped", { n: report.skipped.length })}</div>
              )}
              {tech && report.restored.length > 0 && (
                <div className="text-[12.5px] opacity-85">{report.restored.join(" · ")}</div>
              )}
              <RestoreProblems items={report.items} />
            </div>
          </div>
        )}
      </Card>
    </>
  );
}
