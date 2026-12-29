/**
 * From a click to a session: open the link, find out which chipset answers on it, read the
 * earbuds. Knows nothing about React or about what happens on a failure.
 */
import { BluetrumClient, tryReadBluetrumBleDeviceInfo } from "../lib/bluetrum";
import { LocalBridgeTransport } from "../lib/bridge";
import { ConnectError, detectHostOs, type SerialEntry } from "../lib/connectGuidance";
import { ECHO_NOTE, EchoWatch, describeBridgeEndpoint } from "../lib/connectTrace";
import { HrClient } from "../lib/hr";
import { HuilianClient } from "../lib/huilian";
import { PeqController, detectPeqChipFamily } from "../lib/peq";
import { RACE_CMD, RACE_TYPE_REQUEST, RACE_TYPE_RESPONSE, RaceClient, buildRaceFrame, type ByteTransport } from "../lib/race";
import {
  WebBluetoothRaceTransport,
  WebSerialTransport,
  pickedDeviceNote,
  type BleDevice,
  type BleScanMode,
  type SerialWay,
} from "../lib/transport";
import { YfyDevice } from "../lib/yfy";
import { rememberMaxLayout } from "../maxLayoutStore";
import { fetchPart } from "../platform/fetchPart";
import type { Chipset, DemoProfile, LogEntry, Session } from "../session";
import type { BridgeEntryKind } from "./known";

/** `choosing`: the browser's list is open. `opening`: on the way to the earbuds. `reading`: they are there. */
export type ConnectStage = "choosing" | "opening" | "reading";

export type OpenRequest = { id: number } & (
  | { kind: "demo"; profile: DemoProfile }
  /** The fork's in-Studio emulator: a virtual TigerBuilder device, no real hardware. */
  | { kind: "emulator" }
  /** `way` goes back to an entry the browser already allows, without its list. */
  | { kind: "webserial"; tbOnly?: boolean; way?: SerialWay }
  | { kind: "webbluetooth"; scan?: BleScanMode; device?: BleDevice }
  | { kind: "bridge"; deviceId: string; connectTimeoutMs?: number }
);

export interface OpenHooks {
  signal?: AbortSignal;
  /** Settles when an earlier attempt has let go of the earbuds. Only one can hold them. */
  free?: Promise<unknown>;
  onLog(entry: LogEntry): void;
  onStage(stage: ConnectStage): void;
  onBlePicked(device: BleDevice): void;
  /** Something worth having in a problem report. */
  onNote(tag: string, text: string): void;
}

/** How far an attempt got. Filled in along the way, so it also explains a failure. */
export interface OpenTrace {
  linkOpened: boolean;
  /** Bluetooth LE: when the earbuds were picked, in `performance.now()` time. */
  pickedAt?: number;
  serialEntry?: SerialEntry;
  echo?: boolean;
  /** An Airoha chip answered, but not the way TigerBuilder earbuds do. */
  otherAiroha?: boolean;
}

export interface Opened {
  session: Session;
  transport: ByteTransport;
  /** The way back to this entry while the page is open. */
  way?: SerialWay;
  service?: string;
  bridgeEntry?: BridgeEntryKind;
}

export const CHIPSET_NAME: Record<Chipset, string> = {
  yfy: "TigerBuilder (Airoha)",
  huilian: "Huilian (StarFun)",
  hr: "HR (BullSuper)",
  bluetrum: "Bluetrum",
};

/**
 * Borrow a shared byte transport for one protocol probe. `release()` drops every
 * listener the probing client registered without closing the underlying port, so a
 * failed TigerBuilder (RACE) probe can hand the same open port to the Huilian client
 * (or vice versa) without a second device prompt.
 */
class LeasedTransport implements ByteTransport {
  readonly kind: ByteTransport["kind"];
  readonly name: string;
  private offs = new Set<() => void>();

  constructor(
    private readonly inner: ByteTransport,
    private readonly echo: EchoWatch,
  ) {
    this.kind = inner.kind;
    this.name = inner.name;
    this.track(inner.onData((chunk) => echo.noteReceived(chunk)));
  }

