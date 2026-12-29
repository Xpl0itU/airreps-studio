/**
 * The connection part of the session: connecting, what went wrong, getting back after a drop.
 * `SessionProvider` holds the session itself and hands in what it shares with the other parts.
 */
import { useCallback, useEffect, useMemo, useRef, useState, type RefObject } from "react";
import { describeSession, inReport } from "../deviceView";
import type { MessageKey } from "../i18n";
import type { TextParams } from "../i18n/format";
import { localAccess, noBridgeDevices, probeLocalBridge, type BridgeDeviceInfo, type LocalAccess } from "../lib/bridge";
import {
  ConnectError,
  classifyConnectError,
  detectHostEnv,
  isChooserDismissal,
  probeBluetoothAvailability,
  type BluetoothAvailability,
  type ConnectFailureReason,
  type ConnectTransport,
  type HostEnv,
  type SerialEntry,
} from "../lib/connectGuidance";
import { describeBridgeProbe } from "../lib/connectTrace";
import type { Said } from "../lib/say";
import {
  BleTimeoutError,
  checkWebBluetoothSupport,
  checkWebSerialSupport,
  findSerialWay,
  type BleDevice,
  type BleScanMode,
  type SerialWay,
  type WebSerialSupport,
} from "../lib/transport";
import { reportLog } from "../report/sessionLog";
import type { Chipset, ConnectTarget, DemoProfile, LogEntry, Session, Toast } from "../session";
import { isHeySiriDrop, isRestartDrop, type RestartNote } from "./restart";
import { readStore, writeStore } from "../util";
import { mayReconnect, startReconnecting } from "./autoReconnect";
import { bestEntry, nextChannel, nextEntry, sameEntry } from "./bridgeEntries";
import { failureReason } from "./failureReason";
import { focusConnect } from "./focusConnect";
import { listWasOpen } from "./helper";
import { needsStartPage, type MainRoute } from "./mainRoute";
import { openReport } from "../report/store";
import { currentPlace, scrollBack, type Place, type TabId } from "../navigation";
import { clearJournal, describeJournal, noteAttempt, readJournal } from "./journal";
import { readKnown, rememberKnown, type KnownEarbuds } from "./known";
import { needsBridge, rememberMacRoute } from "./macRoute";
import { linkDropped, openEarbuds, type ConnectStage, type OpenRequest, type OpenTrace } from "./openEarbuds";
import { readEmulatorEnabled, selectConnectKind, writeEmulatorEnabled } from "../lib/emulator";

/** Why the last connect attempt did not produce a session (also set for a dismissed picker). */
export interface ConnectFailure {
  transport: ConnectTransport | "demo" | "emulator";
  reason: ConnectFailureReason;
  /** Raw technical error text in English, for reports; empty for a dismissed picker. */
  detail: string;
  /** The same in the owner's language, when Studio has words for it. */
  text?: Said["text"];
  /** Web Bluetooth only: whether the device list was filtered to earbuds. */
  bleScan?: BleScanMode;
  /** Web Serial only: the kind of entry that was opened. */
  serialEntry?: SerialEntry;
  /** Web Serial only: the list held nothing but TigerBuilder control channels. */
  serialTbOnly?: boolean;
  /** Studio went straight back to earbuds that were connected before. */
  knownEntry?: boolean;
  /** Bridge only: another channel of the same earbuds that has not been tried. */
  bridgeOther?: string;
}

export interface ConnectOptions {
  target?: ConnectTarget;
  profile?: DemoProfile;
  bridgeDeviceId?: string;
  /** Web Bluetooth: filtered or full device list. Defaults to `defaultBleScan()`. */
  bleScan?: BleScanMode;
}

/** `known`: back to the earbuds of the last connection, without a device list. */
type ConnectKind = OpenRequest["kind"] | "known";

/** `dismissed`: the device list was closed without a choice. `cancelled`: the owner stopped it. */
type ConnectResult = "connected" | "failed" | "dismissed" | "cancelled";

/**
 * The device list a plain "Connect via BLE" opens. Android starts with the list filtered
 * to earbuds, because the unfiltered one shows every speaker, phone and genuine AirPods in
 * range. iPhone and iPad (Bluefy) start with the full list: in problem reports the filtered
 * list there never led to a picked device, also for people who saw their earbuds in the
 * full one. Computers keep the full list too (Bluetooth there is the fallback path, and its
 * users already know the earbuds' name).
 */
