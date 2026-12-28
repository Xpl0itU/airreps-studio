import { afterEach, describe, expect, it, vi } from "vitest";
import {
  HR_ANC_CYCLE_BIT,
  HR_EQ_CUSTOM_ID,
  HR_EQ_PRESETS,
  HR_SERIAL_MAX_LEN,
  HrClient,
  ancCodeFromMode,
  ancModeFromCode,
  decodeAncCycleMask,
  decodeChipFromVersion,
  encodeAncCycleMask,
  hrSettingFromLine,
  parseHrBattery,
  parseHrEqRead,
  type HrEvent,
} from "./hr";
import { HrDemoTransport } from "./demo/hr";

afterEach(() => vi.useRealTimers());

describe("HR (BullSuper) codecs & protocol mappings", () => {
  it("maps AT+CE noise control codes accurately per BullSuper DevFragment", () => {
    // BullSuper DevFragment.getATCEKeyByTabIndex:
    //   0 = ANC (降噪), 1 = Off (关闭), 2 = Transparency (通透), 3 = Adaptive (自适应)
    expect(ancCodeFromMode("anc")).toBe(0);
    expect(ancCodeFromMode("off")).toBe(1);
    expect(ancCodeFromMode("transparency")).toBe(2);
    expect(ancCodeFromMode("adaptive")).toBe(3);

    expect(ancModeFromCode(0)).toBe("anc");
    expect(ancModeFromCode(1)).toBe("off");
    expect(ancModeFromCode(2)).toBe("transparency");
    expect(ancModeFromCode(3)).toBe("adaptive");
    expect(ancModeFromCode(99)).toBe("off");
  });

  it("parses battery levels and bit-7 charging flags from AT+CC", () => {
    // 218 = 128 + 90 (charging), 86 (discharging), 206 = 128 + 78 (charging)
    const charging = parseHrBattery("218,86,206");
    expect(charging).toEqual({
      left: 90,
      right: 86,
      case: 78,
      charging: { left: true, right: false, case: true },
    });

    // 255 / 127 = absent / disconnected
    const absent = parseHrBattery("255,127,100");
    expect(absent).toEqual({
      left: null,
      right: null,
      case: 100,
      charging: { left: null, right: null, case: false },
    });
  });

  it("encodes and decodes 4-bit AT+CI ANC cycle masks per EarKeyPresenter", () => {
    expect(HR_ANC_CYCLE_BIT.OFF).toBe(1);
    expect(HR_ANC_CYCLE_BIT.ANC).toBe(2);
    expect(HR_ANC_CYCLE_BIT.TRANSPARENCY).toBe(4);
    expect(HR_ANC_CYCLE_BIT.ADAPTIVE).toBe(8);

    expect(
      encodeAncCycleMask({
        off: true,
        anc: true,
        transparency: true,
        adaptive: false,
      }),
    ).toBe(7);
    expect(
      encodeAncCycleMask({
        off: false,
        anc: true,
        transparency: false,
        adaptive: true,
      }),
    ).toBe(10);
    expect(decodeAncCycleMask(15)).toEqual({
      off: true,
      anc: true,
      transparency: true,
      adaptive: true,
    });
    expect(decodeAncCycleMask(1)).toEqual({
      off: true,
      anc: false,
      transparency: false,
      adaptive: false,
    });
    expect(() =>
      encodeAncCycleMask({
        off: false,
        anc: false,
        transparency: false,
        adaptive: false,
      }),
    ).toThrow(/at least one/i);
  });

  it("converts 1-based CH= readback to 0-based preset index (0..5 + 6=Custom)", () => {
    expect(HR_EQ_PRESETS).toHaveLength(6);
    expect(parseHrEqRead("1")).toBe(0); // Balanced
    expect(parseHrEqRead("2")).toBe(1); // Bass Boost
    expect(parseHrEqRead("6")).toBe(5); // Treble & Bass
    expect(parseHrEqRead("7")).toBe(HR_EQ_CUSTOM_ID); // Custom
    expect(parseHrEqRead("0")).toBe(0);
    expect(parseHrEqRead("")).toBeNull();
  });

  it("decodes BullSuper IC codes from CB= version strings", () => {
    expect(decodeChipFromVersion("03E_HR_V53")).toContain("AB1562AE");
    expect(decodeChipFromVersion("05E_PRO")).toContain("AB1562AE");
    expect(decodeChipFromVersion("15E_PRO2")).toContain("AB1563E");
    expect(decodeChipFromVersion("02E_STD")).toContain("AB1562E");
    expect(decodeChipFromVersion("UNKNOWN")).toContain("BullSuper");
  });
});

