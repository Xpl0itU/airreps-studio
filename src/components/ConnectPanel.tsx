import { useState } from "react";
import {
  Bluetooth,
  Check,
  ChevronDown,
  CircleHelp,
  Copy,
  Cpu,
  Fingerprint,
  HardDriveDownload,
  Headphones,
  Laptop,
  SlidersVertical,
  Smartphone,
  Terminal,
  TriangleAlert,
} from "lucide-react";
import { LOCAL_BRIDGE_INSTALL_CMD } from "../lib/bridge";
import { useSession } from "../session";
import { Button, ToggleRow } from "./ui";
import "./ConnectPanel.css";

const PILLARS = [
  {
    icon: HardDriveDownload,
    tone: "coral",
    title: "Firmware & iOS Popup",
    body: "Flash community builds like Ultra, restore the native iOS popup, and keep both buds in sync.",
  },
  {
    icon: SlidersVertical,
    tone: "teal",
    title: "10-Band Parametric EQ",
    body: "Sculpt sound live with a real-time curve, curated presets, shareable codes, and Huilian profiles.",
  },
  {
    icon: Headphones,
    tone: "hl",
    title: "ANC, Spatial & Gestures",
    body: "Tune noise control, wind filters, hearing assistance, head tracking, press timing, and call nods.",
  },
  {
    icon: Fingerprint,
    tone: "tb",
    title: "Identity & Live Battery",
    body: "Verify chipset and firmware, repair Bluetooth names on both buds, track charge, and export QC cards.",
  },
] as const;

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

