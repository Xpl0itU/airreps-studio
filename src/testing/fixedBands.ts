/** Earbuds with fixed bands, built from what a Pro 3 V7 Huilian reported (AR-BC4D42). */
import { HuilianDemoTransport } from "../lib/demo/huilian";
import type { HuilianCustomEqCapabilities } from "../lib/huilian";

export const FIXED_BANDS: HuilianCustomEqCapabilities = {
  freqCount: 14,
  paramTypes: [2],
  supportsPreGain: false,
  supportsFilterType: false,
};

export const FIXED_FREQS = [25, 50, 75, 150, 300, 600, 1000, 2000, 3000, 6000, 8000, 10000, 12000, 16000];

/** The 464 bytes these earbuds keep: no checksums, and frequency, gain, width and kind of every band. */
export function fourteenBands(gains: Record<number, number> = {}): Uint8Array {
  const file = new Uint8Array(464);
  const view = new DataView(file.buffer);
  file.set([0x55, 0x44, 0x45, 0x51, 2, 1, 0, 0, 16, 0, 56, 0]);
  FIXED_FREQS.forEach((freq, band) =>
    [[0, freq], [2, gains[band] ?? 0], [1, 0.75], [3, 0]].forEach(([kind, value], i) => {
      const at = 16 + (band * 4 + i) * 8;
      file.set([0, kind, band], at);
      view.setFloat32(at + 4, value, true);
    }),
  );
  return file;
}

/** Answers 1 to a file that isn't "user defined", and still takes its bytes. */
export class FixedBandsTransport extends HuilianDemoTransport {
  /** The gains that play, by band. */
  readonly playing = Array(14).fill(0) as number[];
  refuses = false;

  constructor() {
    super();
    this.customEqFlash = fourteenBands({ 0: -3.7 });
  }

  override async write(data: Uint8Array): Promise<void> {
    const [, cmd, , packet] = data;
    if (cmd === 0x92) return this.reply(0x92, Uint8Array.of(14, 1, 2));
    if (cmd === 0xa3) {
      for (let at = 3; at + 8 <= data.length; at += 8) {
        this.playing[data[at + 2]] = new DataView(data.buffer, data.byteOffset).getFloat32(at + 4, true);
      }
      return this.reply(0xa3, Uint8Array.of(0));
    }
    if (cmd === 0xa4) {
      if (!this.refuses) this.customEqFlash.set(data.subarray(4), packet * 64);
      const own = String.fromCharCode(...this.customEqFlash.subarray(0, 4)) === "UDEQ";
      return this.reply(0xa4, Uint8Array.of(this.refuses || !own ? 1 : 0));
    }
    return super.write(data);
  }
}