export function defaultBleScan(os: HostEnv["os"]): BleScanMode {
  return os === "android" ? "filtered" : "all";
}

/**
 * An attempt without the id each try gets. A Bridge plan names the entry the owner chose, or the
 * one to go `back` to (kept in memory only, it holds an address), or neither: then the best one.
 */
type Plan =
  | { kind: "demo"; profile: DemoProfile }
  | { kind: "emulator" }
  | { kind: "webserial"; tbOnly?: boolean; way?: SerialWay }
  | { kind: "webbluetooth"; scan?: BleScanMode; device?: BleDevice }
  | { kind: "bridge"; deviceId?: string; back?: BridgeDeviceInfo };

/** Chrome's question about programs on this computer stays open until somebody answers it. */
const ASK_TIMEOUT_MS = 60_000;
/** Bluefy refuses its list again and again when it is asked in quick succession. */
const REST_MS = 2_000;
/** Who cancels a Bluetooth LE connection after this long did not change their mind: it failed. */
const PATIENCE_MS = 15_000;
/** The Bridge needs a moment to let go of one channel before it opens the next. */
const NEXT_CHANNEL_MS = 1_000;

/** Sections that show something else while no earbuds are connected. */
const NEED_EARBUDS: readonly TabId[] = ["home", "controls", "identity"];

class Cancelled extends Error {}

function describePlan(plan: Plan): string {
  switch (plan.kind) {
    case "demo":
      return `demo ${plan.profile}`;
    case "emulator":
      return "emulator (virtual device)";
    case "webserial":
      return plan.way ? "webserial, known entry" : plan.tbOnly ? "webserial (TigerBuilder list)" : "webserial";
    case "webbluetooth":
      return plan.device ? "webbluetooth, same device" : `webbluetooth (${plan.scan} list)`;
    case "bridge":
      return plan.back ? "bridge, same earbuds" : "bridge";
  }
}

const messageOf = (e: unknown) => (e instanceof Error ? e.message : String(e));

/**
 * A drop empties the section somebody is in. This shows the message that takes its place, and
 * returns the way back to where they were reading, for when the earbuds return.
 */
function leaveSection(tab: TabId): () => void {
  const top = window.scrollY;
  const place = window.location.search;
  if (!NEED_EARBUDS.includes(tab)) return () => {};
  scrollBack(0);
  return () => {
    if (window.location.search === place) scrollBack(top);
  };
}

/**
 * The device chooser was closed without a choice. Chromium also uses `NotFoundError` when
 * the chooser never opened (Web Bluetooth disabled, no adapter); those are real failures.
 */
function isUserCancel(e: unknown): boolean {
  return e instanceof DOMException && isChooserDismissal(e);
}

function readLastChipset(): Chipset | null {
  const v = readStore("airreps.chipset");
  return v === "huilian" || v === "yfy" || v === "hr" || v === "bluetrum" ? v : null;
}

export interface ConnectionHost {
  sessionRef: RefObject<Session | null>;
  commitSession(next: Session | null): void;
  /** The current translation, for messages from callbacks. */
  tRef: RefObject<(key: MessageKey, params?: TextParams) => string>;
  toast(t: Omit<Toast, "id">): void;
  pushLog(entry: LogEntry): void;
  /** Forget what was in progress on a connection that is gone. */
  clearPending(): void;
  tab: TabId;
  setTab(tab: TabId, section?: string | null): void;
  guardLeaving(): void;
  isFotaLocked(): boolean;
  /** When the firmware lock was last let go (epoch ms). */
  fotaUnlockedAt: RefObject<number | null>;
  restartingRef: RefObject<RestartNote | null>;
  expectRestart(note: null): void;
}