describe("HR (BullSuper) full command suite against HrDemoTransport", () => {
  it("reads full device info, metadata burst, battery, and all settings on handshake", async () => {
    const transport = new HrDemoTransport();
    transport.state.cc = "218,86,78"; // Left 90% charging, Right 86% discharging, Case 78%
    transport.state.vad = "1";
    transport.state.head = "1";
    transport.state.yes = "0"; // Shake accepts
    transport.state.no = "1"; // Nod rejects
    transport.state.ch = 3; // Vocal Boost (reads back CH=4 -> 3)
    transport.state.cl = "1"; // Game Mode ON
    transport.state.ck = "1"; // Voice Wake ON
    transport.state.co = "0"; // Popup OFF

    const hr = new HrClient(transport);
    const { info, settings } = await hr.handshakeAndRead();

    expect(info.chipCode).toBe("03E");
    expect(info.chipModel).toContain("AB1562AE");
    expect(info.otaVersion).toBe(transport.state.ver);
    expect(info.productModel).toBe("AirPods Pro 2 HR");
    expect(info.manufacturer).toBe("HR");
    expect(info.hardwareVersion).toBe("V5.3");
    expect(info.caseHardwareVersion).toBe("C1.2");
    expect(info.caseSoftwareVersion).toBe("S2.1");
    expect(info.batteryLeft).toBe(90);
    expect(info.batteryRight).toBe(86);
    expect(info.batteryCase).toBe(78);
    expect(info.batteryCharging).toEqual({
      left: true,
      right: false,
      case: false,
    });
    expect(info.supportsAnc).toBe(true);
    expect(info.isTapLayout).toBe(false);
    expect(info.supportsHeadGestures).toBe(true);
    expect(info.supportsConversationAwareness).toBe(true);

    expect(settings.ancMode).toBe("anc");
    expect(settings.ancStrength).toBe(80);
    expect(settings.transparencyStrength).toBe(65);
    expect(settings.inEarDetection).toBe(true);
    expect(settings.conversationAwareness).toBe(true);
    expect(settings.headGestures).toBe(true);
    expect(settings.headGestureAccept).toBe("shake");
    expect(settings.eqPreset).toBe(3);
    expect(settings.voiceWake).toBe(true);
    expect(settings.gameMode).toBe(true);
    expect(settings.popupEnabled).toBe(false);
    expect(settings.keyLeft).toBe(5);
    expect(settings.keyRight).toBe(5);
    expect(settings.ancCycleMask).toBe(7);
    expect(settings.pressSensitivityLeft).toBe(50);
    expect(settings.pressSensitivityRight).toBe(50);

    await hr.close();
  });

  it("does not claim a sound preset the earbuds did not name", async () => {
    const transport = new HrDemoTransport();
    transport.state.ch = Number.NaN;
    const hr = new HrClient(transport);
    expect((await hr.handshakeAndRead()).settings.eqPreset).toBeNull();
    await hr.close();
  });

  it("writes and verifies all 4 Noise Control modes (AT+CE=0..3), including OK-only fallback readback", async () => {
    const transport = new HrDemoTransport();
    const hr = new HrClient(transport);
    await hr.handshakeAndRead();

    expect(await hr.setAncModeChecked("off")).toBe("off");
    expect(transport.state.ce).toBe("1");
    expect(transport.sentCommands).toContain("AT+CE=1");

    expect(await hr.setAncModeChecked("transparency")).toBe("transparency");
    expect(transport.state.ce).toBe("2");
    expect(transport.sentCommands).toContain("AT+CE=2");

    expect(await hr.setAncModeChecked("adaptive")).toBe("adaptive");
    expect(transport.state.ce).toBe("3");
    expect(transport.sentCommands).toContain("AT+CE=3");

    // Simulate firmware that replies `OK` on write instead of echoing `CE=` -> falls back to `AT+CE` readback.
    transport.replyOkOnCeWrite = true;
    const before = transport.sentCommands.length;
    expect(await hr.setAncModeChecked("anc")).toBe("anc");
    expect(transport.state.ce).toBe("0");
    const afterCmds = transport.sentCommands.slice(before);
    expect(afterCmds).toContain("AT+CE=0");
    expect(afterCmds).toContain("AT+CE");

    await hr.close();
  });

  it("writes ANC strength (AT+CF=), Transparency level (AT+CG=), and EQ presets (AT+CH=)", async () => {
    const transport = new HrDemoTransport();
    const hr = new HrClient(transport);
    await hr.handshakeAndRead();

    await hr.setAncStrength(92);
    expect(transport.state.cf).toBe("92");
    await hr.setAncStrength(140); // clamped
    expect(transport.state.cf).toBe("100");
    await hr.setAncStrength(-10); // clamped
    expect(transport.state.cf).toBe("0");

    await hr.setTransparencyStrength(45);
    expect(transport.state.cg).toBe("45");

    await hr.setEqPreset(1); // Bass Boost -> writes 0-based AT+CH=1
    expect(transport.sentCommands).toContain("AT+CH=1");
    expect(transport.state.ch).toBe(1);

    // Re-reading handshake confirms 1-based CH=2 maps back to 1
    const { settings } = await hr.handshakeAndRead();
    expect(settings.eqPreset).toBe(1);

    await expect(hr.setEqPreset(6)).rejects.toThrow(/0 to 5/);
    await expect(hr.setEqPreset(-1)).rejects.toThrow(/0 to 5/);

    await hr.close();
  });

  it("writes stem gestures & ANC cycle mask (AT+CI=) and press sensitivity (AT+CJ=)", async () => {
    const transport = new HrDemoTransport();
    const hr = new HrClient(transport);
    await hr.handshakeAndRead();

    await hr.setKeyMapping(1, 5, 14); // Left=Voice, Right=Noise Control, Mask=ANC+Trans+Adaptive
    expect(transport.state.ci).toBe("1,5,14");
    await expect(hr.setKeyMapping(5, 5, 0)).rejects.toThrow(/at least one/i);

    await hr.setPressSensitivity(72, 38);
    expect(transport.state.cj).toBe("72,38");
    await hr.setPressSensitivity(150, -5);
    expect(transport.state.cj).toBe("100,0");

    const { settings } = await hr.handshakeAndRead();
    expect(settings.keyLeft).toBe(1);
    expect(settings.keyRight).toBe(5);
    expect(settings.ancCycleMask).toBe(14);
    expect(settings.pressSensitivityLeft).toBe(100);
    expect(settings.pressSensitivityRight).toBe(0);

    await hr.close();
  });

  it("writes In-Ear (AT+CD), Voice Wake (AT+CK), Game Mode (AT+CL), Popup (AT+CO), VAD, Head Gestures & Accept/Decline", async () => {
    const transport = new HrDemoTransport();
    const hr = new HrClient(transport);
    await hr.handshakeAndRead();

    await hr.setInEarDetection(false);
    expect(transport.state.cd).toBe("0");

    await hr.setVoiceWake(true);
    expect(transport.state.ck).toBe("1");

    await hr.setGameMode(true);
    expect(transport.state.cl).toBe("1");

    await hr.setPopup(false);
    expect(transport.state.co).toBe("0");

    await hr.setConversationAwareness(true);
    expect(transport.state.vad).toBe("1");

    await hr.setHeadGestures(true);
    expect(transport.state.head).toBe("1");

    // Shake accepts -> AT+YES=0, AT+NO=1
    await hr.setHeadGestureAccept("shake");
    expect(transport.state.yes).toBe("0");
    expect(transport.state.no).toBe("1");

    // Nod accepts -> AT+YES=1, AT+NO=0
    await hr.setHeadGestureAccept("nod");
    expect(transport.state.yes).toBe("1");
    expect(transport.state.no).toBe("0");

    // OTA recovery metadata
    await hr.setIconId(2);
    expect(transport.state.cm).toBe("2");
    await hr.setEqEnable(1);
    expect(transport.state.cn).toBe("1");

    const { settings } = await hr.handshakeAndRead();
    expect(settings.inEarDetection).toBe(false);
    expect(settings.voiceWake).toBe(true);
    expect(settings.gameMode).toBe(true);
    expect(settings.popupEnabled).toBe(false);
    expect(settings.conversationAwareness).toBe(true);
    expect(settings.headGestures).toBe(true);
    expect(settings.headGestureAccept).toBe("nod");
    expect(settings.iconId).toBe(2);
    expect(settings.eqEnable).toBe(1);

    await hr.close();
  });

  it("validates Bluetooth rename (AT+CA=) and serial writes (AT+SN/SNL/SNR)", async () => {
    const transport = new HrDemoTransport();
    const hr = new HrClient(transport);
    await hr.handshakeAndRead();

    expect(await hr.setBluetoothName("Towy Pro HR")).toBe("Towy Pro HR");
    expect(transport.state.ca).toBe("Towy Pro HR");

    await expect(hr.setBluetoothName("")).rejects.toThrow(/1–32/);
    // Nobody can say whether a name or a serial number was saved when nothing comes back.
    transport.dropReplyFor = "AT+CA";
    expect(await hr.setBluetoothName("Silent")).toBeNull();
    transport.dropReplyFor = "AT+SN";
    expect(await hr.setSerial("CASE000000")).toBeNull();
    transport.dropReplyFor = null;
    await expect(hr.setBluetoothName("A".repeat(33))).rejects.toThrow(/1–32/);
    await expect(hr.setBluetoothName("Bad\r\nAT+CE=0")).rejects.toThrow(
      /control characters/i,
    );

    expect(await hr.setSerial("CASE123456")).toBe("CASE123456");
    expect(await hr.setSerialLeft("LEFT123456")).toBe("LEFT123456");
    expect(await hr.setSerialRight("RIGHT12345")).toBe("RIGHT12345");

    await expect(hr.setSerial("X".repeat(HR_SERIAL_MAX_LEN + 1))).rejects.toThrow(
      /1–20/,
    );
    await expect(hr.setSerialLeft("BADøSERIAL")).rejects.toThrow(/ASCII/);

    await hr.close();
  });

  it("throws on refreshBattery timeout instead of silently wiping readings to null", async () => {
    const transport = new HrDemoTransport();
    const hr = new HrClient(transport);
    await hr.handshakeAndRead();

    transport.state.cc = "188,64,228"; // L 60% charging, R 64%, Case 100% charging
    const ok = await hr.refreshBattery();
    expect(ok).toEqual({
      left: 60,
      right: 64,
      case: 100,
      charging: { left: true, right: false, case: true },
    });

    transport.dropReplyFor = "AT+CC";
    await expect(hr.refreshBattery()).rejects.toThrow(/timed out/i);

    await hr.close();
  });

  it("recognizes 02-series tap layout and non-ANC capability flags", async () => {
    const transport = new HrDemoTransport();
    transport.state.cb = "02E_HR_STD_20250901,1";
    transport.state.ci = "2,3,1"; // Left=Play/Pause, Right=Next Track
    const hr = new HrClient(transport);
    const { info, settings } = await hr.handshakeAndRead();

    expect(info.isTapLayout).toBe(true);
    expect(info.supportsAnc).toBe(false);
    expect(settings.keyLeft).toBe(2);
    expect(settings.keyRight).toBe(3);

    await hr.close();
  });

  it("takes the earbuds' answer to the second AT+CB, also when their version comes late", async () => {
    // AR-DZQDPW: the first one was lost, the second answered after 0.7 s, without VER= in time.
    const transport = new HrDemoTransport();
    transport.dropReplyFor = "AT+CB";
    const sent: string[] = [];
    const hr = new HrClient(transport);
    hr.onLog((e) => e.dir === "TX" && sent.push(e.text));
    vi.useFakeTimers();
    const handshake = hr.handshakeAndRead().catch((e: Error) => e);
    await vi.advanceTimersByTimeAsync(1_800 + 720);
    expect(sent).toEqual(["AT+CB", "AT+CB"]);
    transport.push("CB=05E,1");
    await vi.advanceTimersByTimeAsync(1_200);
    transport.push("VER=A5G_BY_G23_M05_ST_100");
    await vi.advanceTimersByTimeAsync(20_000);
    // The version names the board, which decides what updates fit. So Studio waits for it.
    expect(await handshake).toMatchObject({ info: { chipCode: "05E", otaVersion: "A5G_BY_G23_M05_ST_100" } });
    await hr.close();
  });

  it("leaves a setting without an answer unread instead of showing a default", async () => {
    const transport = new HrDemoTransport();
    transport.dropReplyFor = "AT+C"; // Also drops AT+CB, so the burst has to come on its own.
    const hr = new HrClient(transport);
    vi.useFakeTimers();
    const handshake = hr.handshakeAndRead();
    transport.push("CB=03E_HR_V53_20250901,1");
    await vi.advanceTimersByTimeAsync(20_000);
    const { info, settings } = await handshake;

    expect(info.bluetoothName).toBe("");
    expect(info.batteryUpdatedAt).toBe(0);
    const { iconId: _icon, eqEnable: _eq, ...shown } = settings;
    expect(new Set(Object.values(shown))).toEqual(new Set([null]));
    await hr.close();
  });

  it("returns the noise mode the earbuds report, and null when they report none", async () => {
    const transport = new HrDemoTransport();
    const hr = new HrClient(transport);
    await hr.handshakeAndRead();

    // Earbuds that stay in Off whatever they are told.
    Object.defineProperty(transport.state, "ce", { get: () => "1", set: () => {} });
    expect(await hr.setAncModeChecked("anc")).toBe("off");

    transport.dropReplyFor = "AT+CE";
    expect(await hr.setAncModeChecked("anc")).toBeNull();
    await hr.close();
  });

  it("asks again for a setting whose answer was lost, but not for ever", async () => {
    const transport = new HrDemoTransport();
    const hr = new HrClient(transport);
    transport.dropReplyFor = "AT+CJ";
    const { settings } = await hr.handshakeAndRead();
    expect(settings.pressSensitivityLeft).toBeNull();
    const asked = () => transport.sentCommands.filter((c) => c === "AT+CJ").length;

    // Coming back to the page asks for all of them, and one that is lost again stays unread.
    expect(await hr.readSettings("answering")).not.toHaveProperty("pressSensitivityLeft");
    transport.dropReplyFor = null;
    transport.sentCommands.length = 0;
    expect(await hr.readSettings("missing")).toEqual({ pressSensitivityLeft: 50, pressSensitivityRight: 50 });
    expect(transport.sentCommands).toEqual(["AT+CJ"]);
    expect(await hr.readSettings("missing")).toEqual({});
    await hr.close();

    // This firmware does not know the setting. Each try holds up the next command.
    const old = new HrDemoTransport();
    old.dropReplyFor = "AT+CJ";
    const other = new HrClient(old);
    await other.handshakeAndRead();
    for (let i = 0; i < 4; i++) await other.readSettings("missing");
    await other.readSettings("answering");
    expect(old.sentCommands.filter((c) => c === "AT+CJ")).toHaveLength(3);
    await other.readSettings();
    expect(old.sentCommands.filter((c) => c === "AT+CJ")).toHaveLength(4);
    expect(asked()).toBe(1);
    await other.close();
  }, 20_000);

  it("reads a setting back when the write was not echoed", async () => {
    const transport = new HrDemoTransport();
    const hr = new HrClient(transport);
    await hr.handshakeAndRead();

    transport.dropReplyFor = "AT+CL=";
    expect(await hr.setGameMode(true)).toEqual({ gameMode: false });
    expect(transport.sentCommands.slice(-2)).toEqual(["AT+CL=1", "AT+CL"]);

    // No query exists for head gestures: nothing confirmed, nothing claimed.
    transport.dropReplyFor = "AT+HEAD=";
    expect(await hr.setHeadGestures(true)).toBeNull();
    expect(transport.sentCommands.at(-1)).toBe("AT+HEAD=1");
    await hr.close();
  });

  it("does not call a popup change failed when the earbuds restart after it", async () => {
    const transport = new HrDemoTransport();
    const hr = new HrClient(transport);
    await hr.handshakeAndRead();

    transport.dropReplyFor = "AT+CO";
    const change = hr.setPopup(false);
    await vi.waitFor(() => expect(transport.sentCommands.at(-1)).toBe("AT+CO=0"));
    await transport.close();
    expect(await change).toBeNull();
    // Without a link from the start, nothing was sent.
    await expect(hr.setPopup(true)).rejects.toThrow(/disconnected/);
  });

  it("passes on what the earbuds say on their own", async () => {
    const transport = new HrDemoTransport();
    const hr = new HrClient(transport);
    await hr.handshakeAndRead();
    const seen: HrEvent[] = [];
    const stop = hr.onEvent((e) => seen.push(e));

    transport.push("CE=2");
    transport.push("CC=50,51,52");
    await new Promise((r) => setTimeout(r, 20));
    expect(seen).toEqual([
      { type: "settings", patch: { ancMode: "transparency" } },
      { type: "battery", battery: parseHrBattery("50,51,52") },
    ]);

    stop();
    transport.push("CE=0");
    await new Promise((r) => setTimeout(r, 20));
    expect(seen).toHaveLength(2);
    await hr.close();
  });

  it.each([
    ["CE", "7", null],
    ["CF", "abc", null],
    ["CI", "5,1,0", { keyLeft: 5, keyRight: 1, ancCycleMask: 1 }],
    ["CJ", "30", null],
    ["NO", "1", { headGestureAccept: "shake" }],
    ["VER", "1", null],
  ])("reads %s=%s as %j", (key, raw, expected) => {
    expect(hrSettingFromLine(key, raw)).toEqual(expected);
  });
});
