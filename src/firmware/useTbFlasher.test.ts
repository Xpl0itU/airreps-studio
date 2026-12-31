import { beforeAll, beforeEach, describe, expect, it, vi } from "vitest";
import { buildDemoFotaPackage } from "../demoFota";
import type { DeviceInfo } from "../lib/yfy";
import type { Session } from "../session";
import { mountHook } from "../testing/mountHook";
import { useTbFlasher } from "./useTbFlasher";

/**
 * PF-3 wiring proof: the readiness legs must fire from this hook's own call to
 * `planYfyFlash`, not only in flashGates' unit tests. The session is a stub; the
 * package is the real demo package (version V310.1.865.10.PATCH-DEMO), loaded
 * through the hook's own `loadFiles`.
 */

const studio = vi.hoisted(() => ({
  session: null as unknown,
  toast: () => {},
  fotaLock: false,
  setFotaLock: () => {},
  expectRestart: () => {},
  patchInfo: () => {},
  act: async (_name: string, work: () => Promise<void>) => work(),
  pending: {} as Record<string, unknown>,
}));
vi.mock("../session", () => ({ useSession: () => studio }));
vi.mock("./useMakerServer", () => ({
  useMakerServer: () => ({
    name: "FlyCC",
    canAsk: false,
    address: null,
    raw: null,
    asking: false,
    answer: null,
    problem: null,
    downloading: null,
    ask: async () => {},
    download: async () => false,
  }),
}));
vi.mock("./useMaxLayout", () => ({
  useMaxLayout: () => ({
    target: null,
    checking: false,
    result: null,
    error: null,
    optIn: false,
    setOptIn: () => {},
    check: async () => {},
  }),
}));

const info = (patch: Partial<DeviceInfo>): DeviceInfo =>
  ({
    compatible: true,
    firmwareVersion: "V310.1.865.8",
    sdkVersion: null,
    buildInfo: [],
    modelNumber: null,
    bluetoothName: "AirPods Pro",
    nameMismatch: false,
    serial: null,
    serialLeft: null,
    serialRight: null,
    peer: { side: "partner" },
    isUnpatched86510: false,
    batteryLeft: 90,
    batteryRight: 90,
    batteryCase: 80,
    batteryAgent: 90,
    batteryPartner: 90,
    batteryCharging: { left: false, right: false, case: false },
    batteryUpdatedAt: 1,
    batterySource: "race",
    fotaCompany: null,
    fotaModule: null,
    ...patch,
  }) as DeviceInfo;

const sessionWith = (patch: Partial<DeviceInfo>): Session =>
  ({
    id: 1,
    kind: "webserial",
    transportName: "stub",
    demoProfile: null,
    connectedAt: 0,
    chipset: "yfy",
    race: {},
    yfy: {},
    peq: {},
    info: info(patch),
    settings: {},
  }) as unknown as Session;

let demoFile: File;
beforeAll(async () => {
  demoFile = await buildDemoFotaPackage();
});

beforeEach(() => {
  const store = new Map<string, string>();
  vi.stubGlobal("window", {
    localStorage: {
      getItem: (k: string) => store.get(k) ?? null,
      setItem: (k: string, v: string) => void store.set(k, v),
      removeItem: (k: string) => void store.delete(k),
    },
    addEventListener: () => {},
    removeEventListener: () => {},
  });
});

async function loadedFlasher(patch: Partial<DeviceInfo>) {
  studio.session = sessionWith(patch);
  const hook = mountHook(useTbFlasher);
  await hook.render();
  await hook.during(() => hook.now.flasher.loadFiles([demoFile]));
  return hook;
}

const check = (hook: ReturnType<typeof mountHook<ReturnType<typeof useTbFlasher>>>, id: string) =>
  hook.now.flasher.checks.find((c) => c.id === id);

describe("useTbFlasher PF-3 wiring", () => {
  it("baseline: a newer package at full charge passes the plan", async () => {
    const hook = await loadedFlasher({});
    expect(check(hook, "model")?.state).toBe("ok");
    expect(check(hook, "battery")?.state).toBe("ok");
    await hook.during(() => hook.now.flasher.confirmations[0].onChange(true));
    expect(hook.now.flasher.canInstall).toBe(true);
    await hook.unmount();
  });

  it("offer-not-newer fires from the screen: the buds already run the loaded build", async () => {
    const hook = await loadedFlasher({ firmwareVersion: "V310.1.865.10.PATCH-DEMO" });
    expect(check(hook, "model")?.state).toBe("failed");
    expect(check(hook, "model")?.detail).toContain("already run this version or a newer one");
    await hook.during(() => hook.now.flasher.confirmations[0].onChange(true));
    expect(hook.now.flasher.canInstall).toBe(false);
    await hook.unmount();
  });

  it("offer-not-newer defers to the older-build acknowledgement (stock revert stays possible)", async () => {
    const hook = await loadedFlasher({ firmwareVersion: "V310.1.865.11" });
    expect(check(hook, "model")?.state).toBe("failed");
    const olderAck = hook.now.flasher.confirmations.find((c) => c.id === "older");
    expect(olderAck).toBeTruthy();
    await hook.during(() => olderAck!.onChange(true));
    expect(check(hook, "model")?.state).toBe("ok");
    await hook.unmount();
  });

  it("charge-too-low fires from the screen at the screen's own floor", async () => {
    const hook = await loadedFlasher({ batteryLeft: 10 });
    expect(check(hook, "battery")?.state).toBe("failed");
    expect(check(hook, "battery")?.detail).toContain("below 20%, the charge an update needs");
    expect(hook.now.flasher.canInstall).toBe(false);
    await hook.unmount();
  });

  it("charge-unknown fires from the screen when no bud level is readable", async () => {
    const hook = await loadedFlasher({
      batteryLeft: null,
      batteryRight: null,
      batteryAgent: null,
      batteryPartner: null,
    });
    expect(check(hook, "battery")?.state).toBe("failed");
    expect(check(hook, "battery")?.detail).toContain("cannot tell whether they have enough");
    expect(hook.now.flasher.canInstall).toBe(false);
    await hook.unmount();
  });
});