  get connected(): boolean {
    return this.inner.connected;
  }

  private track(off: () => void): () => void {
    this.offs.add(off);
    return () => {
      off();
      this.offs.delete(off);
    };
  }

  onData(cb: (chunk: Uint8Array) => void): () => void {
    return this.track(this.inner.onData(cb));
  }

  onDisconnect(cb: () => void): () => void {
    return this.track(this.inner.onDisconnect(cb));
  }

  write(data: Uint8Array): Promise<void> {
    this.echo.noteSent(data);
    return this.inner.write(data);
  }

  release(): void {
    for (const off of this.offs) off();
    this.offs.clear();
  }

  close(): Promise<void> {
    this.release();
    return this.inner.close();
  }
}

/**
 * The English log line when a port opened but none of the four chipsets answered its handshake.
 * Includes the macOS IOBluetooth SL_SPP cause when a standard SPP (0x1101) port timed out on
 * macOS (Issue #6), and points Mac users at the Bridge rather than at another operating system.
 */
export function formatAutoHandshakeError(
  hint: SerialEntry,
  failures: string[],
  isMac = detectHostOs() === "macos",
): string {
  const macSppNote =
    isMac && hint === "spp"
      ? " On macOS, IOBluetooth misreads Huilian’s SL_SPP SDP record (opening RFCOMM channel 1 / Handsfree instead of channel 3), causing all handshakes to time out. Connect via macOS Bridge opens the right channel."
      : "";
  return (
    "These earbuds didn’t answer the TigerBuilder (YFY), Huilian (StarFun), HR (BullSuper) or Bluetrum handshake, so nothing was modified." +
    macSppNote +
    (failures.length ? `\n${failures.join("\n")}` : "")
  );
}

/** The earbuds went away while Studio was still reading them, whatever the client made of that. */
export function linkDropped(details: readonly string[] = []): ConnectError {
  return new ConnectError(
    "link-dropped",
    "connect2.droppedSummary",
    {},
    ["The Bluetooth link dropped before the earbuds were read.", ...details].join("\n"),
  );
}

const messageOf = (e: unknown) => (e instanceof Error ? e.message : String(e));

export interface PnpHint {
  vendorId?: number | null;
  productId?: number | null;
  modelNumber?: string | null;
}

/** What an Airoha chip that is not from TigerBuilder says about itself, for the report. All read-only. */
async function describeAiroha(transport: ByteTransport): Promise<string> {
  const race = new RaceClient(transport);
  const sdk = await race.getSdkVersion();
  const build = await race.getBuildInfo();
  const version = await race.getFotaVersion1562();
  const maker = await race.getFotaAeInfo1562();
  const said = [sdk, ...build, version, maker?.companyName, maker?.moduleName].filter(Boolean);
  return `An Airoha chip answers here, but not as TigerBuilder does. It says: ${said.join(" | ") || "nothing else"}`;
}

type Handshake = (transport: ByteTransport, name: string, pnp?: PnpHint) => Promise<Session>;

