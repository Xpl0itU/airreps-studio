/**
 * In-Studio emulator toggle.
 *
 * When the maintainer turns the emulator ON (Connect panel switch, persisted
 * in localStorage), Studio's Connect flow talks to the emulator's
 * VirtualTbDevice (emulator/virtualDevice.ts) — a stateful RACE endpoint
 * implementing the same ByteTransport interface as the real transports —
 * instead of Web Bluetooth / Web Serial. When OFF (the default), behaviour
 * is exactly the upstream behaviour: real transports only.
 *
 * Safety: this is a virtual device only. Enabling it never opens a real
 * Bluetooth/serial path, and the real paths are never touched while it is
 * on — consistent with the project's emulator-first rule.
 */
import type { ByteTransport } from "./race";
import { VirtualTbDevice } from "../../emulator/virtualDevice";
import { readStore, writeStore } from "../util";

export const EMULATOR_STORE_KEY = "airreps.emulator";

/** The emulator is OFF unless the stored flag is exactly "1" (default off). */
export function readEmulatorEnabled(): boolean {
  return readStore(EMULATOR_STORE_KEY) === "1";
}

export function writeEmulatorEnabled(on: boolean): void {
  writeStore(EMULATOR_STORE_KEY, on ? "1" : "0");
}

export type RealConnectKind = "webserial" | "webbluetooth" | "bridge" | "demo";
export type EffectiveConnectKind = RealConnectKind | "emulator";

/**
 * Which transport a Connect request should actually use. The emulator, when
 * enabled, replaces the real transports; the hidden `?demo=` flow is a
 * separate QA path and is never rerouted.
 */
export function selectConnectKind(
  requested: RealConnectKind,
  emulatorOn: boolean,
): EffectiveConnectKind {
  if (requested === "demo") return "demo";
  return emulatorOn ? "emulator" : requested;
}

/** A fresh virtual TigerBuilder device (state persists across its own simulated reboots). */
export function createEmulatorTransport(): ByteTransport {
  return new VirtualTbDevice();
}
