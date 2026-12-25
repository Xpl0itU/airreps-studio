/**
 * The simulated earbuds behind `?demo=...`. In a file of its own that is only fetched for the
 * demo: nobody with real earbuds should wait for it.
 */
import { DemoTransport } from "../lib/demo/airoha";
import { BluetrumDemoTransport } from "../lib/demo/bluetrum";
import { HrDemoTransport } from "../lib/demo/hr";
import { HuilianDemoTransport } from "../lib/demo/huilian";
import type { ByteTransport } from "../lib/race";
import type { Chipset, DemoProfile } from "../session";
import type { PnpHint } from "./openEarbuds";

interface DemoEarbuds {
  transport: ByteTransport;
  chip: Chipset;
  /** What a real pair of this kind says about itself over Bluetooth. */
  pnp?: PnpHint;
}

export function demoEarbuds(profile: DemoProfile): DemoEarbuds {
  switch (profile) {
    case "huilian-377h3":
    case "huilian-presets-only":
      return { transport: new HuilianDemoTransport({ customEq: profile === "huilian-377h3" }), chip: "huilian" };
    case "hr-v53":
      return { transport: new HrDemoTransport(), chip: "hr" };
    case "bluetrum-pro3-se":
      return {
        transport: new BluetrumDemoTransport(),
        chip: "bluetrum",
        pnp: { vendorId: 0x004c, productId: 0x2027, modelNumber: "A3065" },
      };
    default:
      return { transport: new DemoTransport(profile), chip: "yfy" };
  }
}
