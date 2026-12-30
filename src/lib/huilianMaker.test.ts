import { readFileSync } from "node:fs";
import { afterEach, describe, expect, it } from "vitest";
import { closeSessions, huilianSession } from "../testing/soundSessions";
import { HuilianDemoTransport, makerSoundFile, type MakerBand } from "./demo/huilian";
import { parseHuilianMaker, readHuilianMaker } from "./huilianMaker";
import { HUILIAN_UP_HEADER_LENGTH, parseHuilianUpPackage } from "./huilianFota";

afterEach(closeSessions);

/** The maker's sounds inside a stock firmware package. */
async function stock(name: string): Promise<Uint8Array> {
  const { partitions, rawBytes } = await parseHuilianUpPackage(new Uint8Array(readFileSync(`public/firmware/${name}_stock.up`)));
  const { offset, length } = partitions.find((p) => p.tag === "EQ2P")!;
  return rawBytes.slice(HUILIAN_UP_HEADER_LENGTH + offset, HUILIAN_UP_HEADER_LENGTH + offset + length);
}

describe("the maker's sound in the file of Huilian earbuds", () => {
  it("is the first list, with its level, and not the last one", () => {
    const sound = parseHuilianMaker(makerSoundFile())!;
    expect(sound.gainDb).toBe(-5);
    // Flat bands change nothing, so only the others count.
    expect(sound.bands.map((b) => [b.freq, b.gain])).toEqual([
      [25, 1.5], [50, 3], [150, -1.5], [300, -3], [600, -1], [2000, 2], [3000, 4], [6000, -2.5], [8000, 1.5], [12000, 2],
    ]);
    expect(sound.bands.every((b) => b.type === "peaking")).toBe(true);
  });

  it("is read out of real packages", async () => {
    const sound = parseHuilianMaker(await stock("huilian_h2spro"))!;
    expect(sound.gainDb).toBeCloseTo(-4.56);
    expect(sound.bands).toHaveLength(10);
    // Two of its bands with a gain leave out their width, and nobody knows what the earbuds take then.
    expect(parseHuilianMaker(await stock("huilian_a10"))).toBeNull();
  });

  it("has only peaks when the kind of filter is 0 for every band", () => {
    expect(parseHuilianMaker(makerSoundFile({ type: 0 }))!.bands.every((b) => b.type === "peaking")).toBe(true);
    expect(parseHuilianMaker(makerSoundFile({ type: 2 }))!.bands.every((b) => b.type === "highshelf")).toBe(true);
  });

  it("is not guessed from anything else", () => {
    const whole = makerSoundFile();
    const changed = (at: number, value: number) => whole.map((b, i) => (i === at ? value : b));
    const odd = (band: MakerBand) => parseHuilianMaker(makerSoundFile({ bands: [band] }));
    expect(odd([1000, 3, 1])).not.toBeNull();
    expect(odd([1000, 40, 1])).toBeNull();
    expect(odd([1000, NaN, 1])).toBeNull();
    expect(odd([0, 3, 1])).toBeNull();
    expect(odd([1000, 3, 0])).toBeNull();
    expect(odd([1000, 0, 1])).toBeNull();
    expect(parseHuilianMaker(makerSoundFile({ type: 5 }))).toBeNull();
    expect(parseHuilianMaker(makerSoundFile({ inputDb: 90 }))).toBeNull();
    expect(parseHuilianMaker(changed(0, 0x55))).toBeNull();
    expect(parseHuilianMaker(changed(10, 1))).toBeNull();
    expect(parseHuilianMaker(whole.subarray(0, 300))).toBeNull();
    expect(parseHuilianMaker(new Uint8Array(200).fill(0xff))).toBeNull();
    expect(parseHuilianMaker(new Uint8Array())).toBeNull();
  });
});

describe("reading it from the earbuds", () => {
  it("takes the part that is needed and no more", async () => {
    const { session, buds } = await huilianSession();
    let bytes = 0;
    const write = buds.write.bind(buds);
    buds.write = async (data) => {
      if (data[1] === 0x83) bytes += new DataView(data.buffer, data.byteOffset).getUint32(6, true);
      return write(data);
    };
    const sound = await readHuilianMaker(session.hl);
    expect(sound!.bands).toEqual(parseHuilianMaker(buds.makerFlash)!.bands);
    expect(bytes).toBeLessThan(1100);
  });

  it("finds nothing where another file lies, or none", async () => {
    for (const maker of [new HuilianDemoTransport().customEqFlash, new Uint8Array(8), new Uint8Array(4172).fill(0xff)]) {
      const { session } = await huilianSession(new HuilianDemoTransport({ maker }));
      expect(await readHuilianMaker(session.hl)).toBeNull();
    }
  });
});