/** The handshake and first full read of every chipset, for one attempt. */
function handshakes(req: OpenRequest, onLog: OpenHooks["onLog"], trace: OpenTrace): Record<Chipset, Handshake> {
  const base = {
    id: req.id,
    kind: req.kind,
    demoProfile: req.kind === "demo" ? req.profile : null,
    connectedAt: Date.now(),
  };
  const direction = (dir: "TX" | "RX") => (dir === "TX" ? "tx" : "rx");
  return {
    yfy: async (transport, name) => {
      const race = new RaceClient(transport);
      race.onLog((e) => onLog({ ...e, proto: "race" }));
      const yfy = new YfyDevice(race);
      // An empty answer to TigerBuilder's own command: the chip reads the question but has no use for it.
      // TigerBuilder earbuds never send one, so it means the same when it comes late.
      let refused = false;
      const stopListening = race.onFrame(
        (f) => (refused ||= f.cmd === RACE_CMD.YFY_VENDOR && f.type === RACE_TYPE_RESPONSE && f.payload.length === 0),
      );
      const { info, settings } = await yfy
        .handshakeAndRead()
        .catch((e: unknown) => {
          if (refused && !yfy.isVerifiedYfy) trace.otherAiroha = true;
          throw e;
        })
        .finally(stopListening);
      const chip = detectPeqChipFamily([info.sdkVersion ?? "", ...info.buildInfo].join(" "));
      return { ...base, chipset: "yfy", transportName: name, race, yfy, peq: new PeqController(race, chip), info, settings };
    },
    huilian: async (transport, name) => {
      const hl = new HuilianClient(transport);
      hl.onLog((e) =>
        onLog({ ts: e.ts, dir: direction(e.dir), cmd: e.cmd ? parseInt(e.cmd, 16) : 0, type: 0, hex: e.hex, proto: "huilian" }),
      );
      const { info, settings } = await hl.handshakeAndRead();
      return { ...base, chipset: "huilian", transportName: name, hl, info, settings };
    },
    hr: async (transport, name) => {
      const hr = new HrClient(transport);
      hr.onLog((e) => onLog({ ts: e.ts, dir: direction(e.dir), cmd: 0x4154, type: 0, hex: e.hex, proto: "hr" }));
      const { info, settings } = await hr.handshakeAndRead();
      return { ...base, chipset: "hr", transportName: name, hr, info, settings };
    },
    bluetrum: async (transport, name, pnp) => {
      const bt = new BluetrumClient(transport);
      bt.onLog((e) => onLog({ ts: e.ts, dir: direction(e.dir), cmd: 0x4551, type: 0, hex: e.hex, proto: "bluetrum" }));
      const { info, settings } = await bt.handshakeAndRead();
      const apple = pnp?.vendorId === undefined || pnp.vendorId === null || pnp.vendorId === 0x004c;
      let appleProductId = apple ? (pnp?.productId ?? null) : null;
      let modelNumber = pnp?.modelNumber ?? null;
      // On Web Serial (no SDP PnP), silently check already-permitted BLE 0x180A devices (zero prompts).
      if (appleProductId === null && modelNumber === null && req.kind === "webserial") {
        const ble = await tryReadBluetrumBleDeviceInfo(700);
        appleProductId = ble?.appleProductId ?? null;
        modelNumber = ble?.modelNumber ?? null;
      }
      return { ...base, chipset: "bluetrum", transportName: name, bt, info: { ...info, appleProductId, modelNumber }, settings };
    },
  };
}

/** Try one chipset after the other on the same link until one answers. */
async function detectChipset(
  transport: ByteTransport,
  order: readonly Chipset[],
  open: (chip: Chipset, lease: ByteTransport) => Promise<Session>,
  trace: OpenTrace,
  nobody: (failures: string[]) => string,
): Promise<Session> {
  const failures: string[] = [];
  const echo = new EchoWatch();
  for (const chip of order) {
    const lease = new LeasedTransport(transport, echo);
    try {
      return await open(chip, lease);
    } catch (e) {
      lease.release();
      failures.push(`${CHIPSET_NAME[chip]}: ${messageOf(e)}`);
      // Silence after a drop says nothing about the entry or the chip.
      if (!transport.connected) throw linkDropped(failures);
    }
  }
  trace.echo = echo.echoing;
  if (trace.echo) failures.unshift(ECHO_NOTE);
  // Only now: HR earbuds have an Airoha chip too, and should not wait for this.
  if (trace.otherAiroha) failures.push(await describeAiroha(transport));
  const details = failures.join("\n");
  throw new ConnectError("handshake", "connect2.errHandshake", { details }, nobody(failures));
}

const SERIAL_NAMES: Record<Chipset, string> = {
  yfy: "Bluetooth RFCOMM · Airoha RACE",
  huilian: "Bluetooth SPP · StarFun 0xC0",
  hr: "Bluetooth SPP · BullSuper AT",
  bluetrum: "Bluetooth SPP · Bluetrum",
};

