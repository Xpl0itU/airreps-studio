/**
 * AACP case-sound surface — reference model for the retail "Charging Case
 * Sounds" behaviour that the TigerBuilder buds do not implement today.
 *
 * Background (full analysis: ~/workspace/airreps/case-analysis.md):
 *
 *   - On genuine AirPods Pro 2/3, the case is a computer with its own
 *     speaker. The host-facing control for its charging sounds is AACP
 *     control command (opcode 0x0009) identifier 0x31 "In Case Tone
 *     config" (bool, 01=on / 02=off), with 0x40 "In Case Tone Volume"
 *     (0–100) as its companion. The bud firmware persists them as the
 *     NVRAM keys `caseTone` / `caseVol` (distinct from `chimeVol`, the
 *     *buds'* chime volume, control 0x1F). A second, older bearer for the
 *     same charging-sound setting is the `12 3A 00 01 00 08 [setting]`
 *     packet documented by LibrePods (00=on / 01=off — note the inverted
 *     polarity vs control commands).
 *   - iOS enables its "Charging Case Sounds" toggle when the accessory
 *     presents a speaker-case model identity (AACP 0x001D), pushes its
 *     0x31/0x40 state after the 0x000F notification registration, and
 *     reports a coupled case (case battery component 0x08, case identity
 *     / version). TB buds do none of the AACP part — their only case-sound
 *     control is the proprietary YFY setting id 23 (CASE_CHIME), a single
 *     bool that gates every case-associated sound at once (defect D2),
 *     and iOS therefore greys the toggle out (defect D3).
 *   - Retail sound gating is per-event, not global: lid open/close alone
 *     never plays a sound; charging-start and low-battery tones are the
 *     ones governed by the case-tone toggle; pairing and Find My sounds
 *     are not (Find My is explicitly exempt from the mute). TB instead
 *     plays its connect prompt on every lid open because lid-open is only
 *     visible to the buds as a charger/VBUS wake into the connectable
 *     state (defect D1).
 *
 * This module models the bud-side AACP behaviour a firmware patch would
 * need (state, state push, write handling, the 12 3A bearer) plus the
 * per-event sound gate that splits the YFY CASE_CHIME master switch from
 * the AACP case-tone toggle. It is a *model* for testing and for the
 * patch design in case-analysis.md — not firmware code, and it never
 * touches a real device.
 */

/* ------------------------------------------------------------------ */
/* Wire constants                                                      */
/* ------------------------------------------------------------------ */

/** AACP packet header prefix (L2CAP PSM 0x1001). */
export const AACP_HEADER = [0x04, 0x00, 0x04, 0x00] as const;

/** AACP opcode for control commands. */
export const AACP_OPCODE_CONTROL = 0x0009;

/** Control identifier: in-case tone (charging case sounds) on/off. */
export const CTRL_IN_CASE_TONE_CONFIG = 0x31;
/** Control identifier: in-case tone volume, 0–100. */
export const CTRL_IN_CASE_TONE_VOLUME = 0x40;
/** Control identifier: the *buds'* chime volume (NOT the case setting). */
export const CTRL_CHIME_VOLUME = 0x1f;

/** AACP boolean encoding for control commands: 0x01 on, 0x02 off. */
export const AACP_BOOL_ON = 0x01;
export const AACP_BOOL_OFF = 0x02;

/**
 * Legacy/direct bearer for the charging-case-sound setting, as documented
 * by LibrePods ("Toggle case charging sounds", AAP Definitions):
 * `12 3A 00 01 00 08 [setting]`, setting 0x00 = on, 0x01 = off.
 * Note the polarity is inverted relative to AACP control booleans.
 */
export const CASE_CHARGING_SOUND_PACKET_PREFIX = [
  0x12, 0x3a, 0x00, 0x01, 0x00, 0x08,
] as const;
export const CASE_CHARGING_SOUND_ON = 0x00;
export const CASE_CHARGING_SOUND_OFF = 0x01;

