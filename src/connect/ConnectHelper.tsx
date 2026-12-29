/** The step-by-step part of the help after a failed attempt: one question or one step at a time. */
import { useEffect, useRef, type ReactNode } from "react";
import { CircleCheck, CircleSlash, ListChecks, Terminal } from "lucide-react";
import { Button, type IconType } from "../components/ui";
import { useI18n, type MessageKey } from "../i18n";
import {
  BRAVE_WEB_BLUETOOTH_FLAG,
  connectFailureReportText,
  type ConnectAction,
  type ConnectGuidance,
} from "../lib/connectGuidance";
import { openReport } from "../report/store";
import { useSession, type ConnectFailure } from "../session";
import { BridgeSetupSteps, BridgeUpdateSteps, CopyableValue } from "./BridgeSteps";
import { BRIDGE_STEP, CLOSES_PAGE, VERDICT_SEEN, type HelperCard } from "./helper";
import { ignoreDoubleTap } from "../navigation";
import { describeJournal, forgetTried, noteClosing, noteListed, noteTried, readJournal, restartSteps } from "./journal";
import { OtherDevice } from "./OtherDevice";
import { STEP_LOOK } from "./steps";
import { useConnectAction } from "./useConnectAction";
import "./connect.css";

/** Everything a report about this failure should say: what failed now, and what went before it. */
export function helpReportText(failure: ConnectFailure): string {
  return `${connectFailureReportText(failure)}\n${describeJournal(readJournal())}`;
}

function Frame({
  id,
  icon: Icon,
  eyebrow,
  title,
  children,
  buttons,
}: {
  /** Which card this is: a new one takes the focus from the button that led to it. */
  id: string;
  icon: IconType;
  eyebrow?: string;
  title: string;
  children?: ReactNode;
  buttons?: ReactNode;
}) {
  const heading = useRef<HTMLHeadingElement>(null);
  const shown = useRef(id);
  useEffect(() => {
    if (shown.current === id) return;
    shown.current = id;
    ignoreDoubleTap();
    heading.current?.focus({ preventScroll: true });
  }, [id]);
  return (
    <section className="helper">
      <span className="helper-icon">
        <Icon size={18} strokeWidth={1.8} />
      </span>
      <div className="min-w-0 flex-1">
        {eyebrow && <div className="helper-count">{eyebrow}</div>}
        <h3 ref={heading} tabIndex={-1}>
          {title}
        </h3>
        {children}
        {buttons && <div className="helper-buttons">{buttons}</div>}
      </div>
    </section>
  );
}

