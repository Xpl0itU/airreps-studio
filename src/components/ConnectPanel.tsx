import {
  Bluetooth,
  ChevronDown,
  CircleHelp,
  Cpu,
  HardDriveDownload,
  Headphones,
  Laptop,
  Smartphone,
  type LucideIcon,
} from "lucide-react";
import { Fragment, useEffect, useRef } from "react";
import { bridgePairs } from "../connect/bridgeEntries";
import { bringIntoView } from "../connect/bringIntoView";
import { CopyableValue } from "../connect/BridgeSteps";
import { ConnectProgress } from "../connect/ConnectProgress";
import { BLUEFY_APP_STORE, useStudioLink } from "../connect/links";
import { MacQuestion } from "../connect/MacQuestion";
import { Question } from "../connect/Question";
import type { MainRoute } from "../connect/mainRoute";
import { defaultBleScan } from "../connect/useConnection";
import type { KnownEarbuds } from "../connect/known";
import { useMainRoute } from "../connect/useMainRoute";
import { useReconnectLine } from "../connect/useReconnectLine";
import { useKeepOutOfCase } from "../firmware/pausedUpdate";
import { GoalNote } from "../help/GoalNote";
import { StartGoals } from "../help/StartGoals";
import { useI18n, type MessageKey } from "../i18n";
import { connectGuidance, shouldShowBraveBluetoothNotice } from "../lib/connectGuidance";
import { useSession } from "../session";
import { WaitingNote } from "../setups/WaitingNote";
import { cx, withGap } from "../util";
import { BraveBluetoothNotice, BridgeUpdateNotice, ConnectFailureNotice } from "./ConnectHelp";
import { Glyph } from "./Earbuds";
import { IosConnectChecklist } from "./IosConnectChecklist";
import { Button, ToggleRow } from "./ui";
import "./ConnectPanel.css";

// Subtle contour wave echoing the dual teal/coral rim lighting on the hardware.
function StudioBackdrop() {
  return (
    <svg
      aria-hidden="true"
      className="studio-wave"
      viewBox="0 0 920 560"
      fill="none"
    >
      <defs>
        <linearGradient id="studio-spectrum" x1="0" y1="0" x2="1" y2="0">
          <stop stopColor="#5ca9be" stopOpacity="0" />
          <stop offset=".24" stopColor="#5ca9be" stopOpacity=".85" />
          <stop offset=".52" stopColor="#9e92b8" stopOpacity=".65" />
          <stop offset=".76" stopColor="#ec645d" stopOpacity=".85" />
          <stop offset="1" stopColor="#ec645d" stopOpacity="0" />
        </linearGradient>
      </defs>
      <g stroke="url(#studio-spectrum)" strokeWidth="1">
        {Array.from({ length: 18 }, (_, i) => {
          const y = (i - 8.5) * 1.4;
          return (
            <path
              key={i}
              d={`M0 ${310 + y} C175 ${310 - 2.4 * y} 215 ${110 + 6.5 * y} 365 ${252 + 2.8 * y} S565 ${450 - 7.5 * y} 695 ${305 - 2 * y} S835 ${185 + 5.5 * y} 920 ${228 + y}`}
            />
          );
        })}
      </g>
    </svg>
  );
}

