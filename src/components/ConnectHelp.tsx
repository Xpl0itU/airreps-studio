import { Suspense, useEffect, useRef } from "react";
import { TriangleAlert } from "lucide-react";
import { bringIntoView } from "../connect/bringIntoView";
import { BridgeSetupSteps, BridgeUpdateSteps, CopyableValue } from "../connect/BridgeSteps";
import { GuidanceSteps } from "../connect/GuidanceSteps";
import { useGuidance } from "../connect/useGuidance";
import { afterArrival } from "../help/page";
import { useI18n } from "../i18n";
import { lazyView } from "../lazyView";
import { isBridgeOutdated } from "../lib/bridge";
import { BRAVE_WEB_BLUETOOTH_FLAG, shouldShowBraveBluetoothNotice } from "../lib/connectGuidance";
import { SafeArea } from "../platform/SafeArea";
import { useSession, type ConnectFailure } from "../session";

const ConnectFailureView = lazyView(() => import("../connect/FailureHelp").then((m) => m.ConnectFailureView));

/**
 * The same help as plain text. Only when an attempt fails in the first seconds, or the step-by-step
 * help, which is fetched as soon as the page is idle, doesn't arrive.
 */
function PlainHelp({ failure }: { failure: ConnectFailure }) {
  const { t } = useI18n();
  const guidance = useGuidance(failure);
  const { bridgeDetected } = useSession();
  return (
    <div className="notice notice-info mt-4 flex-col !gap-0 text-start" role="status">
      <div className="font-medium">{t(guidance.title)}</div>
      <p className="mt-0.5 text-[13px]">{t(guidance.summary)}</p>
      {guidance.bridge === "setup" && <BridgeSetupSteps />}
      {guidance.bridge === "update" && bridgeDetected && <BridgeUpdateSteps version={bridgeDetected.version} />}
      <GuidanceSteps heading="guide.whatToTry" steps={guidance.steps} ordered />
    </div>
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
  if (!connectFailure) return null;
  const plain = <PlainHelp failure={connectFailure} />;
  return (
    <div ref={anchor} tabIndex={-1} className="scroll-mt-5 scroll-mb-6 outline-none">
      <SafeArea instead={plain}>
        <Suspense fallback={plain}>
          <ConnectFailureView connectFailure={connectFailure} duringUpdate={duringUpdate} />
        </Suspense>
      </SafeArea>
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
