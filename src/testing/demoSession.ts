import { BluetrumClient } from "../lib/bluetrum";
import { BluetrumDemoTransport } from "../lib/demo/bluetrum";
import { HrClient } from "../lib/hr";
import { HrDemoTransport } from "../lib/demo/hr";
import { HuilianClient } from "../lib/huilian";
import { HuilianDemoTransport } from "../lib/demo/huilian";
import { RaceClient } from "../lib/race";
import { DemoTransport } from "../lib/demo/airoha";
import { YfyDevice } from "../lib/yfy";
import type { Chipset, Session } from "../session";

let nextId = 1000;

/** A session as `session.tsx` builds it: the real clients talking to the simulated earbuds. */
export async function demoSession(chipset: Chipset) {
  const base = { id: nextId++, kind: "demo" as const, connectedAt: 1, transportName: "Demo", chipset };
  switch (chipset) {
    case "yfy": {
      const transport = new DemoTransport();
      const race = new RaceClient(transport);
      const yfy = new YfyDevice(race);
      return { transport, session: { ...base, race, yfy, ...(await yfy.handshakeAndRead()) } as unknown as Session };
    }
    case "huilian": {
      const transport = new HuilianDemoTransport();
      const hl = new HuilianClient(transport);
      return { transport, session: { ...base, hl, ...(await hl.handshakeAndRead()) } as unknown as Session };
    }
    case "hr": {
      const transport = new HrDemoTransport();
      const hr = new HrClient(transport);
      return { transport, session: { ...base, hr, ...(await hr.handshakeAndRead()) } as unknown as Session };
    }
    case "bluetrum": {
      const transport = new BluetrumDemoTransport();
      const bt = new BluetrumClient(transport);
      return { transport, session: { ...base, bt, ...(await bt.handshakeAndRead()) } as unknown as Session };
    }
  }
}