/** The three things that decide whether connecting works, right under the button. */
function BeforeYouConnect() {
  const { host, support, known } = useSession();
  const { t } = useI18n();
  const android = host.os === "android";
  // Over Web Serial the list holds only connected earbuds, so pairing comes first on Android
  // too. Over Bluetooth LE it is the permissions that matter.
  const pair: [MessageKey, MessageKey] = !android
    ? ["connect.step1Title", "connect.step1Body"]
    : support.supported
      ? ["connect.step1AndroidPairTitle", "connect.step1AndroidPairBody"]
      : ["connect.step1AndroidTitle", "connect.step1AndroidBody"];
  const lines: ReadonlyArray<{ icon: LucideIcon; text: [MessageKey, MessageKey] }> = [
    { icon: android ? Smartphone : Laptop, text: pair },
    {
      icon: Headphones,
      text: known?.headset
        ? ["connect2.headsetOnTitle", "connect2.headsetOnBody"]
        : ["connect.step2Title", "connect.step2Body"],
    },
    { icon: Smartphone, text: ["connect.step3Title", android ? "connect.step3AndroidBody" : "connect.step3Body"] },
  ];
  return (
    <section className="studio-prep" aria-labelledby="prep-heading">
      <h2 id="prep-heading">{t("connect.beforeYouConnect")}</h2>
      <ol>
        {lines.map(({ icon: Icon, text: [title, body] }) => (
          <li key={title}>
            <Icon aria-hidden="true" />
            <div>
              <h3>{t(title)}</h3>
              <p>{t(body)}</p>
            </div>
          </li>
        ))}
      </ol>
    </section>
  );
}

/**
 * "Can't find your earbuds?": the steps for this device's list, and the other ways in. After a
 * failure the help above has the steps, so only the other ways are left.
 */
function FindingHelp({ fresh, failed }: { fresh: MainRoute; failed: boolean }) {
  const { host, support, bleSupport, isMacOs, connect, connecting, connectPaused } = useSession();
  const { t } = useI18n();
  const keepOutOfCase = useKeepOutOfCase();
  const busy = connecting !== null || connectPaused;
  const overBle = !support.supported;
  // The same steps a dismissed picker would show here. A Mac has its own way, the Bridge.
  const steps =
    !failed && !isMacOs && (support.supported || bleSupport.supported)
      ? connectGuidance({
          os: host.os,
          brave: host.brave,
          transport: overBle ? "webbluetooth" : "webserial",
          reason: "picker-dismissed",
          serialSupported: support.supported,
          bleSupported: bleSupport.supported,
          bridgeRunning: false,
          keepOutOfCase,
        }).steps
      : [];
  const ways: Array<{ label: MessageKey; go(): Promise<unknown> }> = [];
  if (isMacOs) ways.push({ label: "connect.connectBridge", go: () => connect("bridge") });
  if (isMacOs && support.supported) ways.push({ label: "connect2.browserList", go: () => connect("webserial") });
  if (support.supported) {
    ways.push({ label: "connect.filterTbOnly", go: () => connect("webserial", { target: "airoha" }) });
  }
  // The way in for new earbuds: with known ones the button above says "Connect again".
  const bleToo = bleSupport.supported && fresh !== "webbluetooth";
  if (bleToo) ways.push({ label: "connect.connectBle", go: () => connect("webbluetooth") });
  if (steps.length === 0 && ways.length === 0) return null;
  return (
    // `?section=connect` opens it, from the answers in Help.
    <details id="connect-help" className="studio-help scroll-mt-13">
      <summary>
        <CircleHelp size={15} aria-hidden="true" /> {t(failed ? "connect2.otherWays" : "connect.cantFindBuds")}
        <ChevronDown size={14} aria-hidden="true" />
      </summary>
      <div className="studio-help-body">
        {steps.length > 0 && (
          <ul>
            {steps.map((key) => (
              <li key={key}>{t(key)}</li>
            ))}
          </ul>
        )}
        {ways.length > 0 && (
          <>
            {!failed && <h3>{t("connect2.otherWays")}</h3>}
            <p>
              {withGap(t("connect.helpBody"))}
              {isMacOs && t("connect.helpMac")}
            </p>
            <div className="studio-help-ways">
              {ways.map(({ label, go }) => (
                <Button key={label} size="sm" variant="secondary" disabled={busy} onClick={() => void go()}>
                  {t(label)}
                </Button>
              ))}
            </div>
            {/* The tip for a Mac names the case, where a half-written earbud must not go. */}
            {bleToo && !(isMacOs && keepOutOfCase) && (
              <p className="mt-2">{t(isMacOs ? "connect.bleTipMac" : "connect2.bleRare")}</p>
            )}
          </>
        )}
      </div>
    </details>
  );
}