export function useConnection(host: ConnectionHost) {
  const { sessionRef, commitSession, tRef, toast, pushLog, clearPending, tab, setTab } = host;
  const { guardLeaving, isFotaLocked, fotaUnlockedAt, restartingRef, expectRestart } = host;
  const [support] = useState<WebSerialSupport>(checkWebSerialSupport);
  const [bleSupport] = useState<WebSerialSupport>(checkWebBluetoothSupport);
  const [env] = useState<HostEnv>(() => detectHostEnv());
  const isMacOs = env.os === "macos";
  const [bleAvailability, setBleAvailability] = useState<BluetoothAvailability>("unknown");
  const [connectFailure, setConnectFailure] = useState<ConnectFailure | null>(null);
  const failureRef = useRef(connectFailure);
  failureRef.current = connectFailure;
  const [connecting, setConnecting] = useState<ConnectTarget | "demo" | "emulator" | null>(null);
  /** In-Studio emulator (virtual TigerBuilder device) toggle — persisted, default off. */
  const [emulatorOn, setEmulatorOnState] = useState<boolean>(() => readEmulatorEnabled());
  const emulatorOnRef = useRef(emulatorOn);
  const setEmulatorOn = useCallback((on: boolean) => {
    emulatorOnRef.current = on;
    setEmulatorOnState(on);
    writeEmulatorEnabled(on);
  }, []);
  const [connectStage, setConnectStage] = useState<ConnectStage | null>(null);
  const [connectPaused, setConnectPaused] = useState(false);
  const [bridgeDetected, setBridgeDetected] = useState<{ version: string; deviceCount: number } | null>(null);
  const [bridgeDevices, setBridgeDevices] = useState<BridgeDeviceInfo[]>([]);
  const [bridgeAccess, setBridgeAccess] = useState<LocalAccess>("unsupported");
  const [lastChipset, setLastChipset] = useState<Chipset | null>(readLastChipset);
  const [known, setKnown] = useState<KnownEarbuds | null>(readKnown);
  const knownRef = useRef(known);
  const [canReconnect, setCanReconnect] = useState(() => readKnown()?.via === "bridge");
  const [reconnecting, setReconnecting] = useState<KnownEarbuds | null>(null);
  /** Studio tried to get back to these by itself, and stopped trying. */
  const [gaveUp, setGaveUp] = useState<KnownEarbuds | null>(null);
  /** On a Mac: the question that decides between the ways in is open on the start page. */
  const [askingMac, setAskingMac] = useState(false);
  /** Where a connection was started that needs the start page. It is where the owner goes on afterwards. */
  const cameFrom = useRef<Place | null>(null);
  const tabRef = useRef(tab);
  tabRef.current = tab;
  useEffect(() => {
    if (tab === "home") return;
    cameFrom.current = null;
    setAskingMac(false);
  }, [tab]);

  const attemptSeq = useRef(0);
  const running = useRef<{ abort: AbortController; quiet: boolean } | null>(null);
  /** Settles when the last attempt has let go of the earbuds, also one that was given up on the way. */
  const released = useRef<Promise<unknown>>(Promise.resolve());
  const stopRetrying = useRef<(() => void) | null>(null);
  /** The way back to the earbuds of this visit, without the device list. */
  const wayBack = useRef<Plan | null>(null);
  /** The Bluetooth LE device picked last, also when connecting to it failed. */
  const pickedBle = useRef<BleDevice | null>(null);
  /** A Bluetooth LE connection was given up before it answered, since the page was loaded. */
  const gaveUpHere = useRef(false);
  /** The Bridge's last list, and which of its entries were tried since. */
  const bridgeSeen = useRef<{ devices: BridgeDeviceInfo[]; tried: string[] }>({ devices: [], tried: [] });

  const pickBridgeEntry = useCallback(async (connectTimeoutMs: number | undefined, signal: AbortSignal, back?: BridgeDeviceInfo) => {
    const probe = await probeLocalBridge({ connectTimeoutMs, signal, ask: true });
    reportLog.noteBridgeDevices(probe.devices);
    reportLog.event("connect.bridge-list", describeBridgeProbe(probe));
    setBridgeDetected({ version: probe.version, deviceCount: probe.devices.length });
    bridgeSeen.current = { devices: probe.devices, tried: [] };
    if (probe.devices.length === 0) throw noBridgeDevices(probe);
    if (!back) return bestEntry(probe.devices, knownRef.current?.bridgeEntry);
    // The Bridge only lists what is connected to this Mac, so these may be missing while others are there.
    const again = sameEntry(probe.devices, back);
    if (!again) throw new ConnectError("earbuds-away", "connect2.errBridgeOther");
    return again;
  }, []);

  /** What went wrong, turned into the guidance on the start page. */
  const explain = useCallback(
    (e: unknown, plan: Plan, trace: OpenTrace, ms: number): ConnectFailureReason => {
      const cancelled = isUserCancel(e);
      const timedOut = e instanceof BleTimeoutError;
      const reason = failureReason(e, trace.linkOpened, {
        os: env.os,
        ms,
        sincePickMs: trace.pickedAt === undefined ? null : performance.now() - trace.pickedAt,
        gaveUpBefore: gaveUpHere.current,
      });
      const noList = reason === "ios-list-never-opened" || reason === "picker-not-shown";
      if (timedOut) gaveUpHere.current = true;
      if (noList) {
        void probeBluetoothAvailability().then((bluetooth) =>
          reportLog.event(
            "connect.no-list",
            `${plan.kind}: browser ended the request after ${ms} ms, no list shown (Bluetooth ${bluetooth})`,
          ),
        );
        setConnectPaused(true);
        window.setTimeout(() => setConnectPaused(false), REST_MS);
      } else if (cancelled) {
        reportLog.event("connect.cancelled", `${plan.kind}: device picker closed without a choice after ${ms} ms`);
      } else {
        reportLog.error(`connect.${plan.kind}`, `${messageOf(e)} (after ${ms} ms)`);
      }
      const tbOnly = plan.kind === "webserial" && plan.tbOnly === true;
      const knownEntry = (plan.kind === "webserial" && !!plan.way) || (plan.kind === "bridge" && !!plan.back);
      if (plan.kind !== "demo" && plan.kind !== "emulator") {
        noteAttempt({
          transport: plan.kind,
          reason,
          ms,
          ...(trace.serialEntry ? { serialEntry: trace.serialEntry } : {}),
          ...(tbOnly ? { tbOnly } : {}),
          ...(timedOut ? { timedOut } : {}),
          ...(trace.echo ? { echo: true } : {}),
          ...(trace.otherAiroha ? { otherAiroha: true } : {}),
        });
        reportLog.event("connect.so-far", describeJournal(readJournal()));
      }
      if (isMacOs && plan.kind === "webserial" && needsBridge(reason, knownEntry)) rememberMacRoute("bridge");
      const other = plan.kind === "bridge" ? nextEntry(bridgeSeen.current.devices, bridgeSeen.current.tried) : null;
      setConnectFailure({
        transport: plan.kind,
        reason,
        detail: noList
          ? `The browser ended the device request after ${ms} ms, before a list could open.`
          : cancelled
            ? ""
            : messageOf(e),
        ...(!noList && !cancelled && (e as Partial<Said>).text ? { text: (e as Said).text } : {}),
        ...(plan.kind === "webbluetooth" && !plan.device ? { bleScan: plan.scan } : {}),
        ...(trace.serialEntry ? { serialEntry: trace.serialEntry } : {}),
        ...(tbOnly ? { serialTbOnly: true } : {}),
        ...(knownEntry ? { knownEntry } : {}),
        ...(other ? { bridgeOther: other.id } : {}),
      });
      return reason;
    },
    [env.os, isMacOs],
  );

  /** One attempt. A quiet one leaves the page as it is, whatever comes of it. */
  const attempt = useCallback(
    async (plan: Plan, quiet: boolean, outer?: AbortSignal): Promise<ConnectResult> => {
      if (sessionRef.current) return "connected";
      if (running.current) {
        if (quiet || !running.current.quiet) return "cancelled";
        running.current.abort.abort();
      }
      const before = failureRef.current;
      if (!quiet) {
        stopRetrying.current?.();
        setGaveUp(null);
        setAskingMac(false);
        setConnectFailure(null);
        setBridgeDevices([]);
        setConnecting(plan.kind === "webserial" ? "airoha" : plan.kind === "webbluetooth" ? "ble" : plan.kind);
      }
      const abort = new AbortController();
      const { signal } = abort;
      const cancelled = new Promise<never>((_, reject) => {
        signal.addEventListener("abort", () => reject(new Cancelled()));
      });
      cancelled.catch(() => {});
      const stop = () => abort.abort();
      outer?.addEventListener("abort", stop);
      const mine = { abort, quiet };
      running.current = mine;
      reportLog.event(quiet ? "reconnect.try" : "connect.start", describePlan(plan));
      const startedAt = performance.now();
      let trace: OpenTrace = { linkOpened: false };
      const id = ++attemptSeq.current;
      try {
        let request: OpenRequest;
        if (plan.kind === "bridge") {
          await Promise.race([released.current, cancelled]);
          const access = await localAccess();
          setBridgeAccess(access);
          if (!quiet) reportLog.event("connect.bridge-access", access);
          const connectTimeoutMs = access === "prompt" ? ASK_TIMEOUT_MS : undefined;
          const deviceId =
            plan.deviceId ?? (await Promise.race([pickBridgeEntry(connectTimeoutMs, signal, plan.back), cancelled]))?.id;
          if (!deviceId) {
            // Different earbuds are connected to this Mac: only the owner knows which ones.
            setBridgeDevices(bridgeSeen.current.devices);
            return "failed";
          }
          bridgeSeen.current.tried.push(deviceId);
          request = { ...plan, id, deviceId, connectTimeoutMs };
        } else request = { ...plan, id };

        const open = (what: OpenRequest) => {
          const opening = openEarbuds(
            what,
            {
              signal,
              free: released.current,
              onLog: pushLog,
              onStage: (stage) => {
                if (!quiet && !signal.aborted) setConnectStage(stage);
              },
              onBlePicked: (device) => {
                pickedBle.current = device;
              },
              onNote: (tag, text) => reportLog.event(tag, text),
            },
            trace,
          );
          // Cancelled in the very moment it succeeded: nobody is waiting for it anymore.
          released.current = opening.then((o) => (signal.aborted ? o.transport.close() : undefined)).catch(() => {});
          return Promise.race([opening, cancelled]);
        };
        const opened = await open(request).catch(async (e: unknown) => {
          // Which channel answers depends on the chip: HR earbuds have the one of the TigerBuilder ones
          // too, and it stays silent. When Studio chose the channel, it also tries the next one.
          if (plan.kind !== "bridge" || plan.deviceId || plan.back || signal.aborted) throw e;
          if (classifyConnectError(e, trace.linkOpened, env.os) !== "handshake") throw e;
          const { devices, tried } = bridgeSeen.current;
          const other = nextChannel(devices, tried);
          if (!other) throw e;
          reportLog.event("connect.next-channel", `no answer: ${messageOf(e).split("\n")[0]}`);
          tried.push(other.id);
          await Promise.race([new Promise((r) => setTimeout(r, NEXT_CHANNEL_MS)), cancelled]);
          trace = { linkOpened: false };
          return open({ kind: "bridge", id, deviceId: other.id });
        });
        const { session: next, transport, way, service, bridgeEntry } = opened;

        transport.onDisconnect(() => {
          // Not `next`: what was read since then is only in the session of this moment.
          const lost = sessionRef.current;
          if (lost?.id === id) onDropRef.current(lost);
        });
        // Checked in the same breath as the commit: a dead link must never look connected.
        if (!transport.connected) throw linkDropped();
        commitSession(next);
        setConnectFailure(null);
        setBridgeDevices([]);
        // The start page is gone. Its place is Home, from the top, or the section that led to it.
        const landing: Place | null =
          quiet || tabRef.current !== "home" ? null : (cameFrom.current ?? { tab: "home", section: null });
        const { modelName: name, singleUnit, model, iconSvg } = describeSession(next);
        if (plan.kind !== "demo" && plan.kind !== "emulator") {
          guardLeaving();
          const via = plan.kind;
          const remembered: KnownEarbuds = {
            chipset: next.chipset,
            via,
            name,
            headset: singleUnit || model?.category === "max",
            icon: iconSvg,
            ...(service ? { service } : {}),
            ...(bridgeEntry ? { bridgeEntry } : {}),
          };
          rememberKnown(remembered);
          knownRef.current = remembered;
          setKnown(remembered);
          setLastChipset(next.chipset);
          writeStore("airreps.chipset", next.chipset);
          if (via === "webserial") wayBack.current = { kind: "webserial", way };
          else if (via === "bridge") {
            const back = bridgeSeen.current.devices.find((d) => d.id === bridgeSeen.current.tried.at(-1));
            wayBack.current = back ? { kind: "bridge", back } : null;
          } else if (pickedBle.current) wayBack.current = { kind: "webbluetooth", device: pickedBle.current };
          setCanReconnect(true);
          if (isMacOs && via !== "webbluetooth") rememberMacRoute(via);
          if (landing) setTab(landing.tab, landing.section);
        } else if (landing) {
          // The emulator lands like a real connect; a demo's address stays as it was,
          // so only the scrolling of the start page has to go there.
          if (plan.kind === "emulator") setTab(landing.tab, landing.section);
          else scrollBack(0);
        }
        expectRestart(null);
        const ms = Math.round(performance.now() - startedAt);
        reportLog.event("connect.ok", `${next.chipset} via ${next.kind} after ${ms} ms`);
        const story = readJournal().attempts.length > 0 ? describeJournal(readJournal()) : null;
        if (story) {
          reportLog.event("connect.worked-after", story);
          clearJournal();
        }
        const t = tRef.current;
        if (story && env.os === "ios") {
          // Nobody knows yet what helps on an iPhone (#60), and whoever got in has no reason to write.
          toast({
            tone: "success",
            title: t("connect2.iosWorkedTitle"),
            body: t("connect2.iosWorkedBody"),
            action: {
              label: t("connect2.iosWorkedTell"),
              run: () => openReport({ source: "connect-worked", category: "connect", message: `Connected after: ${story}` }),
            },
          });
        } else if ((landing?.tab ?? tabRef.current) !== "home") {
          // On Home the earbuds themselves appear, which says it better.
          toast({
            tone: "success",
            title: t(
              plan.kind === "demo" ? "connect2.toastDemo" : quiet ? "connect2.toastBack" : "connect2.toastConnected",
              { name },
            ),
          });
        }
        return "connected";
      } catch (e) {
        const ms = Math.round(performance.now() - startedAt);
        if (e instanceof Cancelled || signal.aborted) {
          reportLog.event(quiet ? "reconnect.stopped" : "connect.cancelled", `${plan.kind}: stopped after ${ms} ms`);
          const waited = trace.pickedAt === undefined ? 0 : performance.now() - trace.pickedAt;
          if (trace.pickedAt !== undefined) gaveUpHere.current = true;
          if (quiet) return "cancelled";
          if (waited < PATIENCE_MS) setConnectFailure(before);
          else {
            const seconds = Math.round(waited / 1000);
            const log = `Cancelled by the owner ${seconds} s after picking the earbuds, still waiting for an answer.`;
            explain(new BleTimeoutError("ble-connect", "connect2.errBleTimeout", { seconds }, log), plan, trace, ms);
          }
          return "cancelled";
        }
        if (quiet) reportLog.event("reconnect.failed", `${messageOf(e)} (after ${ms} ms)`);
        else if (listWasOpen(explain(e, plan, trace, ms))) return "dismissed";
        return "failed";
      } finally {
        if (plan.kind === "bridge") void localAccess().then(setBridgeAccess);
        if (running.current === mine) {
          running.current = null;
          if (!quiet) {
            setConnecting(null);
            setConnectStage(null);
            focusConnect();
          }
        }
        outer?.removeEventListener("abort", stop);
      }
    },
    [
      commitSession, env.os, expectRestart, explain, guardLeaving, isMacOs, pickBridgeEntry, pushLog, sessionRef,
      setTab, tRef, toast,
    ],
  );

  const connect = useCallback(
    async (kind: ConnectKind, opts: ConnectOptions = {}): Promise<ConnectResult> => {
      if (sessionRef.current) return "connected";
      if (kind === "emulator") return attempt({ kind }, false);
      // Emulator toggle ON reroutes real Connect requests to the virtual
      // device; the ?demo= QA flow and "known" reconnects are never rerouted.
      if (kind !== "demo" && kind !== "known" && selectConnectKind(kind, emulatorOnRef.current) === "emulator")
        return attempt({ kind: "emulator" }, false);
      switch (kind) {
        case "demo":
          return attempt({ kind, profile: opts.profile ?? "865.8" }, false);
        case "webbluetooth":
          return attempt({ kind, scan: opts.bleScan ?? defaultBleScan(env.os) }, false);
        case "bridge":
          return attempt({ kind, deviceId: opts.bridgeDeviceId }, false);
        case "webserial":
          return attempt({ kind, tbOnly: opts.target === "airoha" }, false);
        case "known": {
          const last = knownRef.current;
          let plan = wayBack.current;
          if (!plan && last?.via === "bridge") plan = { kind: "bridge" };
          if (!plan && last?.via === "webserial" && last.service) {
            const way = await findSerialWay(last.service);
            if (way) plan = { kind: "webserial", way };
          }
          if (plan) return attempt(plan, false);
          setCanReconnect(false);
          return "failed";
        }
      }
    },
    [attempt, env.os, sessionRef],
  );

  const reconnectLast = useCallback(async (): Promise<boolean> => (await connect("known")) === "connected", [connect]);

  /**
   * The Connect button, wherever it is. The owner stays in the section they are in. Only what needs
   * the start page leads there: a question, Bluefy, and the help after a failure.
   */
  const connectVia = useCallback(
    async (route: MainRoute): Promise<void> => {
      const from = tabRef.current;
      const openStart = () => {
        if (tabRef.current === "home") return;
        cameFrom.current = currentPlace();
        setTab("home");
        focusConnect();
      };
      if (route === "mac-question") setAskingMac(true);
      if (needsStartPage(route)) return openStart();
      const result = await connect(route === "reconnect" ? "known" : route);
      if (result === "connected" || result === "cancelled") return;
      if (result === "failed" && tabRef.current === from) return openStart();
      if (tabRef.current === "home") return;
      // Closing the list, or walking on in the meantime, is no reason to be taken away from here.
      const t = tRef.current;
      toast({
        tone: result === "dismissed" ? "info" : "warning",
        title: t(result === "dismissed" ? "connect2.noPickTitle" : "connect.couldntConnect"),
        action: { label: t("guide.whatToTry"), run: openStart },
      });
    },
    [connect, setTab, tRef, toast],
  );

  /** The link of the current session is gone, and nobody asked for it. */
  const onDrop = (lost: Session) => {
    reportLog.event("disconnect", `link dropped: ${inReport(lost)}`);
    const back = leaveSection(tabRef.current);
    commitSession(null);
    clearPending();
    setGaveUp(null);
    // A restart at the end of an update is not a fault: Firmware shows what comes next.
    if (isRestartDrop(restartingRef.current)) return;
    const plan = wayBack.current;
    const last = knownRef.current;
    const t = tRef.current;
    const demo = lost.kind === "demo";
    // Bluefy on iOS ends up refusing everything when a connection is started and given up on.
    const hasWay = plan !== null && !(plan.kind === "webbluetooth" && env.os === "ios");
    const goBack = mayReconnect({
      demo,
      hasWay,
      fotaLocked: isFotaLocked(),
      fotaUnlockedAt: fotaUnlockedAt.current,
      now: Date.now(),
    });
    if (goBack && plan && last) {
      setReconnecting(last);
      reportLog.event("reconnect.start", describePlan(plan));
      // The start page says it itself.
      if (tabRef.current !== "home") {
        toast(isHeySiriDrop(lost)
          ? { tone: "info", title: t("connect2.siriDropTitle"), body: t("connect2.siriDropBody") }
          : { tone: "warning", title: t("connect2.lostFrom", { name: last.name }) });
      }
      const way = plan.kind === "webserial" ? plan.way : undefined;
      stopRetrying.current = startReconnecting({
        attempt: async (signal) => (await attempt(plan, true, signal)) === "connected",
        ready: () => document.visibilityState === "visible" && way?.here() !== false,
        onHere: way?.onHere,
        onEnd: (result) => {
          stopRetrying.current = null;
          setReconnecting(null);
          reportLog.event("reconnect.end", result);
          if (result === "connected") back();
          if (result === "gave-up") setGaveUp(last);
        },
      });
      return;
    }
    if (env.os === "ios" && last && !demo && !isFotaLocked()) {
      setGaveUp(last);
      if (tabRef.current === "home") return;
    }
    toast({
      tone: "warning",
      title: t("connect2.lostTitle"),
      body: t(
        demo
          ? "connect2.lostDemo"
          : last?.headset
            ? "connect2.lostHeadset"
            : env.os === "ios"
              ? "connect2.lostIos"
              : "connect2.lostEarbuds",
      ),
      // During an update the firmware engine decides what happens to the earbuds next.
      action: demo || isFotaLocked()
        ? undefined
        : { label: t("common.connectAgain"), run: () => void connectVia("reconnect") },
    });
  };
  const onDropRef = useRef(onDrop);
  onDropRef.current = onDrop;

  /** iPhone: the same device again, because opening Bluefy's list anew is the hard part. */
  const connectPicked = useCallback(async (): Promise<void> => {
    await attempt({ kind: "webbluetooth", scan: defaultBleScan(env.os), device: pickedBle.current ?? undefined }, false);
  }, [attempt, env.os]);

  const cancelConnect = useCallback(() => running.current?.abort.abort(), []);
  const stopReconnecting = useCallback(() => {
    stopRetrying.current?.();
    focusConnect();
  }, []);
  useEffect(() => () => stopRetrying.current?.(), []);

  // Whether the browser still allows the earbuds of the last visit. This only looks: connecting
  // without a click would take their channel from the phone app, the Bridge or another tab.
  useEffect(() => {
    const last = knownRef.current;
    if (last?.via !== "webserial" || !last.service) return;
    void findSerialWay(last.service).then((way) => setCanReconnect(way !== null));
  }, []);

  // On macOS, detect an already-running local AirReps Bridge once on mount & window focus
  // so clicking the primary Connect button routes straight through Bridge instead of hitting
  // Web Serial's IOBluetooth port-open error. Chrome asks the owner before the first contact with
  // it, and a question nobody caused would be puzzling, so until it is answered Studio waits.
  const connected = sessionRef.current !== null;
  useEffect(() => {
    if (!isMacOs || connected) return;
    let gone = false;
    let inFlight = false;
    const probe = async () => {
      if (inFlight || gone || running.current) return;
      inFlight = true;
      const access = await localAccess();
      const found =
        access === "granted" || access === "unsupported"
          ? await probeLocalBridge({ connectTimeoutMs: 450, openTimeoutMs: 1200 }).catch(() => null)
          : null;
      inFlight = false;
      if (gone) return;
      setBridgeAccess(access);
      setBridgeDetected(found && { version: found.version, deviceCount: found.devices.length });
    };
    void probe();
    const onFocus = () => void probe();
    window.addEventListener("focus", onFocus);
    return () => {
      gone = true;
      window.removeEventListener("focus", onFocus);
    };
    // After a failed attempt the guidance leads to the Bridge, so look again.
  }, [isMacOs, connected, connectFailure]);

  // Brave ships with Web Bluetooth disabled; ask the browser up front so the Connect
  // panel can say so before the first click instead of after a failed one.
  useEffect(() => {
    if (!env.brave) return;
    let gone = false;
    void probeBluetoothAvailability().then((availability) => {
      if (!gone) setBleAvailability(availability);
    });
    return () => {
      gone = true;
    };
  }, [env.brave]);

  return useMemo(
    () => ({
      support,
      bleSupport,
      host: env,
      bleAvailability,
      isMacOs,
      connectFailure,
      // A dismissed picker is a hint, not an error, so it never shows as error text.
      connectError: connectFailure && connectFailure.reason !== "picker-dismissed" ? connectFailure.detail : null,
      bridgeDetected,
      bridgeDevices,
      bridgeAccess,
      connecting,
      connectStage,
      connectPaused,
      emulatorOn,
      setEmulatorOn,
      connect,
      connectVia,
      connectPicked,
      cancelConnect,
      askingMac,
      lastChipset,
      known,
      canReconnect,
      reconnectLast,
      reconnecting,
      gaveUp,
      stopReconnecting,
    }),
    [
      support,
      bleSupport,
      env,
      bleAvailability,
      isMacOs,
      connectFailure,
      bridgeDetected,
      bridgeDevices,
      bridgeAccess,
      connecting,
      connectStage,
      connectPaused,
      emulatorOn,
      setEmulatorOn,
      connect,
      connectVia,
      connectPicked,
      cancelConnect,
      askingMac,
      lastChipset,
      known,
      canReconnect,
      reconnectLast,
      reconnecting,
      gaveUp,
      stopReconnecting,
    ],
  );
}
