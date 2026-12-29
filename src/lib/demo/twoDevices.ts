/**
 * What earbuds with ULTRA v1.8T12 say while an iPhone and a Mac take turns, for the demo and for tests.
 * Made up after the firmware report and after what an iPhone and a Windows PC did in #84. After each
 * choice of a round the Mac plays, and play is pressed on the iPhone while its stream is still open. Only
 * with repair C does the sound move at once, otherwise it waits for the Mac to stop. Only with repair A
 * do the earbuds know that the Mac plays, and pause it. In round 2 the other earbud follows late.
 */

const PHONE = 1;
const MAC = 2;
const PHONE_ID = 0x792e;
/** The bits of `switches`, as in the last byte of a line. */
const A = 1;
const C = 2;
const D = 4;
const BIT: Record<number, number> = { 0xd0: A, 0xd1: A, 0xd2: C, 0xd3: C, 0xd5: D, 0xd6: D };
const ON = [0xd1, 0xd3, 0xd6];

type Change = Partial<Pick<TwoDevicesDemo, "devices" | "linkedTo" | "meantFor" | "hasSound">>;

/** Half a byte: the link is possible, meant for this device, on. */
const link = (demo: TwoDevicesDemo, device: number) =>
  8 | (demo.meantFor === device ? 4 : 0) | (demo.linkedTo === device ? 3 : 0);

export class TwoDevicesDemo {
  /** A fresh earbud has all of them off. */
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
        ...[0x0d, 0x44, 0x03, this.number++, ms, ms >> 8, ms >> 16, step, device, detail, id, id >> 8],
        ...[...this.devices, link(this, PHONE) | (link(this, MAC) << 4), this.hasSound, this.switches],
      ]),
    );
  }

  /** Whether `value` is one of its commands. The line for it follows the usual answer. */
  command(value: number): boolean {
    if (value < 0xd0 || value > 0xd6) return false;
    const bit = BIT[value] ?? 0;
    this.switches = ON.includes(value) ? this.switches | bit : this.switches & ~bit;
    // The last command of a round.
    if (bit === D) this.takeTurns();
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

  private takeTurns(): void {
    this.stop();
    const asksAgain = (this.switches & A) !== 0;
    const mac = asksAgain ? 0xe5 : 0xe7;
    Object.assign(this, { devices: [0xde, mac, 0], linkedTo: MAC, meantFor: MAC, hasSound: MAC } satisfies Change);
    // The Mac refuses the order to say when it plays. Only repair A asks for its state then.
    this.at(500, {}, [9, MAC, 0x03]);
    this.at(540, {}, [10, MAC, 0x91]);
    if (asksAgain) {
      this.at(600, {}, [9, MAC, 0x05]);
      this.at(640, {}, [10, MAC, 0x31]);
    }
    // Play is pressed on the iPhone.
    this.at(1000, {}, [10, PHONE, 0x21]);
    this.at(1001, {}, [9, PHONE, 0x03]);
    this.at(1002, { devices: [0xdd, mac, 0] }, [3, PHONE, 0x01]);
    if (this.switches & C) {
      this.at(1400, {}, [12, PHONE]);
      this.move(1420, mac, asksAgain, this.switches & D ? 100 : 4600);
    } else {
      this.at(6000, {}, [2, MAC], { devices: [0xdd, 0xc3, 0] });
      this.move(6020, 0xc3, false, 100);
    }
  }

  /** The iPhone gets the sound, and the other earbud follows after `linkAfter` milliseconds. */
  private move(ms: number, mac: number, pausesMac: boolean, linkAfter: number): void {
    const waiting = mac & ~0x20;
    if (pausesMac) this.at(ms + 10, {}, [4, MAC, 0x46]);
    this.at(ms + 20, {}, [6, MAC, 0x61]);
    this.at(ms + 60, { devices: [0xe5, waiting, 0], hasSound: PHONE, meantFor: PHONE }, [5, PHONE]);
    this.at(ms + linkAfter, {}, [7, PHONE, 0x50]);
    if (linkAfter > 3000) this.at(ms + 3000, {}, [11, PHONE, 0x87]);
    this.at(ms + linkAfter + 90, { linkedTo: PHONE }, [7, PHONE, 0x60]);
    this.at(ms + linkAfter + 100, {}, [6, PHONE, 0x62]);
    if (!pausesMac) return;
    this.at(ms + 500, { devices: [0xe5, 0xc6, 0] }, [3, MAC, 0x02]);
    this.at(ms + 1500, {}, [2, MAC], { devices: [0xe5, 0xc2, 0] });
  }
}