/** Different earbuds are connected to this Mac, and only their owner knows which ones are meant. */
function BridgeChoice() {
  const { bridgeDevices, connect, connecting } = useSession();
  const { t } = useI18n();
  const pairs = bridgePairs(bridgeDevices);
  if (pairs.length < 2) return null;
  return (
    <Question title={t("connect.chooseBridgeTitle")}>
      <div className="studio-help-ways">
        {pairs.map(({ name, entries: [first] }) => (
          <Button
            key={first.id}
            variant="secondary"
            className="btn-wrap"
            disabled={connecting !== null}
            onClick={() => void connect("bridge", { bridgeDeviceId: first.id })}
          >
            {/* The channel only says something when two of them have the same name. */}
            {pairs.some((p) => p.entries[0] !== first && p.name === name) ? `${name} · ${first.detail}` : name}
          </Button>
        ))}
      </div>
    </Question>
  );
}

/** One line under the button: whether this browser can do it. */
function ReadyLine({ route }: { route: MainRoute }) {
  const { host, support, bleSupport, bleAvailability, bridgeDetected, bridgeAccess, known, emulatorOn } = useSession();
  const { t } = useI18n();
  // With the emulator on, the virtual device needs no transport at all.
  if (emulatorOn)
    return (
      <p className="studio-support">
        <span className="studio-ready" />
        Emulator on · the virtual buds keep their state until you disconnect or reload the page
      </p>
    );
  // Brave with Web Bluetooth switched off: the notice below explains it, so do not also
  // claim that this browser is ready.
  const braveBlocked = shouldShowBraveBluetoothNotice({
    brave: host.brave,
    serialSupported: support.supported,
    bleSupported: bleSupport.supported,
    bleAvailability,
  });
  if (braveBlocked) return null;
  const plain = (key: MessageKey) => <p className="studio-support">{t(key)}</p>;
  const ready = (key: MessageKey) => (
    <p className="studio-support">
      <span className="studio-ready" />
      {t(key)}
    </p>
  );
  switch (route) {
    case "reconnect":
    case "bridge":
      if (route === "reconnect" && known?.via !== "bridge") return null;
      if (bridgeDetected) return route === "bridge" ? ready("connect2.bridgeRunning") : null;
      return bridgeAccess === "prompt" ? plain("connect2.bridgeWillAsk") : null;
    case "webserial":
      return host.firefox === undefined ? ready("connect.readyInBrowser") : plain("connect2.firefoxNew");
    case "webbluetooth":
      return ready("connect.readyInBleBrowser");
    // Most Macs need the Bridge, so nothing is ready before the question is answered.
    case "mac-question":
      return host.firefox === undefined ? null : plain("connect2.firefoxNew");
    case "get-bluefy":
      return null;
    case "none": {
      const why = window.isSecureContext && host.firefox === undefined ? null : support.reason;
      return (
        <p className="studio-support" role="status">
          {why ? t(why.key, why.params) : t("connect.unsupportedBrowser")}
        </p>
      );
    }
  }
}

/** The makers. Chinese has their Latin names in it as well, which is too much for a phone. */
const MAKERS: ReadonlyArray<[full: MessageKey, short: MessageKey]> = [
  ["chipset.tigerbuilder", "chipset.short.tb"],
  ["chipset.huilian", "chipset.short.hl"],
  ["chipset.hr", "chipset.short.hr"],
  ["chipset.bluetrum", "chipset.short.bt"],
];

