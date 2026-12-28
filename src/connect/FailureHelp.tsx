/** The help after a failed attempt. In a file of its own: the start page opens without it. */
import { ChevronDown, CircleHelp, TriangleAlert } from "lucide-react";
import { IosConnectChecklist } from "../components/IosConnectChecklist";
import { Button } from "../components/ui";
import { useFlashRun } from "../firmware/run";
import { useNotes } from "../firmware/secondEarbud";
import { useI18n } from "../i18n";
import {
  IOS_CONNECT_PREP,
  LEFT_ALONE,
  type ConnectAction,
  type ConnectGuidance,
} from "../lib/connectGuidance";
import { ReportThisButton } from "../report/ReportButtons";
import { useSession, type ConnectFailure } from "../session";
import { cx, sentences } from "../util";
import { BridgeSetupSteps, BridgeUpdateSteps } from "./BridgeSteps";
import { ConnectHelper, helpReportText } from "./ConnectHelper";
import { GuidanceSteps } from "./GuidanceSteps";
import { helperCard, listWasOpen, offerOtherDevice, type HelperCard } from "./helper";
import { useJournal } from "./journal";
import { OtherDevice } from "./OtherDevice";
import { useConnectAction } from "./useConnectAction";
import { useGuidance } from "./useGuidance";

/** Everything `connectGuidance()` knows about this failure at once, for people who prefer to read. */
function AllTips({
  failure,
  guidance,
  card,
}: {
  failure: ConnectFailure;
  guidance: ConnectGuidance;
  card: HelperCard;
}) {
  const { host, bridgeDetected } = useSession();
  const { t } = useI18n();
  const { run, disabled, repeats, icon, label } = useConnectAction(failure);
  // iPhone and iPad: the prep points render as the visual checklist, not as text steps.
  const iosChecklist = host.os === "ios" && guidance.steps.some((k) => IOS_CONNECT_PREP.includes(k));
  const steps = iosChecklist ? guidance.steps.filter((k) => !IOS_CONNECT_PREP.includes(k)) : guidance.steps;
  // Next to "Try again" with the same earbuds, a second one that opens the list needs its own name.
  const opensList = (action: ConnectAction) => action === "ble" && guidance.actions.includes("ble-same");
  return (
    <details className="helper-more">
      <summary>
        {t("connect2.allTips")} <ChevronDown size={14} aria-hidden="true" />
      </summary>
      {iosChecklist && <IosConnectChecklist className="mt-2" showWhy={false} />}
      {card.kind !== "bridge" && guidance.bridge === "setup" && <BridgeSetupSteps />}
      {card.kind !== "bridge" && guidance.bridge === "update" && bridgeDetected && (
        <BridgeUpdateSteps version={bridgeDetected.version} />
      )}
      <GuidanceSteps
        heading={guidance.bridge === "hidden" ? "guide.whatToTry" : "guide.otherOptions"}
        steps={steps}
        ordered={guidance.bridge === "hidden"}
      />
      {guidance.actions.length > 0 && (
        <div className="helper-buttons">
          {guidance.actions.map((action) => (
            <Button
              key={action}
              size="sm"
              variant="secondary"
              icon={icon(opensList(action) ? "ble-all" : action)}
              disabled={disabled(action)}
              onClick={() => run(action)}
            >
              {t(opensList(action) ? "connect2.listAgain" : repeats(action) ? "common.tryAgain" : label[action])}
            </Button>
          ))}
        </div>
      )}
    </details>
  );
}

/** One failed or abandoned attempt, for the current host: what happened, and the next thing to do. */
export function ConnectFailureView({
  connectFailure,
  duringUpdate = false,
}: {
  connectFailure: ConnectFailure;
  /** The page around it has the button that goes on with the update. */
  duringUpdate?: boolean;
}) {
  const { host } = useSession();
  const { t } = useI18n();
  const journal = useJournal();
  const run = useFlashRun();
  const notes = useNotes();
  const { transport, reason } = connectFailure;
  const guidance = useGuidance(connectFailure);
  const card: HelperCard | null =
    transport === "demo" || transport === "emulator"
      ? null
      : helperCard({
          guidance,
          transport,
          reason,
          os: host.os,
          filtered: connectFailure.bleScan === "filtered",
          journal,
        });
  // Whether they were in the list is the next question, so the title does not answer it in advance.
  const closed =
    transport !== "demo" &&
    transport !== "emulator" &&
    listWasOpen(reason) &&
    guidance.title === "guide.pickerTitle" &&
    !connectFailure.serialTbOnly &&
    journal.listed[transport] !== false;
  // An update that was sent, or that broke off, may well have changed them.
  const leftAlone = (closed || LEFT_ALONE.has(guidance.summary)) && (!run || run.phase === "back") && notes.length === 0;
  const summary = [!closed && t(guidance.summary), leftAlone && t("connect2.nothingChanged")].filter((s) => s !== false);
  /** The verdict takes the place of what this one attempt said. */
  const verdict = card?.kind === "unlikely";
  const isError = guidance.tone === "error" && !verdict;
  const Icon = isError ? TriangleAlert : CircleHelp;
  // These two cards end in a report themselves.
  const reported = card?.kind === "end" || verdict;
  // The card already says everything there is.
  const moreTips = card?.kind !== "list" && !(card?.kind === "bridge" && guidance.steps.length === 0);
  const otherDevice =
    offerOtherDevice(host.os, journal) && !(card?.kind === "step" && card.action === "other-device");
  return (
    <div className={cx("notice mt-4 flex-col !gap-0 text-start", isError ? "notice-bad" : "notice-info")}>
      {!verdict && (
        <div className="flex gap-3" role={isError ? "alert" : "status"}>
          <Icon size={17} className="mt-0.5 flex-none" />
          <div className="min-w-0 flex-1">
            <div className="font-medium">{t(closed ? "connect2.noPickTitle" : guidance.title)}</div>
            {summary.length > 0 && <p className="mt-0.5 text-[13px]">{sentences(summary)}</p>}
          </div>
        </div>
      )}

      {card && (
        <ConnectHelper
          failure={connectFailure}
          guidance={guidance}
          card={card}
          mainVariant={duringUpdate ? "secondary" : "primary"}
        />
      )}

      {otherDevice && (
        <section className="helper-aside">
          <h3>{t("connect2.handoffTitle")}</h3>
          <OtherDevice />
        </section>
      )}

      {card && moreTips && <AllTips failure={connectFailure} guidance={guidance} card={card} />}

      {connectFailure.detail && (
        <details className="helper-more">
          <summary>
            {t("guide.details")} <ChevronDown size={14} aria-hidden="true" />
          </summary>
          <div className="mt-1 font-mono text-[11.5px] leading-relaxed break-words whitespace-pre-line text-ink-3">
            {connectFailure.text ? t(connectFailure.text.key, connectFailure.text.params) : connectFailure.detail}
          </div>
        </details>
      )}

      {/*
        The single place a connect failure offers "Report a problem": every failed
        connect, on every platform and transport, renders through this component. The
        report carries what was attempted, how Studio classified it and what was tried
        before, so the maintainers can see which guidance the user was shown.
      */}
      {!reported && (
        <ReportThisButton
          className={cx("self-start", isError ? "mt-3" : "mt-1 min-h-10")}
          variant={isError ? "button" : "link"}
          source={isError ? "connect-error" : "connect-hint"}
          category="connect"
          message={helpReportText(connectFailure)}
        />
      )}
    </div>
  );
}
