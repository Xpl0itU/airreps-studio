import { BluetrumClient } from "../lib/bluetrum";
import { BluetrumDemoTransport } from "../lib/demo/bluetrum";
import { HuilianClient } from "../lib/huilian";
import { HuilianDemoTransport } from "../lib/demo/huilian";
import { PeqController } from "../lib/peq";
import { RaceClient } from "../lib/race";
import { DemoTransport } from "../lib/demo/airoha";
import { YfyDevice } from "../lib/yfy";
import type { BluetrumSession, HuilianSession, YfySession } from "../session";

let nextId = 1;
const open: Array<{ close(): Promise<void> }> = [];

/** Disconnects every simulated pair of a test. */
export async function closeSessions(): Promise<void> {
  for (const client of open.splice(0)) await client.close();
}

/** Simulated TigerBuilder earbuds, connected the way the app does it. */
export async function yfySession(profile: ConstructorParameters<typeof DemoTransport>[0] = "865.10-ultra") {
  const buds = new DemoTransport(profile);
  return { buds, session: await yfySessionOn(buds) };
}

/** The same earbuds connected once more, as after a page reload. */
export async function yfySessionOn(buds: DemoTransport): Promise<YfySession> {
  const race = new RaceClient(buds);
  const yfy = new YfyDevice(race);
  const { info, settings } = await yfy.handshakeAndRead();
  open.push(race);
  return { id: nextId++, kind: "demo", chipset: "yfy", race, yfy, peq: new PeqController(race), info, settings } as YfySession;
}

export async function huilianSession(options?: ConstructorParameters<typeof HuilianDemoTransport>[0]) {
  const buds = new HuilianDemoTransport(options);
  const hl = new HuilianClient(buds);
  const { info, settings } = await hl.handshakeAndRead();
  open.push(hl);
  return { buds, session: { id: nextId++, kind: "demo", chipset: "huilian", hl, info, settings } as HuilianSession };
}

export async function bluetrumSession() {
  const buds = new BluetrumDemoTransport();
  const bt = new BluetrumClient(buds);
  const { info, settings } = await bt.handshakeAndRead();
  open.push(bt);
  return { buds, session: { id: nextId++, kind: "demo", chipset: "bluetrum", bt, info, settings } as BluetrumSession };
}

/** What a test's `localStorage` holds. With `refuses` it takes nothing more, as when it is full. */
export type FakeStorage = Map<string, string> & { refuses: boolean };

/** A `localStorage` for one test; returns what is in it. */
export function fakeStorage(stub: (name: string, value: unknown) => void): FakeStorage {
  const kept = Object.assign(new Map<string, string>(), { refuses: false });
  stub("window", {
    localStorage: {
      getItem: (k: string) => kept.get(k) ?? null,
      setItem: (k: string, v: string) => {
        if (kept.refuses) throw new DOMException("The quota has been exceeded.", "QuotaExceededError");
        kept.set(k, v);
      },
    },
  });
  return kept;
}
