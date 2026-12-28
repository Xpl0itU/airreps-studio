/**
 * What earbuds with ULTRA v1.8T11 say while an iPhone and a Mac take turns, for the demo and for tests.
 * Made up after the firmware report: nobody has recorded real ones yet. After each choice of a round the
 * Mac plays and the iPhone takes the sound over. Only with repair A do the earbuds know that the Mac
 * plays, and pause it. With A alone the other earbud stays behind, with both it is brought back.
 */

const PHONE = 1;
const MAC = 2;
const PHONE_ID = 0x792e;

type Change = Partial<Pick<TwoDevicesDemo, "devices" | "linkedTo" | "meantFor" | "hasSound">>;

/** Half a byte: the link is possible, meant for this device, on. */
const link = (demo: TwoDevicesDemo, device: number) =>
  8 | (demo.meantFor === device ? 4 : 0) | (demo.linkedTo === device ? 3 : 0);

export class TwoDevicesDemo {
  /** Bit 0 is repair A, bit 1 repair B. A fresh earbud has both off. */
  switches = 0;
  /** The state bytes of device 1 to 3: the iPhone is paused, the Mac is heard. */
  devices: readonly number[] = [0xc2, 0xe7, 0];
  linkedTo = MAC;
  meantFor = MAC;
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
        ...[0x0d, 0x44, 0x02, this.number++, ms, ms >> 8, ms >> 16, step, device, detail, id, id >> 8],
        ...[...this.devices, link(this, PHONE) | (link(this, MAC) << 4), this.hasSound, this.switches],
      ]),
    );
  }

  /** Whether `value` is one of its commands. The line for it follows the usual answer. */
  command(value: number): boolean {
    if (value < 0xd0 || value > 0xd4) return false;
    const bit = value < 0xd2 ? 1 : 2;
    if (value < 0xd4) this.switches = value & 1 ? this.switches | bit : this.switches & ~bit;
    if (bit === 2 && value < 0xd4) this.takeTurns((this.switches & 1) !== 0, (this.switches & 2) !== 0);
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

  private takeTurns(asksAgain: boolean, triesAgain: boolean): void {
    this.stop();
    const mac = asksAgain ? 0xe5 : 0xe7;
    Object.assign(this, { devices: [0xc2, mac, 0], linkedTo: MAC, meantFor: MAC, hasSound: MAC } satisfies Change);
    // The Mac refuses the order to say when it plays. Only repair A asks for its state then.
    this.at(500, {}, [9, MAC, 0x03]);
    this.at(540, {}, [10, MAC, 0x91]);
    if (asksAgain) {
      this.at(600, {}, [9, MAC, 0x05]);
      this.at(640, {}, [10, MAC, 0x31]);
    }
    this.at(1000, {}, [1, PHONE, 0x10], { devices: [0xce, mac, 0] });
    if (asksAgain) this.at(1060, {}, [4, MAC, 0x46]);
    this.at(1080, {}, [6, MAC, 0x61]);
    this.at(1120, { devices: [0xe6, mac & ~0x20, 0], hasSound: PHONE, meantFor: PHONE }, [5, PHONE]);
    this.at(1130, {}, [3, PHONE, 0x01], { devices: [0xe5, mac & ~0x20, 0] });
    const moved = asksAgain ? 2250 : 1200;
    if (asksAgain) this.at(2120, {}, [11, PHONE, triesAgain ? 0x2f : 0x27]);
    if (!asksAgain || triesAgain) {
      this.at(moved, {}, [7, PHONE, 0x50]);
      this.at(moved + 90, { linkedTo: PHONE }, [7, PHONE, 0x60]);
      this.at(moved + 100, {}, [6, PHONE, 0x62]);
    }
    if (!asksAgain) return;
    this.at(1600, { devices: [0xe5, 0xc6, 0] }, [3, MAC, 0x02]);
    this.at(2500, {}, [2, MAC], { devices: [0xe5, 0xc2, 0] });
  }
}
