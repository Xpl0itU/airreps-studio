import { translate, type Locale } from "../i18n";
import { BluetrumClient } from "../lib/bluetrum";
import { BluetrumDemoTransport } from "../lib/demo/bluetrum";
import { HrClient } from "../lib/hr";
import { HrDemoTransport } from "../lib/demo/hr";
import { HuilianClient } from "../lib/huilian";
import { HuilianDemoTransport } from "../lib/demo/huilian";
import { RaceClient } from "../lib/race";
import { DemoTransport, type DemoFirmwareProfile } from "../lib/demo/airoha";
import { YfyDevice } from "../lib/yfy";
import type { ControlsApi } from "../controls/writers";
import type { BluetrumSession, HrSession, HuilianSession, Session, YfySession } from "../session";

/** What every session has. The rest is read from the simulated earbuds, as in `session.tsx`. */
const BASE = { id: 1, kind: "demo", transportName: "demo", demoProfile: null, connectedAt: 0 } as const;

export async function tigerBuilderDemo(
  profile: DemoFirmwareProfile = "865.8",
): Promise<{ session: YfySession; transport: DemoTransport }> {
  const transport = new DemoTransport(profile);
  const race = new RaceClient(transport);
  const yfy = new YfyDevice(race);
  const read = await yfy.handshakeAndRead();
  // The sound settings have their own controller, which nothing here asks for.
  const session = { ...BASE, chipset: "yfy", race, yfy, ...read } as unknown as YfySession;
  return { session, transport };
}

export async function huilianDemo(): Promise<{ session: HuilianSession; transport: HuilianDemoTransport }> {
  const transport = new HuilianDemoTransport();
  const hl = new HuilianClient(transport);
  return { session: { ...BASE, chipset: "huilian", hl, ...(await hl.handshakeAndRead()) }, transport };
}

export async function hrDemo(): Promise<{ session: HrSession; transport: HrDemoTransport }> {
  const transport = new HrDemoTransport();
  const hr = new HrClient(transport);
  return { session: { ...BASE, chipset: "hr", hr, ...(await hr.handshakeAndRead()) }, transport };
}

export async function bluetrumDemo(): Promise<{ session: BluetrumSession; transport: BluetrumDemoTransport }> {
  const transport = new BluetrumDemoTransport();
  const bt = new BluetrumClient(transport);
  return { session: { ...BASE, chipset: "bluetrum", bt, ...(await bt.handshakeAndRead()) }, transport };
}

/**
 * The parts of `useSession()` that a setting uses, over one session. Writes go to the simulated
 * earbuds, patches end up in `session`, and toasts are kept.
 */
export function fakeStudio(session: Session, locale: Locale = "en") {
  const toasts: Array<{ tone: string; title: string; body?: string }> = [];
  const patchSettings = (patch: object) => {
    session.settings = { ...session.settings, ...patch } as never;
  };
  const patchInfo = (patch: object) => {
    session.info = { ...session.info, ...patch } as never;
  };
  const studio = {
    session,
    pending: {} as Record<string, boolean>,
    fotaLock: false,
    toast: (toast: (typeof toasts)[number]) => void toasts.push(toast),
    act: async (_key: string, fn: (s: Session) => Promise<unknown>, opts: { errorTitle?: string } = {}) => {
      try {
        return await fn(session);
      } catch (e) {
        toasts.push({ tone: "error", title: opts.errorTitle ?? "", body: String(e) });
        return undefined;
      }
    },
    setSettings: patchSettings,
    patchHlSettings: patchSettings,
    patchHrSettings: patchSettings,
    patchBluetrumSettings: patchSettings,
    patchHlInfo: patchInfo,
    patchHrInfo: patchInfo,
  };
  const api: ControlsApi = {
    studio: studio as unknown as ControlsApi["studio"],
    t: (key, params) => translate(locale, key, params),
  };
  return { api, studio, toasts };
}