export function ConnectPanel() {
  const {
    support,
    bleSupport,
    isMacOs,
    bridgeNeedsSetup,
    bridgeDevices,
    connect,
    connecting,
    connectError,
    setTab,
    emulatorOn,
    setEmulatorOn,
  } = useSession();
  const [copiedBridge, setCopiedBridge] = useState(false);
  const busy = connecting !== null;
  // With the emulator on, Connect needs no Web Serial support at all.
  const serialDisabled = (!support.supported && !emulatorOn) || busy;
  const bleDisabled = !bleSupport.supported || busy;

  const copyBridgeCmd = async () => {
    try {
      await navigator.clipboard.writeText(LOCAL_BRIDGE_INSTALL_CMD);
      setCopiedBridge(true);
      window.setTimeout(() => setCopiedBridge(false), 2000);
    } catch {
      // ignore clipboard errors
    }
  };

  const openFirmware = () => {
    setTab("firmware");
    requestAnimationFrame(() =>
      document.getElementById("studio-tools")?.scrollIntoView({
        behavior: "smooth",
      }),
    );
  };

  return (
    <section className="studio-start" aria-labelledby="studio-headline">
      <div className="studio-stage">
        <div className="studio-copy">
          <div className="studio-chip-pill" aria-label="Supported chipsets">
            <Cpu size={13} strokeWidth={1.8} className="studio-chip-icon" aria-hidden="true" />
            <span className="studio-chip-label">Supports</span>
            <span className="studio-chip-sep" aria-hidden="true" />
            <span className="studio-chip-names">
              <span>TigerBuilder</span>
              <span className="studio-chip-mid" aria-hidden="true">/</span>
              <span>Huilian</span>
              <span className="studio-chip-mid" aria-hidden="true">/</span>
              <span>HR</span>
            </span>
          </div>

          <h1 id="studio-headline">
            Your AirReps,
            <br />
            <span className="studio-headline-accent">fully unlocked.</span>
          </h1>

          <p>
            Flash custom firmware, dial in 10-band parametric EQ, tune ANC and
            gestures, and restore the iOS popup — straight from your browser.
          </p>

          <div className="studio-actions">
            <Button
              icon={Bluetooth}
              size="lg"
              className="studio-connect"
              loading={busy}
              disabled={serialDisabled}
              onClick={() => void connect("webserial")}
            >
              {busy
                ? "Connecting…"
                : emulatorOn
                  ? "Connect virtual earbuds"
                  : "Connect earbuds"}
            </Button>
            <Button
              icon={HardDriveDownload}
              size="lg"
              className="studio-secondary"
              disabled={busy}
              onClick={openFirmware}
            >
              Browse firmware
            </Button>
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

          <div className="studio-support">
            {emulatorOn ? (
              <span>
                <span className="studio-ready" />
                Emulator on · the virtual buds keep their state until you
                disconnect or reload the page
              </span>
            ) : support.supported ? (
              <span>
                <span className="studio-ready" />
                Ready in this browser · Zero installs, connects directly over
                Bluetooth
              </span>
            ) : (
              <span role="status">
                {window.isSecureContext
                  ? "Open Studio in Chrome or Edge on a computer to connect earbuds. Equalizer and Firmware work in any browser."
                  : support.reason}
              </span>
            )}
          </div>

          {connectError && (
            <div className="notice notice-bad mt-4" role="alert">
              <TriangleAlert size={17} className="mt-0.5 flex-none" />
              <div className="min-w-0 flex-1">
                <div className="font-medium">Couldn’t connect</div>
                <div className="mt-0.5 text-[13px] break-words whitespace-pre-line">
                  {connectError}
                </div>
                {(bleSupport.supported || isMacOs) && (
                  <div className="mt-3 border-t border-white/10 pt-2.5">
                    <div className="flex flex-wrap items-center gap-2">
                      {bleSupport.supported && (
                        <Button
                          size="sm"
                          variant="secondary"
                          icon={Bluetooth}
                          loading={connecting === "ble"}
                          disabled={bleDisabled}
                          onClick={() => void connect("webbluetooth")}
                        >
                          {connecting === "ble"
                            ? "Connecting via BLE…"
                            : "Try Connect via BLE (Beta)"}
                        </Button>
                      )}
                      {isMacOs && (
                        <Button
                          size="sm"
                          variant="secondary"
                          icon={Terminal}
                          loading={connecting === "bridge"}
                          disabled={busy}
                          onClick={() => void connect("bridge")}
                        >
                          {connecting === "bridge"
                            ? "Connecting via Bridge…"
                            : "Connect via macOS Bridge"}
                        </Button>
                      )}
                    </div>
                    <p className="mt-1.5 text-[12px] text-ink-3">
                      {isMacOs
                        ? "On macOS, try BLE (Beta) first (for Airoha AB1562AE & Huilian 0xFFF0), or use the lightweight macOS Bridge for Pro 2 V5.2 TB (#1) and V5.4 Huilian (#6)."
                        : "BLE (Beta) fallback for Airoha AB1562AE and Huilian 0xFFF0 earbuds. Open the case in pairing mode so Chrome’s BLE picker can see them."}
                    </p>
                  </div>
                )}
              </div>
            </div>
          )}

          {bridgeNeedsSetup && (
            <div className="notice mt-4" role="status">
              <Terminal size={17} className="mt-0.5 flex-none" />
              <div className="min-w-0 flex-1">
                <div className="font-medium">Start the AirReps macOS Bridge</div>
                <p className="mt-0.5 text-[12.5px] text-ink-2">
                  macOS blocks browsers from overriding Huilian’s RFCOMM channel
                  (#6) or attaching to already-connected AB1562AE BLE earbuds
                  (#1). Run this one-liner in Terminal (runs locally on{" "}
                  <code>127.0.0.1</code> only), then click Connect:
                </p>
                <div className="mt-2 rounded-lg border border-white/10 bg-black/35 px-2.5 py-2 font-mono text-[11.5px] break-all text-ink-1 select-all">
                  {LOCAL_BRIDGE_INSTALL_CMD}
                </div>
                <div className="mt-2.5 flex flex-wrap items-center gap-2">
                  <Button
                    size="sm"
                    variant="secondary"
                    icon={copiedBridge ? Check : Copy}
                    onClick={() => void copyBridgeCmd()}
                  >
                    {copiedBridge ? "Copied command" : "Copy command"}
                  </Button>
                  <Button
                    size="sm"
                    icon={Bluetooth}
                    loading={connecting === "bridge"}
                    disabled={busy}
                    onClick={() => void connect("bridge")}
                  >
                    {connecting === "bridge"
                      ? "Connecting…"
                      : "Retry macOS Bridge"}
                  </Button>
                </div>
              </div>
            </div>
          )}

          {bridgeDevices.length > 1 && (
            <div className="notice mt-4" role="region" aria-label="Select earbuds from macOS Bridge">
              <Bluetooth size={17} className="mt-0.5 flex-none" />
              <div className="min-w-0 flex-1">
                <div className="font-medium">Choose earbuds from macOS Bridge</div>
                <div className="mt-2 flex flex-wrap gap-2">
                  {bridgeDevices.map((dev) => (
                    <Button
                      key={dev.id}
                      size="sm"
                      variant="secondary"
                      disabled={busy}
                      onClick={() =>
                        void connect("bridge", { bridgeDeviceId: dev.id })
                      }
                    >
                      {dev.name} · {dev.detail}
                    </Button>
                  ))}
                </div>
              </div>
            </div>
          )}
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

      <section className="studio-pillars" aria-label="Key capabilities">
        {PILLARS.map(({ icon: Icon, tone, title, body }) => (
          <article key={title} className="studio-pillar">
            <span className={`studio-pillar-icon studio-tone-${tone}`}>
              <Icon size={18} strokeWidth={1.75} />
            </span>
            <h2>{title}</h2>
            <p>{body}</p>
          </article>
        ))}
      </section>

      <section className="studio-setup" aria-labelledby="setup-heading">
        <div className="studio-setup-head">
          <h2 id="setup-heading">Before you connect</h2>
          <details>
            <summary>
              <CircleHelp size={15} /> Can’t find your earbuds?{" "}
              <ChevronDown size={14} />
            </summary>
            <div className="studio-help-body">
              <p>
                Choose your paired earbuds in the browser prompt. Studio
                automatically detects TigerBuilder, Huilian and HR. If you have
                a TigerBuilder pair, you can narrow down the device list — or
                try BLE GATT (Beta) on macOS if an older AB1562AE unit fails to
                open RFCOMM channel 1.
              </p>
              <div className="flex flex-wrap items-center gap-2">
                <button
                  type="button"
                  disabled={serialDisabled}
                  onClick={() => void connect("webserial", { target: "airoha" })}
                >
                  Filter TigerBuilder only
                </button>
                {bleSupport.supported && (
                  <button
                    type="button"
                    disabled={bleDisabled}
                    onClick={() => void connect("webbluetooth")}
                  >
                    {connecting === "ble"
                      ? "Connecting via BLE…"
                      : "Connect via BLE (Beta)"}
                  </button>
                )}
                {isMacOs && (
                  <button
                    type="button"
                    disabled={busy}
                    onClick={() => void connect("bridge")}
                  >
                    {connecting === "bridge"
                      ? "Connecting via Bridge…"
                      : "Connect via macOS Bridge"}
                  </button>
                )}
              </div>
              {bleSupport.supported && (
                <p className="mt-2 text-[12px] text-ink-3">
                  BLE tip (macOS): disconnect your buds in Bluetooth settings
                  (or open the lid in pairing mode) so they show up in Chrome’s
                  BLE picker.
                </p>
              )}
            </div>
          </details>
        </div>
        <ol>
          <li>
            <Laptop />
            <div>
              <h3>Pair with your computer</h3>
              <p>Connect your earbuds in Bluetooth settings first.</p>
            </div>
          </li>
          <li>
            <Headphones />
            <div>
              <h3>Take both earbuds out</h3>
              <p>Keep both buds awake and linked together.</p>
            </div>
          </li>
          <li>
            <Smartphone />
            <div>
              <h3>Close the companion app</h3>
              <p>Quit FlyCC, StarFun or BullSuper on your phone.</p>
            </div>
          </li>
        </ol>
      </section>
    </section>
  );
}