/** YFY setting id of the existing TB vendor master switch (CASE_CHIME). */
export const YFY_CASE_CHIME_ID = 23;

/* ------------------------------------------------------------------ */
/* State                                                               */
/* ------------------------------------------------------------------ */

export interface AacpCaseSoundState {
  /** AACP 0x31 — "Charging Case Sounds" toggle as iOS sees it. */
  caseToneEnabled: boolean;
  /** AACP 0x40 — in-case tone volume, 0–100. */
  caseToneVolume: number;
  /**
   * TB vendor master switch (YFY setting 23). On stock TB firmware this
   * single bool gates ALL case-associated sounds (defect D2). In the
   * retail-matched model it remains a master mute for vendor control,
   * while the AACP case-tone toggle governs only the charging/low-batt
   * tones — the split D2 asks for.
   */
  vendorCaseChimeEnabled: boolean;
}

export function defaultCaseSoundState(): AacpCaseSoundState {
  return {
    caseToneEnabled: true,
    caseToneVolume: 100,
    vendorCaseChimeEnabled: true,
  };
}

/* ------------------------------------------------------------------ */
/* Packet construction / parsing                                       */
/* ------------------------------------------------------------------ */

function controlPacket(identifier: number, value: number): Uint8Array {
  // 04 00 04 00 | 09 00 | [id][d1][d2][d3][d4]  (d2..d4 = 0 here)
  return new Uint8Array([
    ...AACP_HEADER,
    AACP_OPCODE_CONTROL & 0xff,
    (AACP_OPCODE_CONTROL >> 8) & 0xff,
    identifier,
    value,
    0x00,
    0x00,
    0x00,
  ]);
}

export function caseToneConfigPacket(enabled: boolean): Uint8Array {
  return controlPacket(
    CTRL_IN_CASE_TONE_CONFIG,
    enabled ? AACP_BOOL_ON : AACP_BOOL_OFF,
  );
}

export function caseToneVolumePacket(volume: number): Uint8Array {
  const v = Math.max(0, Math.min(100, Math.round(volume)));
  return controlPacket(CTRL_IN_CASE_TONE_VOLUME, v);
}

export function caseChargingSoundPacket(enabled: boolean): Uint8Array {
  return new Uint8Array([
    ...CASE_CHARGING_SOUND_PACKET_PREFIX,
    enabled ? CASE_CHARGING_SOUND_ON : CASE_CHARGING_SOUND_OFF,
  ]);
}

/**
 * The state push a genuine bud sends after the host's 0x000F
 * notification registration: its current value for every supported
 * control identifier. For the case-sound surface that is 0x31 + 0x40.
 * This push is the leg TB is missing for D3 — without it iOS has no
 * state to attach the "Charging Case Sounds" toggle to.
 */
export function buildCaseSoundStatePush(
  state: AacpCaseSoundState,
): Uint8Array[] {
  return [
    caseToneConfigPacket(state.caseToneEnabled),
    caseToneVolumePacket(state.caseToneVolume),
  ];
}

export type AacpCaseSoundEvent =
  | { kind: "control-write"; identifier: number; value: number }
  | { kind: "charging-sound-write"; enabled: boolean }
  | { kind: "ignored"; reason: string };

function isControlPacket(pkt: Uint8Array): boolean {
  return (
    pkt.length >= 11 &&
    pkt[0] === AACP_HEADER[0] &&
    pkt[1] === AACP_HEADER[1] &&
    pkt[2] === AACP_HEADER[2] &&
    pkt[3] === AACP_HEADER[3] &&
    (pkt[4] | (pkt[5] << 8)) === AACP_OPCODE_CONTROL
  );
}

function isCaseChargingSoundPacket(pkt: Uint8Array): boolean {
  if (pkt.length !== CASE_CHARGING_SOUND_PACKET_PREFIX.length + 1) {
    return false;
  }
  return CASE_CHARGING_SOUND_PACKET_PREFIX.every((b, i) => pkt[i] === b);
}

