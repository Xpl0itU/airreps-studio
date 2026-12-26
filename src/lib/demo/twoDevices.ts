/**
 * What earbuds with ULTRA v1.8T10 say while an iPhone and a Mac take turns, for the demo and for tests.
 * Made up after the firmware report: nobody has recorded real ones yet. After each choice of a round the
 * Mac plays and the iPhone takes the sound over. With both changes on, the other earbud stays behind.
 */

const PHONE = 1;
const MAC = 2;
const PHONE_ID = 0x792e;

type Change = Partial<Pick<TwoDevicesDemo, "devices" | "otherFollows" | "hasSound">>;

export class TwoDevicesDemo {
  /** Bit 0 is change A, bit 1 change B. A fresh earbud has both off. */
  switches = 0;
  /** The state bytes of device 1 to 3: the iPhone is paused, the Mac plays and is heard. */
  devices: readonly number[] = [0x82, 0xa5, 0];
  otherFollows = MAC;
  hasSound = MAC;
  number = 0;
  startedAt = Date.now() - 95_000;
  private timers: ReturnType<typeof setTimeout>[] = [];

  constructor(private readonly send: (payload: Uint8Array) => void) {}

  say(step: number, device = 0, detail = 0): void {
    const ms = Date.now() - this.startedAt;
    const id = device === PHONE ? PHONE_ID : 0;
    this.send(
      new Uint8Array([
        ...[0x0d, 0x44, 0x01, this.number++, ms, ms >> 8, ms >> 16, step, device, detail, id, id >> 8],
        ...[...this.devices, 0x30 | this.otherFollows, this.hasSound, this.switches],
      ]),
    );
  }

  /** Whether `value` is one of its commands. The line for it follows the usual answer. */
  command(value: number): boolean {
    if (value < 0xd0 || value > 0xd4) return false;
    const bit = value < 0xd2 ? 1 : 2;
    if (value < 0xd4) this.switches = value & 1 ? this.switches | bit : this.switches & ~bit;
    if (bit === 2 && value < 0xd4) this.takeTurns(this.switches === 3);
    this.later(60, () => this.say(8));
    return true;
  }

  stop(): void {
    this.timers.forEach(clearTimeout);
    this.timers = [];
  }

  private later(ms: number, run: () => void): void {
    this.timers.push(setTimeout(run, ms));
  }

  /** `before` is what has changed when the line is sent, `after` what the step itself changes. */
  private at(ms: number, before: Change, [step, device, detail]: [number, number, number?], after: Change = {}): void {
    this.later(ms, () => {
      Object.assign(this, before);
      this.say(step, device, detail);
      Object.assign(this, after);
    });
  }

  private takeTurns(oneStaysBehind: boolean): void {
    this.stop();
    Object.assign(this, { devices: [0x82, 0xa5, 0], otherFollows: MAC, hasSound: MAC } satisfies Change);
    this.at(700, { devices: [0x81, 0xa5, 0] }, [3, PHONE, 0x01]);
    this.at(1000, {}, [1, PHONE], { devices: [0x8d, 0xa5, 0] });
    this.at(1060, {}, [4, MAC, 0x46]);
    this.at(1080, {}, [6, MAC, 0x61]);
    this.at(1120, { devices: [0xa5, 0x85, 0], hasSound: PHONE }, [5, PHONE]);
    if (!oneStaysBehind) {
      this.at(1200, {}, [7, PHONE, 0x50], { otherFollows: PHONE });
      this.at(1290, {}, [7, PHONE, 0x60]);
      this.at(1300, {}, [6, PHONE, 0x62]);
    }
    this.at(1600, { devices: [0xa5, 0x86, 0] }, [3, MAC, 0x02]);
    this.at(2100, {}, [2, MAC], { devices: [0xa5, 0x82, 0] });
  }
}
