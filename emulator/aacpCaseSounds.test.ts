import { describe, expect, it } from "vitest";
import {
  AACP_BOOL_OFF,
  AACP_BOOL_ON,
  CTRL_IN_CASE_TONE_CONFIG,
  CTRL_IN_CASE_TONE_VOLUME,
  buildCaseSoundStatePush,
  caseChargingSoundPacket,
  caseSoundPlays,
  caseToneConfigPacket,
  caseToneVolumePacket,
  defaultCaseSoundState,
  handleCaseSoundPacket,
  type AacpCaseSoundState,
} from "./aacpCaseSounds";

const hex = (u: Uint8Array) =>
  Array.from(u, (b) => b.toString(16).padStart(2, "0")).join(" ");

describe("AACP case-sound packets", () => {
  it("builds the 0x31 in-case tone config packet (01=on, 02=off)", () => {
    expect(hex(caseToneConfigPacket(true))).toBe(
      "04 00 04 00 09 00 31 01 00 00 00",
    );
    expect(hex(caseToneConfigPacket(false))).toBe(
      "04 00 04 00 09 00 31 02 00 00 00",
    );
  });

  it("builds the 0x40 in-case tone volume packet, clamped to 0–100", () => {
    expect(hex(caseToneVolumePacket(50))).toBe(
      "04 00 04 00 09 00 40 32 00 00 00",
    );
    expect(caseToneVolumePacket(250)[7]).toBe(100);
    expect(caseToneVolumePacket(-5)[7]).toBe(0);
  });

  it("builds the LibrePods-documented 12 3A charging-sound packet (00=on, 01=off)", () => {
    expect(hex(caseChargingSoundPacket(true))).toBe("12 3a 00 01 00 08 00");
    expect(hex(caseChargingSoundPacket(false))).toBe("12 3a 00 01 00 08 01");
  });
});

describe("D3 — state push after notification registration", () => {
  it("pushes 0x31 and 0x40 with the current values", () => {
    const state: AacpCaseSoundState = {
      caseToneEnabled: false,
      caseToneVolume: 40,
      vendorCaseChimeEnabled: true,
    };
    const push = buildCaseSoundStatePush(state);
    expect(push).toHaveLength(2);
    expect(push[0][6]).toBe(CTRL_IN_CASE_TONE_CONFIG);
    expect(push[0][7]).toBe(AACP_BOOL_OFF);
    expect(push[1][6]).toBe(CTRL_IN_CASE_TONE_VOLUME);
    expect(push[1][7]).toBe(40);
  });

  it("defaults to enabled at full volume (retail out-of-box state)", () => {
    const push = buildCaseSoundStatePush(defaultCaseSoundState());
    expect(push[0][7]).toBe(AACP_BOOL_ON);
    expect(push[1][7]).toBe(100);
  });
});

describe("write handling", () => {
  it("applies a 0x31 write and echoes it in control-command shape", () => {
    const state = defaultCaseSoundState();
    const { events, responses } = handleCaseSoundPacket(
      state,
      caseToneConfigPacket(false),
    );
    expect(state.caseToneEnabled).toBe(false);
    expect(events).toEqual([
      { kind: "control-write", identifier: CTRL_IN_CASE_TONE_CONFIG, value: AACP_BOOL_OFF },
    ]);
    expect(hex(responses[0])).toBe(hex(caseToneConfigPacket(false)));
  });

  it("applies a 0x40 volume write", () => {
    const state = defaultCaseSoundState();
    handleCaseSoundPacket(state, caseToneVolumePacket(25));
    expect(state.caseToneVolume).toBe(25);
  });

  it("keeps the 12 3A bearer and the 0x31 state in sync", () => {
    const state = defaultCaseSoundState();
    const { events, responses } = handleCaseSoundPacket(
      state,
      caseChargingSoundPacket(false),
    );
    expect(state.caseToneEnabled).toBe(false);
    expect(events).toEqual([{ kind: "charging-sound-write", enabled: false }]);
    // Next state push / readback must agree with the 12 3A write.
    expect(hex(responses[0])).toBe(hex(caseToneConfigPacket(false)));
    expect(buildCaseSoundStatePush(state)[0][7]).toBe(AACP_BOOL_OFF);
  });

  it("ignores unrelated control identifiers and non-AACP packets", () => {
    const state = defaultCaseSoundState();
    const other = new Uint8Array([
      0x04, 0x00, 0x04, 0x00, 0x09, 0x00, 0x0d, 0x02, 0x00, 0x00, 0x00,
    ]);
    expect(handleCaseSoundPacket(state, other).events[0].kind).toBe("ignored");
    expect(
      handleCaseSoundPacket(state, new Uint8Array([0x05, 0x5a, 0x01])).events[0]
        .kind,
    ).toBe("ignored");
    expect(state).toEqual(defaultCaseSoundState());
  });
});

describe("D1 — lid events never play a sound", () => {
  const state = defaultCaseSoundState();
  it("lid open is silent when not pairing", () => {
    expect(caseSoundPlays(state, "lid-open", { pairingModeActive: false })).toBe(false);
  });
  it("lid open is silent even in pairing mode — the pairing-enter event, not the lid, carries the sound", () => {
    expect(caseSoundPlays(state, "lid-open", { pairingModeActive: true })).toBe(false);
    expect(caseSoundPlays(state, "pairing-enter", { pairingModeActive: true })).toBe(true);
  });
  it("lid close is always silent", () => {
    expect(caseSoundPlays(state, "lid-close", { pairingModeActive: true })).toBe(false);
    expect(caseSoundPlays(state, "lid-close", { pairingModeActive: false })).toBe(false);
  });
  it("pairing-enter outside pairing mode is silent", () => {
    expect(caseSoundPlays(state, "pairing-enter", { pairingModeActive: false })).toBe(false);
  });
});

describe("D2 — charging-sound toggle no longer lumps all case sounds", () => {
  it("turning Charging Case Sounds (0x31) off silences charging/low-battery only", () => {
    const state: AacpCaseSoundState = {
      ...defaultCaseSoundState(),
      caseToneEnabled: false,
    };
    const ctx = { pairingModeActive: true };
    expect(caseSoundPlays(state, "charging-start", ctx)).toBe(false);
    expect(caseSoundPlays(state, "low-battery", ctx)).toBe(false);
    // Pairing and Find My survive — the retail split.
    expect(caseSoundPlays(state, "pairing-enter", ctx)).toBe(true);
    expect(caseSoundPlays(state, "find-my-chirp", ctx)).toBe(true);
  });

  it("the vendor master switch (YFY 23) still mutes everything", () => {
    const state: AacpCaseSoundState = {
      ...defaultCaseSoundState(),
      vendorCaseChimeEnabled: false,
    };
    const ctx = { pairingModeActive: true };
    for (const t of [
      "pairing-enter",
      "charging-start",
      "low-battery",
      "find-my-chirp",
    ] as const) {
      expect(caseSoundPlays(state, t, ctx)).toBe(false);
    }
  });

  it("with both switches on, every retail trigger plays", () => {
    const state = defaultCaseSoundState();
    const ctx = { pairingModeActive: true };
    for (const t of [
      "pairing-enter",
      "charging-start",
      "low-battery",
      "find-my-chirp",
    ] as const) {
      expect(caseSoundPlays(state, t, ctx)).toBe(true);
    }
  });
});
