/**
 * NVDM-area capture payoff (Task BT) — the end-to-end path the Lab
 * tab's "Dump NVDM area" button exists for:
 *
 *   virtual device (seeded with the stock NVDM segment)
 *     → dumpNvdmArea() over the RACE wire (src/lib/dumper.ts)
 *     → Ab1571Machine.setNvdmArea() (the dumped bytes loaded into
 *       the emulator's flash store in place of the FOTA template)
 *     → the stock boot, under synthetic factory state, consumes
 *       the loaded area.
 *
 * What this proves, exactly:
 *   - the capture is byte-faithful end to end: the boot driven by
 *     the dumped bytes is instruction-identical to the boot driven
 *     by the package's own segment — NVDM init builds the by-name
 *     directory in full from the loaded area (320 entries, marker
 *     0xFC), the AB15/"2000" verify passes (its success accessor
 *     runs), and host-init's factory-config persistence saves all
 *     three of its items through the by-name write entry and the
 *     NVDM write engine against the loaded area, each append
 *     verifying and committing.
 *   - Any byte dropped, shifted or transformed anywhere in the
 *     dumper → file → load path would move or break that
 *     trajectory; the pin is the fidelity proof.
 *
 * The trajectory's end changed with Task BU: the wall this test
 * originally pinned (the write engine's commit assert at
 * 9,665,632) was an emulator defect — the CM4 core decoded every
 * VSTR as a VLDR, corrupting the engine's slice-length argument
 * — not the genuine-state wall Task BS/BT took it for. With the
 * core fixed, the persistence writes complete against the
 * template area itself, and the run's first assert is the next
 * wall: the line-501-triple assert from the AB15 verify (LR
 * 0x081D4D0D) at instruction 11,604,474, recorded in the Task BU
 * addendum in docs/fault-model.md. (Task CH re-pinned the wall
 * to 21,048,669 when the GPT counters moved to their proven
 * 32.768 kHz rate; the delta is entirely in the shared boot
 * prefix — see NEXT_WALL_INSTRUCTION.) The genuine NVDM capture
 * remains on the genuine path (road-to-stack item 3): it is no
 * longer the append's blocker, and together with the genuine
 * security registers it settles what the genuine trajectory does
 * at and past that verify. This test is a scratch-verified
 * payoff of the capture/load path, NOT a pinned boot state: no
 * genuine pin, gate, or the custom-firmware build uses
 * setNvdmArea.
 *
 * Skip-if-absent: needs the corpus (package + raw) and the
 * source-built boot region (decomp/tools/bootregion_build.py).
 */
import { describe, it, expect } from "vitest";
import { existsSync, readFileSync } from "node:fs";
import { resolve } from "node:path";
import { Ab1571Machine, NVDM_AREA_PHYS, NVDM_AREA_LENGTH } from "./machine";
import { loadAb157xImage } from "./ab157x";
import { VirtualTbDevice } from "./virtualDevice";
import { RaceClient } from "../src/lib/race";
import {
  NVDM_AREA_START_ADDR,
  dumpNvdmArea,
} from "../src/lib/dumper";

const CORPUS = resolve(process.cwd(), "..", "firmware");
const PKG_865 = resolve(process.cwd(), "public", "firmware", "V310.1.865.10_fota.bin");
const RAW_865 = resolve(CORPUS, "unpacked_V310.1.865.10_fota.bin.raw");
const BUILT = resolve(process.cwd(), "decomp", "build", "bootregion", "bootregion.bin");
const haveAll = existsSync(RAW_865) && existsSync(PKG_865) && existsSync(BUILT);

const ASSERT_ENTRY = 0x08267e20;
const VERIFY_OK = 0x081e63e0; // AB15 verify success accessor (Task BR)
const WRITE_ENTRY = 0x081e7454; // by-name write entry (Task BS)
const WRITE_ENGINE = 0x081e6ec0; // NVDM write engine (Task BS)
const NEXT_WALL_INSTRUCTION = 21_048_669; // post-BU wall (verify assert); re-pinned by Task CH from 11,604,474 (GPT counters at their proven 32.768 kHz rate — the whole +9,444,195 delta sits in the boot prefix shared with the genuine mapped trajectory, whose own assert moved by the identical delta; the persistence tail past it is instruction-identical)
const NEXT_WALL_LR = 0x081d4d0d; // inside the AB15 verify (Task BT/BN)

function stockNvdmSegment(): Uint8Array {
  const pkg = new Uint8Array(readFileSync(PKG_865));
  const raw = new Uint8Array(readFileSync(RAW_865));
  const img = loadAb157xImage(pkg, raw);
  const seg = img.segments.find((s) => s.dstAddress === NVDM_AREA_PHYS)!;
  expect(seg.length).toBe(NVDM_AREA_LENGTH);
  return raw.subarray(seg.unpackedOffset, seg.unpackedOffset + NVDM_AREA_LENGTH).slice();
}

