import { FlaskConical } from "lucide-react";
import { useI18n } from "../i18n";
import { openReport } from "../report/store";
import { useSession } from "../session";
import { cx } from "../util";
import { clearTesterResult, usePendingTesterResult } from "../testerResultStore";
import { Button } from "./ui";

/** Asks how an installed tester build went, on every page, until it is answered or dismissed. */
export function TesterResultReminder() {
  const build = usePendingTesterResult();
  const { fotaLock, session } = useSession();
  const { t } = useI18n();
  if (!build || fotaLock) return null;
  return (
    <div
      // Without a device the page starts right under the header.
      className={cx("notice notice-info", !session && "mt-4 sm:mt-6")}
      role="status"
      data-testid="tester-result-reminder"
    >
      <FlaskConical size={16} className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1 text-[13px]">
        <div className="font-medium">{t("testerResult.title", { build: build.version })}</div>
        <p className="mt-1">{t("testerResult.body")}</p>
        <div className="mt-2 flex flex-wrap items-center gap-2">
          <Button
            size="sm"
            variant="secondary"
            onClick={() => openReport({ source: "tester-result", category: "firmware", message: build.id })}
          >
            {t("firmware.testerSendResult")}
          </Button>
          <Button size="sm" variant="ghost" onClick={clearTesterResult}>
            {t("common.dismiss")}
          </Button>
        </div>
      </div>
    </div>
  );
}
