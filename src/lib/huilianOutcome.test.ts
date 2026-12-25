import { describe, expect, it, vi } from "vitest";
import { HuilianClient } from "./huilian";
import { HuilianDemoTransport } from "./demo/huilian";
import {
  HUILIAN_OTA_CMD,
  HUILIAN_OTA_SIDE,
  buildDemoHuilianUpPackage,
  checkHuilianSafetyGates,
  flashHuilianOta,
  huilianEqRefusal,
  parseHuilianUpPackage,
  readHuilianLivePartitionTable,
  type HuilianOtaOptions,
  type HuilianOtaProgress,
} from "./huilianFota";
import { lineOf, saying } from "./testing/flashLines";

/** A simulated earbud that does something of its own when an update command arrives. */
class Earbud extends HuilianDemoTransport {
  sent: number[] = [];
  /** `before`: the frame never arrives. `after`: it arrives, but there is no answer. */
  leaveOn: { cmd: number; when: "before" | "after" } | null = null;
  silentOn: number | null = null;

  override async write(data: Uint8Array): Promise<void> {
    const cmd = data[0] === 0x55 && data[1] === 0xaa ? data[2] : null;
    if (cmd !== null) this.sent.push(cmd);
    if (cmd !== null && cmd === this.leaveOn?.cmd) {
      await this.close();
      if (this.leaveOn.when === "before") throw new Error("GATT server is disconnected.");
      return;
    }
    if (cmd !== null && cmd === this.silentOn) return;
    await super.write(data);
  }

  count = (cmd: number) => this.sent.filter((sent) => sent === cmd).length;
}

async function setUp(options: HuilianOtaOptions = {}) {
  const earbud = new Earbud();
  const client = new HuilianClient(earbud);
  await client.handshakeAndRead();
  const file = await buildDemoHuilianUpPackage({ firmwareKb: 2 });
  const raw = new Uint8Array(await file.arrayBuffer());
  const progress: HuilianOtaProgress[] = [];
  return {
    earbud,
    client,
    progress,
    pkg: await parseHuilianUpPackage(raw),
    lines: () => progress.map(lineOf),
    flash: (more: HuilianOtaOptions = {}) =>
      flashHuilianOta(client, raw, {
        timeoutMs: 30,
        maxRetries: 2,
        onProgress: (p) => progress.push(p),
        ...options,
        ...more,
      }),
  };
}

describe("the end of a Huilian update", () => {
  it("is a success when the earbud leaves right after the restart command", async () => {
    const { earbud, flash, lines } = await setUp();
    earbud.leaveOn = { cmd: HUILIAN_OTA_CMD.REBOOT, when: "after" };
    const result = await flash();
    expect(result.restart).toBe("link-closed");
    expect(result.earbud).toBe("left");
    expect(result.needsSecondBudPass).toBe(true);
    expect(lines().at(-1)).toContain("flash.hl.doneUnconfirmed.left");
    expect(earbud.count(HUILIAN_OTA_CMD.REBOOT)).toBe(1);
  });

  it("is not a success when the link drops before the restart command is out", async () => {
    const { earbud, flash } = await setUp();
    earbud.leaveOn = { cmd: HUILIAN_OTA_CMD.REBOOT, when: "before" };
    await expect(flash()).rejects.toEqual(saying("flash.hl.notRestarted.left"));
  });

  it("says the update is written when the restart command gets no answer", async () => {
    const { earbud, flash } = await setUp();
    earbud.silentOn = HUILIAN_OTA_CMD.REBOOT;
    await expect(flash()).rejects.toEqual(
      saying("flash.hl.notRestarted.left", "55 AA 04: no reply"),
    );
    expect(earbud.count(HUILIAN_OTA_CMD.REBOOT)).toBe(3);
  });

  it("reports a confirmed restart as before", async () => {
    const { earbud, flash, lines } = await setUp();
    earbud.otaSide = HUILIAN_OTA_SIDE.BOTH;
    expect(await flash()).toMatchObject({
      restart: "acknowledged",
      earbud: "both",
      needsSecondBudPass: false,
    });
    expect(lines().at(-1)).toContain("flash.hl.done.both");
  });
});