const BLE_NAMES = {
  yfy: "Bluetooth LE GATT · Airoha RACE (Beta)",
  hr: "Bluetooth LE GATT · BullSuper AT (Beta)",
};

/**
 * HR earbuds have the Airoha entry over Bluetooth LE too, but stay silent as TigerBuilder. Everywhere
 * else they connect over serial. An iPhone has only this one, so ask for HR on it as well, and note
 * for reports whether anything answers there at all.
 */
async function askIphoneLink(
  transport: ByteTransport,
  chips: Record<Chipset, Handshake>,
  trace: OpenTrace,
  onNote: OpenHooks["onNote"],
): Promise<Session> {
  const order = ["yfy", "hr"] as const;
  const open = (chip: Chipset, lease: ByteTransport) => chips[chip](lease, BLE_NAMES[chip as "yfy" | "hr"]);
  try {
    return await detectChipset(transport, order, open, trace, (failures) => failures.join("\n"));
  } catch (e) {
    if (transport.connected) {
      const answer = await new RaceClient(transport)
        .request(buildRaceFrame(RACE_CMD.GET_AUDIO_CHANNEL), (f) => f.cmd === RACE_CMD.GET_AUDIO_CHANNEL && f.type !== RACE_TYPE_REQUEST, 1000)
        .catch(() => null);
      if (!transport.connected) throw linkDropped([messageOf(e)]);
      onNote("connect.ble", answer ? "The Airoha entry answers a standard question." : "The Airoha entry stays silent.");
    }
    throw e;
  }
}

const SPP_ORDER: readonly Chipset[] = ["huilian", "hr", "bluetrum", "yfy"];
const AIROHA_ORDER: readonly Chipset[] = ["yfy", "huilian", "hr", "bluetrum"];

/** The link that carries an attempt, and how to read the earbuds on it. */
interface Link extends Omit<Opened, "session"> {
  read(): Promise<Session>;
  /** For the log: which way in, without anything that identifies the earbuds. */
  label: string;
}

async function openLink(req: OpenRequest, hooks: OpenHooks, trace: OpenTrace): Promise<Link> {
  const chips = handshakes(req, hooks.onLog, trace);
  /** The list is gone, now Studio needs the earbuds for itself. */
  const pickedUp = async () => {
    hooks.onStage("opening");
    await hooks.free;
    hooks.signal?.throwIfAborted();
  };
  switch (req.kind) {
    case "demo": {
      const { demoEarbuds } = await fetchPart(() => import("./demoEarbuds"));
      const { transport, chip, pnp } = demoEarbuds(req.profile);
      return { transport, label: "demo", read: () => chips[chip](transport, transport.name, pnp) };
    }
    case "emulator": {
      const { createEmulatorTransport } = await fetchPart(() => import("../lib/emulator"));
      const transport = createEmulatorTransport();
      return { transport, label: "emulator", read: () => chips.yfy(transport, transport.name) };
    }
    case "webbluetooth": {
      if (!req.device) hooks.onStage("choosing");
      const transport = await WebBluetoothRaceTransport.connect({
        scan: req.scan,
        device: req.device,
        signal: hooks.signal,
        onNote: (note) => hooks.onNote("connect.ble", note),
        onPicked: (device) => {
          trace.pickedAt = performance.now();
          hooks.onBlePicked(device);
          hooks.onNote("connect.picked", pickedDeviceNote(device.name));
          return pickedUp();
        },
      });
      return {
        transport,
        label: `ble ${transport.protocol}`,
        read: () => {
          if (transport.protocol === "huilian") {
            return chips.huilian(transport, "Bluetooth LE GATT · StarFun 0xC0 (Beta)");
          }
          if (detectHostOs() !== "ios") return chips.yfy(transport, BLE_NAMES.yfy);
          return askIphoneLink(transport, chips, trace, hooks.onNote);
        },
      };
    }
    case "bridge": {
      await pickedUp();
      const transport = await LocalBridgeTransport.connect({
        deviceId: req.deviceId,
        connectTimeoutMs: req.connectTimeoutMs,
        signal: hooks.signal,
        onNote: (note) => hooks.onNote("bridge", note),
      });
      const { name, mode, protocol, channel, pnpVendorId, pnpProductId } = transport;
      const read = (chip: Chipset, over: ByteTransport) =>
        chips[chip](over, name, { vendorId: pnpVendorId, productId: pnpProductId });
      return {
        transport,
        bridgeEntry: { mode, protocol, channel },
        label: `bridge ${describeBridgeEndpoint(transport)}`,
        read: () =>
          protocol === "spp"
            ? detectChipset(transport, SPP_ORDER, read, trace, (failures) =>
                [
                  "Connected through macOS Bridge, but these earbuds didn’t answer Huilian (StarFun), HR (BullSuper), Bluetrum, or TigerBuilder (YFY).",
                  ...failures,
                ].join("\n"),
              )
            : read(protocol === "huilian" ? "huilian" : "yfy", transport),
      };
    }
    case "webserial": {
      let transport: WebSerialTransport;
      let hint: SerialEntry = "airoha";
      if (req.way) {
        await pickedUp();
        ({ transport, hint } = await req.way.open());
      } else {
        hooks.onStage("choosing");
        if (req.tbOnly) transport = await WebSerialTransport.connect({ onPicked: pickedUp });
        else ({ transport, hint } = await WebSerialTransport.connectAuto({ onPicked: pickedUp }));
      }
      trace.serialEntry = hint;
      return {
        transport,
        way: transport.way,
        service: transport.serviceId ?? undefined,
        label: `serial ${hint} entry`,
        read: () =>
          req.tbOnly
            ? chips.yfy(transport, SERIAL_NAMES.yfy)
            : detectChipset(
                transport,
                hint === "spp" ? SPP_ORDER : AIROHA_ORDER,
                (chip, lease) => chips[chip](lease, SERIAL_NAMES[chip]),
                trace,
                (failures) => formatAutoHandshakeError(hint, failures),
              ),
      };
    }
  }
}

