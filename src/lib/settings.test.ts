import { describe, expect, it } from "vitest";
import { RaceClient } from "./race";
import { DemoTransport } from "./transport";
import {
  YfyDevice,
  buildLegacyConfigFrame,
  parseYfyStatusEvent,
} from "./yfy";

describe("YFY extended settings (FlyCC SettingFragment)", () => {
  it("reads and writes press timing, wind sensitivity, ANC filter, touch-when-worn and gesture direction", async () => {
    const race = new RaceClient(new DemoTransport("865.8"));
    const dev = new YfyDevice(race);
    const { settings } = await dev.handshakeAndRead();
    expect(settings.pressTimingSupported).toBe(true);
    // Demo byte 19 = 0x20: speed Faster (0), hold Longer (2).
    expect(settings.pressSpeed).toBe(0);
    expect(settings.holdDuration).toBe(2);

    let s = await dev.setPressTiming(2, 1);
    expect(s.pressSpeed).toBe(2);
    expect(s.holdDuration).toBe(1);
    expect(s.raw[19]).toBe(0x12);

    s = await dev.setWindSensitivity(2);
    expect(s.windSensitivity).toBe(2);

    s = await dev.setAncFilter(2);
    expect(s.ancFilter).toBe(2);

    s = await dev.setTouchWhileWorn(true);
    expect(s.touchWhileWorn).toBe(true);

    // Keeps the 0x10 "gestures on" bit while flipping the accept motion.
    s = await dev.setHeadGestureAccept(true, s.headGesturesRaw);
    expect(s.headGestureAcceptShake).toBe(true);
    expect(s.headGestures).toBe(true);
    s = await dev.setHeadGestureAccept(false, s.headGesturesRaw);
    expect(s.headGestureAcceptShake).toBe(false);
    expect(s.headGestures).toBe(true);

    // Gyro actions are acknowledged without touching stored settings.
    const before = s.raw.slice();
    s = await dev.calibrateGyro();
    s = await dev.syncGyro();
    expect(Array.from(s.raw)).toEqual(Array.from(before));
    await race.close();
  });

  it("parses unsolicited 0x0D ANC and game mode notifications and builds legacy 0x0B frames", () => {
    expect(parseYfyStatusEvent(new Uint8Array([0x0d, 0x08, 2]))).toEqual({
      ancMode: "anc",
    });
    expect(parseYfyStatusEvent(new Uint8Array([0x0d, 0x08, 3]))).toEqual({
      ancMode: "transparency",
    });
    expect(parseYfyStatusEvent(new Uint8Array([0x0d, 0x08, 4]))).toEqual({
      ancMode: "adaptive",
    });
    expect(parseYfyStatusEvent(new Uint8Array([0x0d, 0x07, 1]))).toEqual({
      gameMode: true,
    });
    expect(parseYfyStatusEvent(new Uint8Array([0x0d, 0x09, 1]))).toBeNull();

    const base = new Uint8Array(38);
    base[0] = 0x0a;
    base[9] = 1;
    const frame = buildLegacyConfigFrame(base, 9, 2);
    // 6-byte RACE header + payload starting with 0x0B and byte 9 updated to 2
    expect(frame[6]).toBe(0x0b);
    expect(frame[6 + 9]).toBe(2);
  });
});