function MakersPill() {
  const { t } = useI18n();
  return (
    <div className="studio-chip-pill" aria-label={t("connect.supportedChipsetsAria")}>
      <Cpu size={13} strokeWidth={1.8} className="studio-chip-icon" aria-hidden="true" />
      <span className="studio-chip-label">{t("connect.supports")}</span>
      <span className="studio-chip-sep" aria-hidden="true" />
      <span className="studio-chip-names">
        {MAKERS.map(([full, short], i) => (
          <Fragment key={full}>
            {i > 0 && <span className="studio-chip-mid" aria-hidden="true">/</span>}
            <span className="max-sm:hidden">{t(full)}</span>
            <span className="sm:hidden">{t(short)}</span>
          </Fragment>
        ))}
      </span>
    </div>
  );
}

/** What is going on between the click and the earbuds. It moves into view, wherever the click was. */
function Progress() {
  const box = useRef<HTMLDivElement>(null);
  useEffect(() => bringIntoView(box.current), []);
  return (
    <div ref={box} className="scroll-mt-5 scroll-mb-6">
      <ConnectProgress />
    </div>
  );
}

/** The pair that went away, until somebody is connected again or has closed the list. */
function useLostPair(busy: boolean): KnownEarbuds | null {
  const { reconnecting, gaveUp } = useSession();
  const lost = useRef<KnownEarbuds | null>(null);
  const now = reconnecting ?? gaveUp;
  // Connecting by hand ends both, but not what this page is about.
  if (now || !busy) lost.current = now;
  return lost.current;
}