/**
 * Handle one inbound AACP packet against the case-sound state.
 * Returns the events recognised and the response packets to send back
 * (genuine buds echo a control change with the same packet shape).
 * State is mutated in place; the two bearers (0x31 and 12 3A) are kept
 * in sync because they describe the same setting.
 */
export function handleCaseSoundPacket(
  state: AacpCaseSoundState,
  pkt: Uint8Array,
): { events: AacpCaseSoundEvent[]; responses: Uint8Array[] } {
  const events: AacpCaseSoundEvent[] = [];
  const responses: Uint8Array[] = [];

  if (isCaseChargingSoundPacket(pkt)) {
    const enabled = pkt[6] === CASE_CHARGING_SOUND_ON;
    state.caseToneEnabled = enabled;
    events.push({ kind: "charging-sound-write", enabled });
    // Keep the control-command view consistent for the next state push.
    responses.push(caseToneConfigPacket(enabled));
    return { events, responses };
  }

  if (isControlPacket(pkt)) {
    const identifier = pkt[6];
    const value = pkt[7];
    if (identifier === CTRL_IN_CASE_TONE_CONFIG) {
      state.caseToneEnabled = value === AACP_BOOL_ON;
      events.push({ kind: "control-write", identifier, value });
      responses.push(caseToneConfigPacket(state.caseToneEnabled));
    } else if (identifier === CTRL_IN_CASE_TONE_VOLUME) {
      state.caseToneVolume = Math.max(0, Math.min(100, value));
      events.push({ kind: "control-write", identifier, value });
      responses.push(caseToneVolumePacket(state.caseToneVolume));
    } else {
      events.push({
        kind: "ignored",
        reason: `unsupported control identifier 0x${identifier.toString(16)}`,
      });
    }
    return { events, responses };
  }

  events.push({ kind: "ignored", reason: "not a case-sound packet" });
  return { events, responses };
}

/* ------------------------------------------------------------------ */
/* Per-event sound gate (the retail behaviour D1/D2 are measured by)   */
/* ------------------------------------------------------------------ */

export type CaseSoundTrigger =
  | "lid-open"
  | "lid-close"
  | "pairing-enter"
  | "charging-start"
  | "low-battery"
  | "find-my-chirp";

export interface CaseSoundContext {
  /**
   * True only while the pair is actually in pairing mode (deliberate
   * pairing entry / first-time out-of-box flow) — NOT merely because the
   * lid opened. This distinction is the D1 fix.
   */
  pairingModeActive: boolean;
}

/**
 * Decide whether a case-associated sound plays for a trigger, under
 * retail semantics layered over the TB vendor master switch:
 *
 *   - lid open/close alone: never a sound (retail; the D1 defect is the
 *     connect prompt firing on the lid-open wake transition instead).
 *   - pairing-enter: a sound only in pairing mode, gated by the vendor
 *     master switch only — the charging-sounds toggle does NOT apply.
 *   - charging-start / low-battery: gated by BOTH the vendor master
 *     switch and the AACP case-tone toggle (0x31). This split is the
 *     D2 fix: turning "Charging Case Sounds" off must not silence
 *     pairing, and the vendor switch remains an overall mute.
 *   - find-my-chirp: exempt from the case-tone toggle (retail behaviour);
 *     still subject to the vendor master switch in this model.
 */
export function caseSoundPlays(
  state: AacpCaseSoundState,
  trigger: CaseSoundTrigger,
  ctx: CaseSoundContext,
): boolean {
  switch (trigger) {
    case "lid-open":
    case "lid-close":
      return false;
    case "pairing-enter":
      return ctx.pairingModeActive && state.vendorCaseChimeEnabled;
    case "charging-start":
    case "low-battery":
      return state.vendorCaseChimeEnabled && state.caseToneEnabled;
    case "find-my-chirp":
      return state.vendorCaseChimeEnabled;
  }
}
