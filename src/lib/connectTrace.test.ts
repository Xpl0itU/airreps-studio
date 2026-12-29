import { describe, expect, it } from "vitest";
import type { BridgeDeviceInfo } from "./bridge";
import { EchoWatch, describeBridgeProbe } from "./connectTrace";

const bytes = (hex: string) =>
  Uint8Array.from(hex.match(/../g) ?? [], (h) => parseInt(h, 16));

describe("describeBridgeProbe", () => {
  it("lists the kind and channel of each entry, never the name or address", () => {
    const base = { connected: true, detail: "", name: "Someone’s AirPods" };
    const devices: BridgeDeviceInfo[] = [
      { ...base, id: "rfcomm:02-00-00-00-00-01:3:spp", mode: "rfcomm", protocol: "spp", channel: 3, address: "02-00-00-00-00-01" },
      { ...base, id: "ble:0", mode: "ble", protocol: "airoha", channel: null, address: null },
    ];
    const old = { bluetooth: "unknown", away: 0, noEntry: 0 } as const;
    const text = describeBridgeProbe({ ...old, version: "1.10.4", devices });
    expect(text).toBe("v1.10.4, entries: rfcomm spp ch 3; ble airoha");
    expect(describeBridgeProbe({ ...old, version: "1.14.1", devices: [] })).toBe("v1.14.1, entries: none");
    expect(describeBridgeProbe({ version: "1.15.0", devices: [], bluetooth: "on", away: 1, noEntry: 0 })).toBe(
      "v1.15.0, entries: none, Bluetooth on, 1 paired elsewhere, 0 connected without an entry",
    );
  });
});

describe("EchoWatch", () => {
  const request = bytes("055a0900002109444556494345");

  it("spots a channel that repeats every frame, however the bytes are split", () => {
    const watch = new EchoWatch();
    watch.noteSent(bytes("41542b43420d0a"));
    watch.noteReceived(bytes("41542b"));
    expect(watch.echoing).toBe(false);
    watch.noteReceived(bytes("43420d0a"));
    watch.noteSent(request);
    watch.noteReceived(request);
    expect(watch.echoing).toBe(true);
  });

  it("does not mistake silence, an answer, or an answer after an echo for an echo", () => {
    const silent = new EchoWatch();
    silent.noteSent(request);
    expect(silent.echoing).toBe(false);

    const answered = new EchoWatch();
    answered.noteSent(request);
    answered.noteReceived(bytes("055b0900002109444556494345"));
    expect(answered.echoing).toBe(false);

    const echoThenAnswer = new EchoWatch();
    echoThenAnswer.noteSent(request);
    echoThenAnswer.noteReceived(request);
    echoThenAnswer.noteReceived(bytes("4f4b0d0a"));
    expect(echoThenAnswer.echoing).toBe(false);
  });
});
