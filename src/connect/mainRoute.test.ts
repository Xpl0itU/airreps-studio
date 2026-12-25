import { describe, expect, it } from "vitest";
import type { KnownEarbuds } from "./known";
import { needsBridge, routeFor } from "./macRoute";
import { mainRoute, type MainRouteInput } from "./mainRoute";

const known: KnownEarbuds = {
  chipset: "yfy",
  via: "webserial",
  name: "AirPods Pro 3 V7 TB",
  headset: false,
  icon: "./buds/airpods-pro.svg",
};

function route(over: Partial<MainRouteInput>) {
  return mainRoute({
    os: "windows",
    serial: true,
    ble: true,
    bridgeRunning: false,
    known: null,
    canReconnect: false,
    macRoute: null,
    ...over,
  });
}

describe("mainRoute", () => {
  it("opens the list that works on each device", () => {
    expect(route({ os: "windows" })).toBe("webserial");
    expect(route({ os: "android" })).toBe("webserial");
    expect(route({ os: "android", serial: false })).toBe("webbluetooth");
    expect(route({ os: "ios", serial: false })).toBe("webbluetooth");
    expect(route({ os: "ios", serial: false, ble: false })).toBe("get-bluefy");
    expect(route({ os: "linux", serial: false, ble: false })).toBe("none");
  });

  it("asks on a Mac only until something is known about the way in", () => {
    expect(route({ os: "macos" })).toBe("mac-question");
    expect(route({ os: "macos", bridgeRunning: true })).toBe("bridge");
    expect(route({ os: "macos", macRoute: "bridge" })).toBe("bridge");
    expect(route({ os: "macos", macRoute: "webserial" })).toBe("webserial");
    // Safari has neither API, and a page there can't reach the Bridge.
    expect(route({ os: "macos", serial: false, ble: false })).toBe("none");
  });

  it("goes straight back to known earbuds, but only while the browser allows them", () => {
    expect(route({ known, canReconnect: true })).toBe("reconnect");
    expect(route({ known, canReconnect: false })).toBe("webserial");
    expect(route({ os: "macos", known, canReconnect: true, bridgeRunning: true })).toBe("reconnect");
  });
});

describe("the way in on a Mac", () => {
  it("starts AirPods Pro in the browser and everything else over the Bridge", () => {
    expect(routeFor("pro")).toBe("webserial");
    for (const earbuds of ["max", "other", "unsure"] as const) expect(routeFor(earbuds), earbuds).toBe("bridge");
  });

  it("switches to the Bridge for good only after a failure that is macOS's doing", () => {
    expect(needsBridge("port-open", false)).toBe(true);
    expect(needsBridge("handshake", false)).toBe(true);
    expect(needsBridge("picker-dismissed", false)).toBe(false);
    expect(needsBridge("link-dropped", false)).toBe(false);
    // On another device right now. The browser reached them before, so it can again.
    expect(needsBridge("earbuds-away", true)).toBe(false);
    expect(needsBridge("earbuds-away", false)).toBe(true);
  });
});
