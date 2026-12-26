import { describe, expect, it } from "vitest";
import { ConnectError } from "../lib/connectGuidance";
import { BleTimeoutError } from "../lib/transport";
import { failureReason, type AttemptFacts } from "./failureReason";

const closed = new DOMException("User cancelled the requestDevice() chooser.", "NotFoundError");
const bluefyClosed = new ConnectError("ble-nothing-found", "connect2.errBleListClosed", { code: "2" });
const refused = new ConnectError("ble-connect", "connect2.errBleConnect", { error: "Bluefy code 2" });
const dropped = new ConnectError("ble-connect", "connect2.errBleDropped");
const timedOut = new BleTimeoutError("ble-connect", "connect2.errBleTimeout", { seconds: 60 });

const facts = (over: Partial<AttemptFacts> = {}): AttemptFacts => ({
  os: "ios",
  ms: 8_000,
  sincePickMs: 400,
  gaveUpBefore: true,
  ...over,
});

describe("failureReason", () => {
  // Times from problem reports: lists that nobody saw ended after 3 to 70 ms, the next one after 746 ms.
  it.each([
    [3, "ios-list-never-opened"],
    [70, "ios-list-never-opened"],
    [746, "ble-nothing-found"],
  ])("tells an iPhone list that never opened from a closed one (%i ms)", (ms, reason) => {
    expect(failureReason(bluefyClosed, false, facts({ ms }))).toBe(reason);
  });

  it("does the same elsewhere, except on a Mac", () => {
    expect(failureReason(closed, false, facts({ os: "android", ms: 40 }))).toBe("picker-not-shown");
    expect(failureReason(closed, false, facts({ os: "windows", ms: 2_000 }))).toBe("picker-dismissed");
    expect(failureReason(closed, false, facts({ os: "macos", ms: 40 }))).toBe("picker-dismissed");
  });

  it("blames Bluefy only for a refusal at once, after a try that was given up", () => {
    expect(failureReason(refused, false, facts())).toBe("ble-refused");
    expect(failureReason(refused, false, facts({ gaveUpBefore: false }))).toBe("ble-connect");
    expect(failureReason(refused, false, facts({ sincePickMs: 20_000 }))).toBe("ble-connect");
    expect(failureReason(refused, false, facts({ os: "android" }))).toBe("ble-connect");
    expect(failureReason(dropped, false, facts())).toBe("ble-connect");
    expect(failureReason(timedOut, false, facts())).toBe("ble-connect");
  });
});
