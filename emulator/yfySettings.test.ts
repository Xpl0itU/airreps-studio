/**
 * YFY settings semantics adopted from upstream (v1.10.2, corrected by
 * v1.10.5), exercised against VirtualTbDevice with Studio's own
 * unmodified YfyDevice:
 *
 *   - EMP / multipoint status: on the 865.10 profile, setting 36
 *     (EMP_MULTIPOINT) reads 0xFF — the firmware exposes no switch
 *     (multipoint is built in) — so readSettings() reports
 *     empEnabled = null. Upstream v1.10.5 removed the v1.10.2 fallback
 *     that read NVKEY 0xF204 as the EMP status byte: 0xF204 is the AAC
 *     codec enable flag (YFY_NVKEY.AAC_ENABLE), and treating it as
 *     multipoint was a data-loss-class misread (the Lab tab now labels
 *     it "AAC codec" with an SBC-fallback caution). The host has no
 *     multipoint write path on this profile either: setEmpMultipoint()
 *     refuses when the switch is not exposed.
 *   - Spatial head tracking: v1.10.2 setHeadTracking() verifies the
 *     session and polls readSettings() until the new mode settles; the
 *     virtual device applies 0x0F setting writes synchronously, so the
 *     first settle poll confirms.
 *   - Press sensitivity direction: the percent is passed through
 *     un-inverted end to end (settings 17/18 hold the raw percent;
 *     1 = firmest press, 100 = lightest). Upstream v1.10.2's "reversed
 *     press sensitivity" fix was UI end-labels only — the wire value was
 *     never inverted, and neither is the virtual device's storage.
 */
import { describe, expect, it } from "vitest";
import { RaceClient } from "../src/lib/race";
import { YfyDevice } from "../src/lib/yfy";
import { VirtualTbDevice } from "./virtualDevice";

function setup() {
  const device = new VirtualTbDevice();
  const race = new RaceClient(device);
  const yfy = new YfyDevice(race);
  return { device, race, yfy };
}

describe("YFY settings — VirtualTbDevice (v1.10.5 semantics)", () => {
  it("reports EMP unknown when setting 36 is 0xFF; NVKEY 0xF204 is the AAC flag, not EMP", async () => {
    const { device, race, yfy } = setup();
    expect(device.settings[36]).toBe(0xff);

    const { settings } = await yfy.handshakeAndRead();
    expect(settings.empSwitchSupported).toBe(false);
    expect(settings.empEnabled).toBeNull();

    // Flipping the AAC codec flag (0xF204, seeded [1]) must not move the
    // EMP reading — the v1.10.2 fallback that read it as EMP is gone.
    await race.writeNvkey(0xf204, new Uint8Array([0x00]));
    const refreshed = await yfy.readSettings();
    expect(refreshed?.empSwitchSupported).toBe(false);
    expect(refreshed?.empEnabled).toBeNull();

    // No host write path: the switch setter refuses on this profile.
    await expect(yfy.setEmpMultipoint(true)).rejects.toThrow(
      "does not expose a multipoint switch",
    );
    await race.close();
  });

  it("spatial head-tracking writes confirm through the settle poll", async () => {
    const { race, yfy } = setup();
    await yfy.handshakeAndRead();
    expect((await yfy.setHeadTracking("fixed")).headTracking).toBe("fixed");
    expect((await yfy.setHeadTracking("head-tracked")).headTracking).toBe(
      "head-tracked",
    );
    expect((await yfy.setHeadTracking("off")).headTracking).toBe("off");
    await race.close();
  });

  it("press sensitivity percent passes through un-inverted (1 and 100)", async () => {
    const { device, race, yfy } = setup();
    const { settings } = await yfy.handshakeAndRead();
    expect(settings.pressSensitivityL).toBe(75); // stock seed 0x4B
    expect(settings.pressSensitivityR).toBe(75);

    const firm = await yfy.setPressSensitivity("L", 1);
    expect(firm.pressSensitivityL).toBe(1);
    expect(device.settings[17]).toBe(1);
    const light = await yfy.setPressSensitivity("L", 100);
    expect(light.pressSensitivityL).toBe(100);
    expect(device.settings[17]).toBe(100);
    await race.close();
  });
});