export function ConnectHelper({
  failure,
  guidance,
  card,
  mainVariant,
}: {
  failure: ConnectFailure;
  guidance: ConnectGuidance;
  card: HelperCard;
  /** Secondary where the page already has a coral button for the same thing. */
  mainVariant: "primary" | "secondary";
}) {
  const { bridgeDetected, setModelsOpen } = useSession();
  const { t } = useI18n();
  const { run, disabled, repeats, icon, label } = useConnectAction(failure);
  const closing = card.kind === "step" && CLOSES_PAGE.includes(card.step) ? card.step : undefined;
  useEffect(() => noteClosing(closing), [closing]);

  /** The one thing to do next. */
  const main = (action: ConnectAction, text: MessageKey = label[action], done?: MessageKey) => (
    <Button
      size="sm"
      variant={mainVariant}
      icon={icon(action)}
      disabled={disabled(action)}
      onClick={() => {
        if (done) noteTried(done);
        run(action);
      }}
    >
      {t(text)}
    </Button>
  );
  const quiet = (text: MessageKey, onClick: () => void) => (
    <Button size="sm" variant="ghost" onClick={onClick}>
      {t(text)}
    </Button>
  );
  const report = (text: MessageKey, variant: "primary" | "secondary") => (
    <Button
      size="sm"
      variant={variant}
      aria-haspopup="dialog"
      onClick={() => openReport({ source: "connect-error", category: "connect", message: helpReportText(failure) })}
    >
      {t(text)}
    </Button>
  );

  switch (card.kind) {
    case "ask": {
      const { transport } = failure;
      if (transport === "demo" || transport === "emulator") return null;
      return (
        <Frame
          id="ask"
          icon={ListChecks}
          title={t("connect2.askListTitle")}
          buttons={
            <>
              <Button size="sm" variant="secondary" onClick={() => noteListed(transport, false)}>
                {t("connect2.askListNo")}
              </Button>
              <Button size="sm" variant="secondary" onClick={() => noteListed(transport, true)}>
                {t("connect2.askListYes")}
              </Button>
              <Button
                size="sm"
                variant="ghost"
                disabled={disabled(transport === "webserial" ? "serial" : "ble")}
                onClick={() => run(transport === "webserial" ? "serial" : "ble")}
              >
                {t("connect2.listAgain")}
              </Button>
            </>
          }
        >
          <p>{t("connect2.askListBody")}</p>
          {/* Over Bluetooth LE they don't use the name people look for. */}
          {transport === "webbluetooth" && <p className="mt-1.5">{t("connect2.askListHuilian")}</p>}
        </Frame>
      );
    }

    case "bridge":
      return (
        <Frame
          id="bridge"
          icon={Terminal}
          title={t(
            card.mode === "setup"
              ? "connect.bridgeTitle"
              : card.mode === "update"
                ? "guide.bridgeUpdateTitle"
                : "connect.connectBridge",
          )}
          buttons={
            <>
              {main("bridge")}
              {failure.reason !== "bridge-not-running" && quiet("connect2.next", () => noteTried(BRIDGE_STEP))}
            </>
          }
        >
          {card.mode === "setup" && <BridgeSetupSteps />}
          {card.mode === "update" && bridgeDetected && <BridgeUpdateSteps version={bridgeDetected.version} />}
          {card.mode === "ready" && bridgeDetected && (
            <p>{t("guide.bridgeReady", { version: bridgeDetected.version })}</p>
          )}
        </Frame>
      );

    case "list":
      return (
        <div className="mt-3">
          <ol className="list-decimal space-y-1.5 ps-5 text-[13px] leading-relaxed text-ink-2">
            {card.steps.map((key) => (
              <li key={key}>{t(key, { flag: BRAVE_WEB_BLUETOOTH_FLAG })}</li>
            ))}
          </ol>
          {guidance.braveFlag && (
            <CopyableValue
              value={BRAVE_WEB_BLUETOOTH_FLAG}
              copyLabel={t("guide.braveCopy")}
              copiedLabel={t("guide.braveCopied")}
            />
          )}
          <div className="helper-buttons">
            {guidance.actions.map((action, i) => (
              <Button
                key={action}
                size="sm"
                variant={i === 0 ? mainVariant : "secondary"}
                icon={icon(action)}
                disabled={disabled(action)}
                onClick={() => run(action)}
              >
                {t(repeats(action) ? "common.tryAgain" : label[action])}
              </Button>
            ))}
          </div>
        </div>
      );

    case "step": {
      const { step, action, number, of, previous } = card;
      const look = STEP_LOOK[step];
      if (!look) return null;
      const other = action === "other-device";
      return (
        <Frame
          id={step}
          icon={look.icon}
          eyebrow={t("common.stepOf", { n: number, total: of })}
          title={t(look.title)}
          buttons={
            <>
              {!other && main(action, repeats(action) ? "connect2.doneAgain" : label[action], step)}
              {quiet(other ? "connect2.keepTrying" : "connect2.next", () => noteTried(step))}
              {previous && quiet("connect2.previous", () => forgetTried(previous))}
            </>
          }
        >
          {other ? <OtherDevice why={step === "guide.iosHrComputer" ? t(step) : undefined} /> : <p>{t(step)}</p>}
        </Frame>
      );
    }

    case "unlikely":
      return (
        <Frame
          id="unlikely"
          icon={CircleSlash}
          title={t("connect2.unlikelyTitle")}
          buttons={
            <>
              <Button size="sm" variant="secondary" aria-haspopup="dialog" onClick={() => setModelsOpen(true)}>
                {t("connect2.seeModels")}
              </Button>
              {report("connect2.sendDetails", "secondary")}
              {quiet("connect2.keepTrying", () => noteTried(VERDICT_SEEN))}
            </>
          }
        >
          <p>{t("connect2.unlikelyBody")}</p>
          <ul>
            {card.signs.map((key) => (
              <li key={key}>{t(key)}</li>
            ))}
          </ul>
          <p>{t("connect2.unlikelyCheck")}</p>
        </Frame>
      );

    case "end":
      return (
        <Frame
          id="end"
          icon={CircleCheck}
          title={t("connect2.endTitle")}
          buttons={
            <>
              {report("connect2.sendDetails", mainVariant)}
              {quiet("connect2.startOver", restartSteps)}
            </>
          }
        >
          <p>{t("connect2.endBody")}</p>
        </Frame>
      );
  }
}