describe.skipIf(!haveAll)("NVDM area capture payoff (Task BT)", () => {
  it("setNvdmArea mechanics: off by default, verbatim service, program overlay above it, length-checked", () => {
    const m = new Ab1571Machine();
    m.loadImage(new Uint8Array(readFileSync(PKG_865)), new Uint8Array(readFileSync(RAW_865)));
    const seg = stockNvdmSegment();
    const xip = 0x08000000 + NVDM_AREA_PHYS;
    // Default: the template segment's own bytes.
    expect(m.nvdmAreaImage).toBeNull();
    expect(m.read(xip, 4).value).toBe(
      (seg[0] | (seg[1] << 8) | (seg[2] << 16) | (seg[3] << 24)) >>> 0,
    );
    // Length is enforced, like setBootRegion's.
    expect(() => m.setNvdmArea(new Uint8Array(0x1000))).toThrow(/0x20000/);
    // Loaded bytes are served verbatim (here: the segment with one
    // byte flipped, so the source is distinguishable from the template).
    const loaded = seg.slice();
    loaded[0x1234] ^= 0xff;
    m.setNvdmArea(loaded);
    expect(m.read(xip + 0x1234, 1).value).toBe(loaded[0x1234]);
    expect(m.read(xip + 0x1235, 1).value).toBe(seg[0x1235]);
    // A flash program lands in the page overlay above the loaded
    // area (NOR AND with the loaded byte), as it does above the
    // template segment.
    const before = loaded[0x2000];
    m.peripherals.flashDevice!.program(NVDM_AREA_PHYS + 0x2000, 0x0f);
    expect(m.read(xip + 0x2000, 1).value).toBe(before & 0x0f);
    // Null restores the template.
    m.setNvdmArea(null);
    expect(m.nvdmAreaImage).toBeNull();
    expect(m.read(xip + 0x1234, 1).value).toBe(seg[0x1234]);
  });

  it(
    "dumper bytes → machine store → the boot consumes the loaded area (post-BU trajectory, byte-faithful)",
    async () => {
      const seg = stockNvdmSegment();
      // The capture: the virtual device presents its seeded segment;
      // the Studio dumper reads it back over the wire.
      const device = new VirtualTbDevice({ nvdmArea: seg });
      const race = new RaceClient(device);
      const dumped = await dumpNvdmArea(race, { onProgress: () => {} });
      await race.close();
      expect(dumped.length).toBe(NVDM_AREA_LENGTH);
      expect(NVDM_AREA_START_ADDR).toBe(NVDM_AREA_PHYS);
      expect(dumped).toEqual(seg);

      // The load: dumped bytes into the machine's flash store, in
      // place of the FOTA template; security registers synthetic
      // (the factory chain's readers need non-blank state — the
      // labelled exploration affordance, as in the BS survey).
      const m = new Ab1571Machine();
      m.loadImage(new Uint8Array(readFileSync(PKG_865)), new Uint8Array(readFileSync(RAW_865)));
      m.setBootRegion(new Uint8Array(readFileSync(BUILT)));
      m.setNvdmArea(dumped);
      m.useSyntheticFactoryState();
      m.boot();
      m.addBreak(ASSERT_ENTRY, 4);
      m.addBreak(VERIFY_OK, 64);
      m.addBreak(WRITE_ENTRY, 16);
      m.addBreak(WRITE_ENGINE, 16);
      while (!m.core.halted && m.core.instructions < 30_000_000) {
        m.runCycles(2_000_000);
        if (m.breakCount(ASSERT_ENTRY) > 0) break;
      }

      // NVDM init built the by-name directory from the LOADED area
      // in full: all 320 area-1 entries carry the live marker.
      for (let e = 0; e < 320; e++) {
        expect(m.read(0x1420c468 + e * 5, 1).value).toBe(0xfc);
      }
      // The AB15/"2000" verify passed against the loaded area (its
      // success accessor ran — Task BR's marker)…
      expect(m.breakCount(VERIFY_OK)).toBeGreaterThan(0);
      // …and host-init's persistence saved all three of its items
      // through the by-name write entry and the write engine,
      // against the loaded area (Task BU: the appends verify and
      // commit; the former BS wall was an emulator VSTR defect).
      expect(m.breakCount(WRITE_ENTRY)).toBe(3);
      expect(m.breakCount(WRITE_ENGINE)).toBe(3);
      // The trajectory is the post-BU synthetic trajectory exactly:
      // one assert, at the pinned instruction, from the AB15
      // verify — the capture→load path is byte-faithful. (The wall
      // itself is the next dissection; see the file header and the
      // Task BU addendum in docs/fault-model.md.)
      const hits = m.breakHits.filter((h) => h.pc === ASSERT_ENTRY);
      expect(hits.length).toBe(1);
      expect(hits[0].instructions).toBe(NEXT_WALL_INSTRUCTION);
      expect(hits[0].regs[14]).toBe(NEXT_WALL_LR);
    },
    300_000,
  );
});
