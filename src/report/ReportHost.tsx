import { useEffect } from "react";
import { lazyView } from "../lazyView";
import { LazyDialog } from "../platform/LazyDialog";
import { useSession } from "../session";
import { REPORT_ENDPOINT } from "./config";
import { sessionIdentifiers } from "./identifiers";
import { checkMyReports, isCheckDue } from "./myReports";
import { REPORT_CATEGORIES, type ReportCategory } from "./schema";
import { installGlobalErrorCapture, reportLog } from "./sessionLog";
import { closeReport, openReport, useReportUi } from "./store";

const ReportPanel = lazyView(() => import("./ReportPanel").then((m) => m.ReportPanel));

/** Mount once near the app root: records context for reports and renders the dialog. */
export function ReportHost() {
  const ui = useReportUi();
  const { session } = useSession();
  useEffect(() => installGlobalErrorCapture(), []);
  useEffect(() => {
    reportLog.noteIdentifiers(sessionIdentifiers(session));
  }, [session]);
  // Deep link for support replies and QA: `?report` opens the form on load.
  useEffect(() => {
    const param = new URLSearchParams(window.location.search).get("report");
    if (param === null) return;
    const category = (REPORT_CATEGORIES as readonly string[]).includes(param)
      ? (param as ReportCategory)
      : undefined;
    openReport({ source: "link", category });
  }, []);
  useEffect(() => {
    if (isCheckDue()) void checkMyReports(REPORT_ENDPOINT);
  }, []);
  return (
    <LazyDialog open={ui.open} onClose={closeReport}>
      {ui.open && <ReportPanel key={ui.nonce} request={ui.request} start={ui.view} />}
    </LazyDialog>
  );
}
