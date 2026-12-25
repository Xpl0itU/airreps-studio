import { useEffect } from "react";
import { useSession } from "../session";
import { REPORT_ENDPOINT } from "./config";
import { sessionIdentifiers } from "./identifiers";
import { checkMyReports, isCheckDue } from "./myReports";
import { ReportPanel } from "./ReportPanel";
import { REPORT_CATEGORIES, type ReportCategory } from "./schema";
import { installGlobalErrorCapture, reportLog } from "./sessionLog";
import { openReport, useReportUi } from "./store";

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
  return ui.open && <ReportPanel key={ui.nonce} request={ui.request} />;
}