/**
 * Opens the link, runs the handshake and reads the earbuds. Leaves nothing open when it throws.
 * A link that dropped on the way is always reported as that: the clients can finish reading on a
 * dead link, with every value missing.
 */
export async function openEarbuds(req: OpenRequest, hooks: OpenHooks, trace: OpenTrace): Promise<Opened> {
  const { signal } = hooks;
  const startedAt = performance.now();
  const { read, label, ...opened } = await openLink(req, hooks, trace);
  const { transport } = opened;
  trace.linkOpened = true;
  let close: (() => Promise<void>) | null = () => transport.close();
  const abandon = () => void close?.();
  if (signal?.aborted) abandon();
  else signal?.addEventListener("abort", abandon);
  try {
    if (req.kind !== "demo") {
      hooks.onStage("reading");
      hooks.onNote("connect.opened", `${label} after ${Math.round(performance.now() - startedAt)} ms`);
    }
    const session = await read().catch((e: unknown) => {
      throw e instanceof ConnectError || transport.connected ? e : linkDropped([messageOf(e)]);
    });
    if (!transport.connected) throw linkDropped();
    // A dedicated diagnostic link only. Complete before exposing the session so a
    // report opened immediately includes this connection's result. No auto-submit.
    const { search } = window.location;
    if (req.kind !== "demo" && session.chipset === "yfy" && new URLSearchParams(search).has("tester")) {
      const { inspectH22Layout, wantsH22Layout } = await fetchPart(() => import("../lib/maxLayout"));
      if (wantsH22Layout(search, session.info)) {
        // inspectH22Layout owns cleanup on failure. Do not await a stalled
        // transport close a second time in the connection error handler.
        close = null;
        const layout = await inspectH22Layout(session.race, session.info.firmwareVersion);
        close = () => transport.close();
        if (!transport.connected) throw linkDropped();
        rememberMaxLayout(req.id, layout);
      }
    }
    return { ...opened, session };
  } catch (e) {
    await close?.().catch(() => {});
    throw e;
  } finally {
    signal?.removeEventListener("abort", abandon);
  }
}