describe("what a stopped Huilian update means for the earbud", () => {
  it("nothing was written before the prepare command", async () => {
    const cancelled = await setUp();
    const stop = new AbortController();
    stop.abort();
    await expect(cancelled.flash({ signal: stop.signal })).rejects.toEqual(
      saying("flash.cancelledEarly"),
    );
    expect(cancelled.earbud.sent).toEqual([]);

    const dropped = await setUp();
    dropped.earbud.leaveOn = { cmd: HUILIAN_OTA_CMD.ENTER, when: "after" };
    await expect(dropped.flash()).rejects.toEqual(saying("flash.linkDropped"));
  });

  it("blames the link, not the battery, when it drops while Studio checks the earbuds", async () => {
    const { client, earbud, flash } = await setUp();
    vi.spyOn(client, "sendHex").mockImplementation(async () => {
      await earbud.close();
      throw new Error("GATT server is disconnected.");
    });
    await expect(flash()).rejects.toEqual(saying("flash.linkDropped", "preflight"));
    expect(earbud.sent).toEqual([]);
  });

  it("nothing was written when the update is cancelled right before the prepare command", async () => {
    const { earbud, flash } = await setUp();
    const stop = new AbortController();
    const cancelled = flash({
      signal: stop.signal,
      onProgress: (p) => p.stage === "prepare" && stop.abort(),
    });
    await expect(cancelled).rejects.toEqual(saying("flash.cancelledEarly"));
    expect(earbud.sent).toContain(HUILIAN_OTA_CMD.ENTER);
    expect(earbud.sent).not.toContain(HUILIAN_OTA_CMD.PREPARE);
  });

  it.each([
    ["the prepare command", HUILIAN_OTA_CMD.PREPARE],
    ["the first part", HUILIAN_OTA_CMD.DATA],
    ["the check", HUILIAN_OTA_CMD.VERIFY],
  ])("never promises the old firmware still works after %s", async (_, cmd) => {
    const { earbud, flash } = await setUp();
    earbud.otaSide = HUILIAN_OTA_SIDE.RIGHT;
    earbud.leaveOn = { cmd, when: "after" };
    await expect(flash()).rejects.toEqual(saying("flash.hl.partway.right"));
  });

  it("does not promise it either on an earbud that was interrupted earlier", async () => {
    const { earbud, flash } = await setUp();
    earbud.setState(0x11, new Uint8Array([1]));
    earbud.leaveOn = { cmd: HUILIAN_OTA_CMD.ENTER, when: "after" };
    await expect(flash()).rejects.toEqual(saying("flash.hl.partway.connected"));
  });

  it("names no side when the earbud does not say which one it is", async () => {
    const { earbud, flash, progress } = await setUp();
    earbud.otaSide = 0;
    const result = await flash();
    expect(result.earbud).toBe("connected");
    const sides = progress.flatMap((p) => (p.earbud ? [p.earbud] : []));
    expect(new Set(sides)).toEqual(new Set(["connected"]));
  });
});

describe("the EQ calibration on Huilian earbuds", () => {
  it("is kept without a warning in the normal case", async () => {
    const { flash, lines } = await setUp({ preserveLiveEq2p: true });
    expect(await flash()).toMatchObject({ eq2pPreserved: true, eqNotKept: null });
    expect(lines().join("\n")).toContain("flash.hl.eq.saving");
  });

  it("says so before writing when it cannot be kept", async () => {
    const { earbud, flash, lines } = await setUp({ preserveLiveEq2p: true });
    earbud.setState(0x11, new Uint8Array([1]));
    const result = await flash();
    expect(result.eq2pPreserved).toBe(false);
    expect(result.eqNotKept?.text.key).toBe("flash.hl.eq.interrupted");
    const said = lines();
    const warned = said.findIndex((line) => line.startsWith("flash.hl.eq.interrupted"));
    expect(warned).toBeGreaterThan(-1);
    expect(warned).toBeLessThan(said.findIndex((line) => line.startsWith("flash.prepare")));
  });

  it("is not mentioned when the owner did not ask to keep it", async () => {
    const { earbud, flash, lines } = await setUp({ preserveLiveEq2p: false });
    earbud.setState(0x11, new Uint8Array([1]));
    expect(await flash()).toMatchObject({ eq2pPreserved: false, eqNotKept: null });
    expect(lines().join("\n")).not.toContain("flash.hl.eq.");
  });

  it("can be asked about before the update starts", async () => {
    const { client, pkg } = await setUp();
    const livePartitionTable = await readHuilianLivePartitionTable(client);
    const ask = (change: Partial<Parameters<typeof huilianEqRefusal>[0]>) =>
      huilianEqRefusal({ pkg, livePartitionTable, inOtaMode: false, ...change })?.text.key ?? null;
    expect(ask({})).toBeNull();
    expect(ask({ inOtaMode: true })).toBe("flash.hl.eq.interrupted");
    expect(ask({ livePartitionTable: { ...livePartitionTable, eq2p: null } })).toBe(
      "flash.hl.eq.notOnEarbuds",
    );
    const partitions = pkg.partitions.filter((p) => p.tag !== "EQ2P");
    expect(ask({ pkg: { ...pkg, partitions } })).toBe("flash.hl.eq.notInFile");
  });

  it("stops before writing when the calibration reads back damaged", async () => {
    const { earbud, flash } = await setUp({ preserveLiveEq2p: true });
    earbud.setDemoFlashBytes(0x7000, new Uint8Array([0xde, 0xad]));
    await expect(flash()).rejects.toEqual(saying("flash.hl.eq.unreadable"));
    expect(earbud.sent).toEqual([]);
  });
});

describe("what the checks say about the chip", () => {
  it("never claims a match the earbuds did not report", async () => {
    const { pkg } = await setUp();
    const chip = (deviceChipModel: string) =>
      checkHuilianSafetyGates({
        pkg,
        livePartitionTable: null,
        deviceProductModel: "H2S Ultra",
        deviceChipModel,
        deviceFirmwareVersion: "2312191611",
      }).gates.chipLock;
    expect(chip("SL6801")).toMatchObject({ ok: true, text: { key: "flash.hl.chip.ok" } });
    expect(chip("")).toMatchObject({ ok: true, text: { key: "flash.hl.chip.notReported" } });
    expect(chip("247B")).toMatchObject({ ok: true, text: { key: "flash.hl.chip.other" } });
    expect(chip("SL6806")).toMatchObject({ ok: false, text: { key: "flash.file.wrongChip" } });
  });
});
