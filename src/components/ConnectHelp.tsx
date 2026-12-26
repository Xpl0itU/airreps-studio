import { useEffect, useRef } from "react";
import { ChevronDown, CircleHelp, TriangleAlert } from "lucide-react";
import { bringIntoView } from "../connect/bringIntoView";
import { BridgeSetupSteps, BridgeUpdateSteps, CopyableValue } from "../connect/BridgeSteps";
import { ConnectHelper, helpReportText } from "../connect/ConnectHelper";
import { helperCard, listWasOpen, offerOtherDevice, type HelperCard } from "../connect/helper";
import { useJournal } from "../connect/journal";
import { OtherDevice } from "../connect/OtherDevice";
import { useConnectAction } from "../connect/useConnectAction";
import { useKeepOutOfCase } from "../firmware/pausedUpdate";
import { useFlashRun } from "../firmware/run";
import { useNotes } from "../firmware/secondEarbud";
import { afterArrival } from "../help/page";
import { isBridgeOutdated } from "../lib/bridge";
import {
  BRAVE_WEB_BLUETOOTH_FLAG,
  IOS_CONNECT_PREP,
  LEFT_ALONE,
  connectGuidance,
  shouldShowBraveBluetoothNotice,
  type ConnectAction,
  type ConnectGuidance,
} from "../lib/connectGuidance";
import { useSession, type ConnectFailure } from "../session";
import { useI18n, type MessageKey } from "../i18n";
import { cx, sentences } from "../util";
import { Button } from "./ui";
import { ReportThisButton } from "../report/ReportButtons";
import { IosConnectChecklist } from "./IosConnectChecklist";

function GuidanceSteps({
  heading,
  steps,
  ordered,
}: {
  heading: MessageKey;
  steps: MessageKey[];
  ordered: boolean;
}) {
  const { t } = useI18n();
  if (steps.length === 0) return null;
  const List = ordered ? "ol" : "ul";
  return (
    <>
      <div className="eyebrow mt-3.5">{t(heading)}</div>
      <List
        className={cx(
          "mt-2 space-y-1.5 ps-5 text-[13px] leading-relaxed text-ink-2",
          ordered ? "list-decimal" : "list-disc",
        )}
      >
        {steps.map((key) => (
          <li key={key}>{t(key, { flag: BRAVE_WEB_BLUETOOTH_FLAG })}</li>
        ))}
      </List>
    </>
  );
}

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

/**
 * The one place a failed or abandoned connect attempt is explained: what happened, and the
 * next thing to do on this platform and transport. A dismissed device picker renders here
 * too, as a neutral hint.
 */
export function ConnectFailureNotice({ duringUpdate }: { duringUpdate?: boolean }) {
  const { connectFailure } = useSession();
  const anchor = useRef<HTMLDivElement>(null);
  // The attempt may have been started from another section or from the help further down the page:
  // bring the explanation into view instead of leaving it out of sight.
  useEffect(() => {
    if (!connectFailure) return;
    // The button that started the attempt went away with the previous help, or takes no presses for a
    // moment. Go on from here instead of from the top of the page.
    if (document.activeElement?.matches("body, [data-section], :disabled")) anchor.current?.focus({ preventScroll: true });
    // Opening the start page scrolls to its top, so a failure on another page has to wait for that.
    return afterArrival(() => bringIntoView(anchor.current));
  }, [connectFailure]);
  return connectFailure ? (
    <div ref={anchor} tabIndex={-1} className="scroll-mt-5 scroll-mb-6 outline-none">
      <ConnectFailureView connectFailure={connectFailure} duringUpdate={duringUpdate} />
    </div>
  ) : null;
}

/** Renders one failure for the current host (split out so tests can render any failure). */
export function ConnectFailureView({
  connectFailure,
  duringUpdate = false,
}: {
  connectFailure: ConnectFailure;
  /** The page around it has the button that goes on with the update. */
  duringUpdate?: boolean;
}) {
  const { host, support, bleSupport, bridgeDetected } = useSession();
  const { t } = useI18n();
  const journal = useJournal();
  const run = useFlashRun();
  const notes = useNotes();
  const keepOutOfCase = useKeepOutOfCase();
  const { transport, reason } = connectFailure;
  const guidance = connectGuidance({
    os: host.os,
    brave: host.brave,
    transport,
    reason,
    serialSupported: support.supported,
    bleSupported: bleSupport.supported,
    bridgeRunning: bridgeDetected !== null,
    bridgeOutdated: bridgeDetected !== null && isBridgeOutdated(bridgeDetected.version),
    serialEntry: connectFailure.serialEntry,
    serialTbOnly: connectFailure.serialTbOnly,
    knownEntry: connectFailure.knownEntry,
    bridgeOther: connectFailure.bridgeOther !== undefined,
    keepOutOfCase,
  });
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

/**
 * Brave ships with Web Bluetooth disabled. When Bluetooth is the only way this browser
 * could connect, say so (with the exact flag) before the first click.
 */
export function BraveBluetoothNotice() {
  const { host, support, bleSupport, bleAvailability, connectFailure } =
    useSession();
  const { t } = useI18n();
  const show =
    !connectFailure &&
    shouldShowBraveBluetoothNotice({
      brave: host.brave,
      serialSupported: support.supported,
      bleSupported: bleSupport.supported,
      bleAvailability,
    });
  if (!show) return null;
  return (
    <div className="notice notice-warn mt-4 text-start" role="status">
      <TriangleAlert size={17} className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1">
        <div className="font-medium">{t("guide.braveTitle")}</div>
        <p className="mt-0.5 text-[13px]">
          {t("guide.braveProactiveSummary")}
        </p>
        <GuidanceSteps
          heading="guide.whatToTry"
          steps={[
            "guide.braveStep1",
            "guide.braveStep2",
            "guide.braveStep3",
            "guide.braveAltOther",
          ]}
          ordered
        />
        <CopyableValue
          value={BRAVE_WEB_BLUETOOTH_FLAG}
          copyLabel={t("guide.braveCopy")}
          copiedLabel={t("guide.braveCopied")}
        />
      </div>
    </div>
  );
}

/** Before the first click: the Bridge running on this Mac is too old to rely on. */
export function BridgeUpdateNotice() {
  const { bridgeDetected, connectFailure } = useSession();
  // A failed attempt carries the same steps in its own notice.
  if (!bridgeDetected || connectFailure || !isBridgeOutdated(bridgeDetected.version)) {
    return null;
  }
  return <BridgeUpdateView version={bridgeDetected.version} />;
}

/** Split out so tests can render it for any version. */
export function BridgeUpdateView({ version }: { version: string }) {
  const { t } = useI18n();
  return (
    <div className="notice notice-warn mt-4 text-start" role="status">
      <TriangleAlert size={17} className="mt-0.5 flex-none" />
      <div className="min-w-0 flex-1">
        <div className="font-medium">{t("guide.bridgeUpdateTitle")}</div>
        <BridgeUpdateSteps version={version} />
      </div>
    </div>
  );
}