export function ConnectPanel() {
  const {
    bleSupport,
    host,
    connect,
    connectVia,
    connecting,
    connectPaused,
    connectFailure,
    askingMac,
    known,
    lastChipset,
    reconnecting,
    gaveUp,
    stopReconnecting,
    setTab,
    emulatorOn,
    setEmulatorOn,
  } = useSession();
  const { t } = useI18n();
  const link = useStudioLink();
  const line = useReconnectLine();
  const { route, fresh } = useMainRoute();
  const busy = connecting !== null;
  const lost = useLostPair(busy);
  /** Versions before 2.0 only stored the chipset, so there may be no name to show. */
  const returning = known !== null || lastChipset !== null;
  // Android opens a device list filtered to earbuds first; "Show all devices" is the way out.
  const filteredFirst = route === "webbluetooth" && defaultBleScan(host.os) === "filtered";
  /** Something below the button asks for attention, so it is no longer the next step. */
  const answering = connectFailure !== null || askingMac;
  let label: MessageKey = route === "webbluetooth" ? "connect.findBuds" : "connect.connectEarbuds";
  if (returning) label = "common.connectAgain";
  if (busy) label = "common.connecting";

  return (
    <section className={cx("studio-start", (busy || reconnecting) && "studio-connecting")} aria-labelledby="studio-headline">
      <div className="studio-stage">
        <div className="studio-copy">
          {lost ? (
            <div className="studio-lost">
              {lost.icon && <Glyph src={lost.icon} width={52} height={52} className="text-ink-3" />}
              <h1 id="studio-headline">
                {gaveUp ? t("connect2.lostTitle") : t("connect2.reconnectingHead", { name: lost.name })}
              </h1>
              {line && <p role="status">{line}</p>}
            </div>
          ) : (
            <>
              <MakersPill />

              <h1 id="studio-headline">
                {t("connect.headlineTop")}
                <br />
                <span className="studio-headline-accent">
                  {t("connect.headlineAccent")}
                </span>
              </h1>

              <p className="studio-lead">{t("connect.subtitle")}</p>
            </>
          )}

          <GoalNote />
          <WaitingNote />

          <div className="studio-actions">
            {route === "get-bluefy" ? (
              <a
                href={BLUEFY_APP_STORE}
                target="_blank"
                rel="noreferrer"
                className="btn btn-lg studio-connect"
                data-connect
              >
                <Bluetooth size={17} aria-hidden="true" />
                {t("connect.iosGetBluefy")}
              </a>
            ) : (
              <Button
                icon={Bluetooth}
                size="lg"
                className={answering ? "studio-secondary" : "studio-connect"}
                loading={busy}
                disabled={connectPaused || (route === "none" && !emulatorOn)}
                data-connect
                onClick={() => void (emulatorOn ? connect("webserial") : connectVia(route))}
              >
                {emulatorOn && !busy ? "Connect virtual earbuds" : t(label)}
              </Button>
            )}
            {reconnecting && (
              <Button size="lg" className="studio-secondary" onClick={stopReconnecting}>
                {t("common.stop")}
              </Button>
            )}
            {!lost && (
              <Button
                icon={HardDriveDownload}
                size="lg"
                className="studio-secondary"
                disabled={busy}
                onClick={() => setTab("firmware")}
              >
                {t("connect.browseFirmware")}
              </Button>
            )}
          </div>

          <div className="studio-emulator-toggle">
            <ToggleRow
              icon={Cpu}
              title="Emulator — virtual earbuds"
              desc={
                emulatorOn
                  ? "On: Connect opens a simulated TigerBuilder (AB1571AM) device that runs entirely in this page. No real hardware is touched."
                  : "Try Studio against a simulated TigerBuilder device — no earbuds or Bluetooth needed."
              }
              checked={emulatorOn}
              onChange={setEmulatorOn}
              disabled={busy}
              badge={
                emulatorOn ? (
                  <span className="badge badge-warn">Virtual device</span>
                ) : undefined
              }
            />
          </div>

          {busy && <Progress />}

          {known && !busy && !reconnecting && (
            <div className="studio-known">
              <Glyph src={known.icon} width={22} height={22} className="flex-none text-ink" />
              <span className="min-w-0">{known.name}</span>
              {route === "reconnect" && fresh !== "none" && fresh !== "get-bluefy" && (
                <Button size="sm" variant="ghost" disabled={connectPaused} onClick={() => void connectVia(fresh)}>
                  {t("connect2.otherEarbuds")}
                </Button>
              )}
            </div>
          )}

          {filteredFirst && !busy && (
            <p className="studio-showall">
              {withGap(t("connect.filteredHint"))}
              <button
                type="button"
                disabled={connectPaused}
                onClick={() => void connect("webbluetooth", { bleScan: "all" })}
              >
                {t("connect.showAllDevices")}
              </button>
            </p>
          )}

          {!busy && !answering && !reconnecting && <ReadyLine route={route} />}

          {route === "get-bluefy" && !connectFailure && (
            <div className="notice notice-info mt-5 text-start" role="status">
              <Smartphone size={17} className="mt-0.5 flex-none" />
              <div className="min-w-0 flex-1">
                <div className="font-medium">{t("connect.iosBluefyTitle")}</div>
                <p className="mt-0.5 text-[13px] text-ink-2">{t("connect.iosBluefyBody")}</p>
                <CopyableValue
                  value={link}
                  copyLabel={t("common.copyLink")}
                  copiedLabel={t("common.linkCopied")}
                />
              </div>
            </div>
          )}

          {askingMac && <MacQuestion />}

          <BridgeChoice />

          <BraveBluetoothNotice />

          {/* Failed or abandoned connect: what happened and what to try next here. */}
          <ConnectFailureNotice />

          <BridgeUpdateNotice />

          {!answering &&
            !reconnecting &&
            (host.os === "ios" ? (
              <>
                <IosConnectChecklist className="mt-6" title={t("connect.iosPrepTitle")} />
                {bleSupport.supported && <p className="studio-support">{t("connect2.iosWhatWorks")}</p>}
              </>
            ) : (
              <BeforeYouConnect />
            ))}

          <FindingHelp fresh={fresh} failed={connectFailure !== null} />
        </div>

        <div className="studio-product">
          <div className="studio-art" aria-hidden="true">
            <StudioBackdrop />
            <div className="studio-halo" />
            <img
              src="./buds/studio-pair.webp"
              width={569}
              height={910}
              fetchPriority="high"
              draggable={false}
              alt=""
            />
          </div>
        </div>
      </div>

      {!lost && <StartGoals />}
    </section>
  );
}
