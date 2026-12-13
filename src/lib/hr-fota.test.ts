import { describe, expect, it } from "vitest";
import {
  DemoHrRaceTransport,
  buildDemoHrFotaPackage,
  checkHrFotaCompatibility,
  flashHrTwsFota,
  getBullSuperOtaLookup,
  probeHrRaceChannel,
  restoreHrOtaRecovery,
  selectHrFotaProtocol,
} from "./hrFota";
import {
  detectFotaSideHint,
  flashSingle1562Fota,
  flashSingleFota,
  isCatalogEntryCompatible,
  parseFotaPackage,
} from "./fota";
import fs from "node:fs";
import path from "node:path";
import { COMMUNITY_FIRMWARES } from "./models";
import {
  type ByteTransport,
  RACE_CMD,
  RACE_TYPE_INDICATION,
  RACE_TYPE_RESPONSE,
  RaceClient,
  buildRaceFrame,
} from "./race";
import { HrClient } from "./hr";
import { WebSerialTransport } from "./transport";

describe("HR (BullSuper) FOTA & AirPods Max Single-Unit FOTA", () => {
  it("extracts BullSuper OTA deviceType and lookup URL from VER=", () => {
    const res = getBullSuperOtaLookup("G3P_A17_1562AE_ANC_H1_204_20240501");
    expect(res).toEqual({
      deviceType: "G3P_A17_1562AE_ANC_H1",
      url: "http://43.138.251.38/upgrade?deviceType=G3P_A17_1562AE_ANC_H1&gray=",
    });
    expect(getBullSuperOtaLookup("short_ver")).toBeNull();
  });

  it("detects Left vs Right side hints from BullSuper filenames", () => {
    expect(
      detectFotaSideHint("G3P_A17_V204_20220322_L_FotaPackage.bin"),
    ).toBe("left");
    expect(
      detectFotaSideHint("G3P_A17_V204_20220322_R_FotaPackage.bin"),
    ).toBe("right");
    expect(detectFotaSideHint("unified_fota.bin")).toBeNull();
  });

  it("selects ab1562 vs ab1568 protocol cleanly from silicon name", () => {
    expect(selectHrFotaProtocol("AB1562AE")).toBe("ab1562");
    expect(selectHrFotaProtocol("AB1562E")).toBe("ab1562");
    expect(selectHrFotaProtocol("AB1568")).toBe("ab1568");
    expect(selectHrFotaProtocol("AB1571AM")).toBe("ab1568");
  });

  it("enforces strict HR compatibility and blocks TigerBuilder cross-flashes", async () => {
    const hr1562 = await parseFotaPackage(
      await buildDemoHrFotaPackage({
        chip: "AB1562AE",
        version: "HR_1562AE_V208",
      }),
    );
    expect(checkHrFotaCompatibility(hr1562, "AB1562AE", "AB1562AE").ok).toBe(
      true,
    );

    // Block TigerBuilder / FlyCC V310.* build on HR
    const tbBuild = await parseFotaPackage(
      await buildDemoHrFotaPackage({
        chip: "AB1571AM",
        version: "V310.1.865.10.ULTRA",
        board: "YFY_S865",
      }),
    );
    const tbCheck = checkHrFotaCompatibility(tbBuild, "AB1571AM", "AB1571AM");
    expect(tbCheck.ok).toBe(false);
    expect(tbCheck.reason).toMatch(/TigerBuilder/i);

    // Block silicon family mismatch (AB1571 package on AB1562AE HR buds)
    const hr1571 = await parseFotaPackage(
      await buildDemoHrFotaPackage({
        chip: "AB1571AM",
        version: "HR_1571_V102",
      }),
    );
    const mismatch = checkHrFotaCompatibility(hr1571, "AB1562AE", "AB1562AE");
    expect(mismatch.ok).toBe(false);
    expect(mismatch.reason).toMatch(/mismatch/i);

    // Block corrupt SHA-256
    const corruptBytes = await buildDemoHrFotaPackage({
      chip: "AB1562AE",
      version: "HR_1562AE_V208",
    });
    corruptBytes[0x1050] ^= 0xff;
    const corruptPkg = await parseFotaPackage(corruptBytes);
    expect(checkHrFotaCompatibility(corruptPkg, "AB1562AE", "AB1562AE").ok).toBe(
      false,
    );
  });

  it("probes AB1562AE RACE channel (NVKEY 0x1002 + NVKEY 0xF2B5 + peer + battery)", async () => {
    const transport = new DemoHrRaceTransport({
      chipName: "AB1562AE",
      agentSide: "right",
    });
    const race = new RaceClient(transport);
    const probe = await probeHrRaceChannel(race, "AB1562AE");
    expect(probe.chipName).toBe("AB1562AE");
    expect(probe.protocol).toBe("ab1562");
    expect(probe.agentSide).toBe("right");
    expect(probe.peer).toEqual({ type: 5, id: 6 });
    expect(probe.batteryAgent).toBe(95);
    expect(probe.batteryPartner).toBe(92);
    await race.close();
  });

  it("flashes AB1562AE dual L+R packages and routes Left/Right correctly when Agent is Right", async () => {
    const leftData = await buildDemoHrFotaPackage({
      chip: "AB1562AE",
      version: "HR_1562AE_V208_L",
      fillByte: 0x4c,
    });
    const rightData = await buildDemoHrFotaPackage({
      chip: "AB1562AE",
      version: "HR_1562AE_V208_R",
      fillByte: 0x52,
    });
    const transport = new DemoHrRaceTransport({
      chipName: "AB1562AE",
      agentSide: "right",
    });
    const race = new RaceClient(transport);
    const stages: string[] = [];

    const { protocol, agentSide, commit } = await flashHrTwsFota(
      race,
      { mode: "dual", leftData, rightData },
      90,
      90,
      {
        hrChipModel: "AB1562AE",
        onProgress: (p) => stages.push(p.stage),
      },
    );

    expect(protocol).toBe("ab1562");
    expect(agentSide).toBe("right");
    expect(transport.agentErased.length).toBe(2);
    expect(transport.partnerErased.length).toBe(2);

    // Agent is Right -> received rightData (0x52) at offset 0x1000
    const agentPayloadPage = transport.agentFlash.get(0x08301000);
    const partnerPayloadPage = transport.partnerFlash.get(0x08301000);
    expect(agentPayloadPage?.[0]).toBe(0x52);
    expect(partnerPayloadPage?.[0]).toBe(0x4c);

    await commit();
    expect(transport.committedPartner).toBe(true);
    expect(transport.committedAgent).toBe(true);
    expect(stages).toContain("complete");
    await race.close();
  });

  it("routes Left/Right correctly on AB1562AE when Agent is Left", async () => {
    const leftData = await buildDemoHrFotaPackage({
      chip: "AB1562AE",
      version: "HR_1562AE_V208_L",
      fillByte: 0x4c,
    });
    const rightData = await buildDemoHrFotaPackage({
      chip: "AB1562AE",
      version: "HR_1562AE_V208_R",
      fillByte: 0x52,
    });
    const transport = new DemoHrRaceTransport({
      chipName: "AB1562AE",
      agentSide: "left",
    });
    const race = new RaceClient(transport);

    const { agentSide, commit } = await flashHrTwsFota(
      race,
      { mode: "dual", leftData, rightData },
      88,
      85,
      { hrChipModel: "AB1562AE", onProgress: () => {} },
    );

    expect(agentSide).toBe("left");
    expect(transport.agentFlash.get(0x08301000)?.[0]).toBe(0x4c);
    expect(transport.partnerFlash.get(0x08301000)?.[0]).toBe(0x52);

    await commit();
    expect(transport.committedAgent).toBe(true);
    expect(transport.committedPartner).toBe(true);
    await race.close();
  });

  it("aborts AB1562AE FOTA before commit if Partner fails integrity check", async () => {
    const data = await buildDemoHrFotaPackage({
      chip: "AB1562AE",
      version: "HR_1562AE_V208",
    });
    const transport = new DemoHrRaceTransport({
      chipName: "AB1562AE",
      agentSide: "right",
      failPartnerIntegrity: true,
    });
    const race = new RaceClient(transport);

    await expect(
      flashHrTwsFota(race, { mode: "unified", data }, 90, 90, {
        hrChipModel: "AB1562AE",
        onProgress: () => {},
      }),
    ).rejects.toThrow(/integrity check/i);
    expect(transport.committedAgent).toBe(false);
    expect(transport.committedPartner).toBe(false);
    await race.close();
  });

  it("flashes AB1568 HR dual-file L+R packages via libfota1568 relay path", async () => {
    const leftData = await buildDemoHrFotaPackage({
      chip: "AB1568",
      version: "HR_1568_V310_L",
      fillByte: 0x31,
    });
    const rightData = await buildDemoHrFotaPackage({
      chip: "AB1568",
      version: "HR_1568_V310_R",
      fillByte: 0x32,
    });
    const transport = new DemoHrRaceTransport({
      chipName: "AB1568",
      agentSide: "right",
    });
    const race = new RaceClient(transport);

    const { protocol, agentSide, commit } = await flashHrTwsFota(
      race,
      { mode: "dual", leftData, rightData },
      95,
      90,
      { hrChipModel: "AB1568", onProgress: () => {} },
    );

    expect(protocol).toBe("ab1568");
    expect(agentSide).toBe("right");
    expect(transport.agentFlash.get(0x08301000)?.[0]).toBe(0x32);
    expect(transport.partnerFlash.get(0x08301000)?.[0]).toBe(0x31);
    await commit();
    expect(transport.committedAgent).toBe(true);
    expect(transport.committedPartner).toBe(true);
    await race.close();
  });

  it("flashes AirPods Max single-unit FOTA cleanly via flashSingleFota", async () => {
    const fotaData = await buildDemoHrFotaPackage({
      chip: "AB1571AM",
      version: "V310.1.901.10",
      fillByte: 0x77,
    });
    const written = new Map<number, Uint8Array>();
    const erased: number[] = [];
    let committed = false;

    const dataCbs = new Set<(c: Uint8Array) => void>();
    const discCbs = new Set<() => void>();
    const transport: ByteTransport = {
      kind: "demo",
      name: "Mock AirPods Max",
      connected: true,
      onData: (cb) => {
        dataCbs.add(cb);
        return () => dataCbs.delete(cb);
      },
      onDisconnect: (cb) => {
        discCbs.add(cb);
        return () => discCbs.delete(cb);
      },
      async write(frame) {
        const cmd = frame[4] | (frame[5] << 8);
        const payload = frame.slice(6);
        const reply = (out: Uint8Array) =>
          queueMicrotask(() => {
            for (const cb of dataCbs) cb(out);
          });
        if (cmd === RACE_CMD.FOTA_PARTITION_INFO) {
          const p = new Uint8Array(11);
          const dv = new DataView(p.buffer);
          p[0] = 0;
          p[1] = 0;
          p[2] = 0;
          dv.setUint32(3, 0x08300000, true);
          dv.setUint32(7, 0x100000, true);
          reply(buildRaceFrame(cmd, p, RACE_TYPE_INDICATION));
        } else if (cmd === RACE_CMD.STORAGE_PARTITION_ERASE) {
          const dv = new DataView(
            payload.buffer,
            payload.byteOffset,
            payload.byteLength,
          );
          const addr = dv.getUint32(5, true);
          erased.push(addr);
          const p = new Uint8Array(10);
          const rdv = new DataView(p.buffer);
          p[0] = 0;
          p[1] = payload[0];
          rdv.setUint32(2, 4096, true);
          rdv.setUint32(6, addr, true);
          reply(buildRaceFrame(cmd, p, RACE_TYPE_INDICATION));
        } else if (cmd === RACE_CMD.STORAGE_PAGE_PROGRAM) {
          const count = payload[1];
          const dv = new DataView(
            payload.buffer,
            payload.byteOffset,
            payload.byteLength,
          );
          const resp = new Uint8Array(3 + count * 4);
          const rdv = new DataView(resp.buffer);
          resp[0] = 0;
          resp[1] = payload[0];
          resp[2] = count;
          for (let i = 0; i < count; i++) {
            const o = 2 + i * 261;
            const addr = dv.getUint32(o + 1, true);
            written.set(addr, payload.slice(o + 5, o + 261));
            rdv.setUint32(3 + i * 4, addr, true);
          }
          reply(buildRaceFrame(cmd, resp, RACE_TYPE_RESPONSE));
        } else if (cmd === RACE_CMD.FOTA_INTEGRITY_CHECK) {
          reply(
            buildRaceFrame(
              cmd,
              new Uint8Array([0, 1, 0, 0]),
              RACE_TYPE_INDICATION,
            ),
          );
        } else if (cmd === RACE_CMD.FOTA_COMMIT) {
          committed = true;
          setTimeout(() => {
            for (const cb of discCbs) cb();
          }, 15);
        } else {
          const respType =
            cmd === RACE_CMD.FOTA_START
              ? RACE_TYPE_INDICATION
              : RACE_TYPE_RESPONSE;
          reply(buildRaceFrame(cmd, new Uint8Array([0]), respType));
        }
      },
      async close() {},
    };

    const race = new RaceClient(transport);
    const { commit } = await flashSingleFota(race, fotaData, 85, {
      onProgress: () => {},
    });
    expect(erased.length).toBe(2);
    expect(written.get(0x08301000)?.[0]).toBe(0x77);
    await commit();
    expect(committed).toBe(true);
    await race.close();
  });

  it("flashes AirPods Max AB1561M (H20) single-unit FOTA via libfota1562 wire protocol and handles auto fallback from 2-byte 0x1C00 reply", async () => {
    // Official FlyCC H20 FotaPackage has no targetChip TLV and `"version_string"` in TLV 0x0013
    const fotaData = await buildDemoHrFotaPackage({
      version: "version_string",
      fillByte: 0x5a,
    });
    const written = new Map<number, Uint8Array>();
    const erased: Array<{ rcpt: number; storage: number; addr: number; len: number }> = [];
    const seenHeads: number[] = [];
    const statesWritten: number[] = [];
    let partQueryPayloads: number[][] = [];
    let committedPayload: number[] | null = null;

    const dataCbs = new Set<(c: Uint8Array) => void>();
    const discCbs = new Set<() => void>();
    const transport: ByteTransport = {
      kind: "demo",
      name: "Mock AirPods Max V2 H20 (AB1561M)",
      connected: true,
      onData: (cb) => {
        dataCbs.add(cb);
        return () => dataCbs.delete(cb);
      },
      onDisconnect: (cb) => {
        discCbs.add(cb);
        return () => discCbs.delete(cb);
      },
      async write(frame) {
        seenHeads.push(frame[0]);
        const cmd = frame[4] | (frame[5] << 8);
        const payload = frame.slice(6);
        const reply = (out: Uint8Array) =>
          queueMicrotask(() => {
            for (const cb of dataCbs) cb(out);
          });

        if (cmd === RACE_CMD.FOTA_PARTITION_INFO) {
          partQueryPayloads.push(Array.from(payload));
          if (payload.length === 1 && payload[0] === 0) {
            // Exact real H20 AB1561M reply to AB1571-format `0x1C00 [0x00]`: `[status=0, count=0]`
            reply(buildRaceFrame(cmd, new Uint8Array([0x00, 0x00]), RACE_TYPE_INDICATION));
          } else {
            // AB1562/AB1561M format `0x1C00 [0x01, 0xFF, 0x00]` -> 13-byte partition reply
            expect(Array.from(payload)).toEqual([0x01, 0xff, 0x00]);
            const p = new Uint8Array(13);
            const dv = new DataView(p.buffer);
            p[0] = 0x00; // status OK
            p[1] = 0x01; // count = 1
            p[2] = 0xff; // recipient = 0xFF
            p[3] = 0x00; // partitionId = 0
            p[4] = 0x00; // internal flash
            dv.setUint32(5, 0x082a4000, true);
            dv.setUint32(9, 0x00140000, true);
            reply(buildRaceFrame(cmd, p, RACE_TYPE_INDICATION));
          }
        } else if (cmd === RACE_CMD.FOTA_START) {
          expect(Array.from(payload)).toEqual([0x01, 0xff]);
          reply(buildRaceFrame(cmd, new Uint8Array([0x00, 0x01, 0xff]), RACE_TYPE_INDICATION));
        } else if (cmd === RACE_CMD.FOTA_START_TRANSACTION) {
          expect(Array.from(payload)).toEqual([0x01, 0xff]);
          reply(buildRaceFrame(cmd, new Uint8Array([0x00, 0x01, 0xff]), RACE_TYPE_INDICATION));
        } else if (cmd === RACE_CMD.STORAGE_LOCK_UNLOCK) {
          expect(Array.from(payload)).toEqual([0x01, 0xff, 0x00, 0x00]);
          reply(buildRaceFrame(cmd, new Uint8Array([0x00, 0x01, 0xff, 0x00]), RACE_TYPE_INDICATION));
        } else if (cmd === RACE_CMD.STORAGE_PARTITION_ERASE) {
          const dv = new DataView(payload.buffer, payload.byteOffset, payload.byteLength);
          const addr = dv.getUint32(3, true);
          const len = dv.getUint32(7, true);
          erased.push({ rcpt: payload[1], storage: payload[2], addr, len });
          const p = new Uint8Array(12);
          const rdv = new DataView(p.buffer);
          p[0] = 0x00;
          p[1] = 0x01;
          p[2] = payload[1];
          p[3] = payload[2];
          rdv.setUint32(4, addr, true);
          rdv.setUint32(8, len, true);
          reply(buildRaceFrame(cmd, p, RACE_TYPE_INDICATION));
        } else if (cmd === RACE_CMD.STORAGE_PAGE_PROGRAM) {
          expect(payload[1]).toBe(1); // libfota1562 writes 1 page per packet
          const dv = new DataView(payload.buffer, payload.byteOffset, payload.byteLength);
          const addr = dv.getUint32(3, true);
          written.set(addr, payload.slice(7, 7 + 256));
          const resp = new Uint8Array(7);
          const rdv = new DataView(resp.buffer);
          resp[0] = 0x00;
          resp[1] = payload[0];
          resp[2] = 0x01;
          rdv.setUint32(3, addr, true);
          reply(buildRaceFrame(cmd, resp, RACE_TYPE_RESPONSE));
        } else if (cmd === RACE_CMD.FOTA_INTEGRITY_CHECK) {
          expect(Array.from(payload)).toEqual([0x01, 0xff, 0x00]);
          reply(buildRaceFrame(cmd, new Uint8Array([0x00, 0x01, 0xff, 0x00]), RACE_TYPE_INDICATION));
        } else if (cmd === RACE_CMD.FOTA_WRITE_STATE) {
          expect(payload[0]).toBe(0x01);
          expect(payload[1]).toBe(0xff);
          statesWritten.push(payload[2] | (payload[3] << 8));
          reply(buildRaceFrame(cmd, new Uint8Array([0x00, 0x01, 0xff]), RACE_TYPE_INDICATION));
        } else if (cmd === RACE_CMD.FOTA_COMMIT) {
          committedPayload = Array.from(payload);
          reply(buildRaceFrame(cmd, new Uint8Array([0x00]), RACE_TYPE_RESPONSE));
          setTimeout(() => {
            for (const cb of discCbs) cb();
          }, 15);
        }
      },
      async close() {},
    };

    const race = new RaceClient(transport);
    // Test 1: direct `singleProtocol: "ab1562"` with official FlyCC `"version_string"` fallback hint
    const { commit } = await flashSingleFota(race, fotaData, 90, {
      allowNonAB1571: true,
      singleProtocol: "ab1562",
      expectedDeviceVersion: "V152.6.20.125",
      expectedDeviceCompany: "H20_cc pro max",
      fallbackPkgHint: "H20_cc_pro_max_AB1561M_V152.6.20.126_FotaPackage.bin",
      onProgress: () => {},
    });
    expect(seenHeads.every((h) => h === 0x05)).toBe(true);
    expect(partQueryPayloads).toEqual([[0x01, 0xff, 0x00]]);
    expect(erased.length).toBe(2);
    expect(erased[0]).toEqual({ rcpt: 0xff, storage: 0, addr: 0x082a4000, len: 4096 });
    expect(written.get(0x082a5000)?.[0]).toBe(0x5a);
    expect(statesWritten).toEqual([0x0211]);
    await commit();
    expect(committedPayload).toEqual([0x01, 0xff]);

    // Test 2: `singleProtocol: "auto"` when chip/version don't advertise AB1562 -> falls back after 2-byte `[0, 0]`
    const unknownChipData = await buildDemoHrFotaPackage({
      chip: "UNKNOWN_CHIP",
      version: "V1.0.0.1",
      fillByte: 0x5a,
    });
    partQueryPayloads = [];
    const { commit: commit2 } = await flashSingleFota(race, unknownChipData, 90, {
      allowNonAB1571: true,
      singleProtocol: "auto",
      onProgress: () => {},
    });
    expect(partQueryPayloads).toEqual([
      [0x00],
      [0x01, 0xff, 0x00],
    ]);
    await commit2();
    void flashSingle1562Fota;
    await race.close();
  });

  it("restores saved BullSuper RecoverBean name, serials, icon, and EQ flag", async () => {
    const sent: string[] = [];
    const dataCbs = new Set<(c: Uint8Array) => void>();
    const transport: ByteTransport = {
      kind: "demo",
      name: "Mock HR AT",
      connected: true,
      onData: (cb) => {
        dataCbs.add(cb);
        return () => dataCbs.delete(cb);
      },
      onDisconnect: () => () => {},
      async write(data) {
        const line = new TextDecoder().decode(data).trim();
        sent.push(line);
        const reply = (s: string) =>
          queueMicrotask(() => {
            const bytes = new TextEncoder().encode(s + "\r\n");
            for (const cb of dataCbs) cb(bytes);
          });
        if (line.startsWith("AT+CA=")) reply(`CA=${line.slice(6)}`);
        else if (line.startsWith("AT+SN=")) reply(`SN=${line.slice(6)}`);
        else if (line.startsWith("AT+SNL=")) reply(`SNL=${line.slice(7)}`);
        else if (line.startsWith("AT+SNR=")) reply(`SNR=${line.slice(7)}`);
        else if (line.startsWith("AT+ICON=")) reply(`CM=${line.slice(8)}`);
        else if (line.startsWith("AT+EQE=")) reply(`CN=${line.slice(7)}`);
      },
      async close() {},
    };
    const hr = new HrClient(transport);
    const { restored } = await restoreHrOtaRecovery(hr, {
      btName: "AirPods Pro",
      serial: "GX9CASE12345",
      serialLeft: "GX9LEFT12345",
      serialRight: "GX9RGHT12345",
      iconId: 2,
      eqEnable: 1,
      savedAt: Date.now(),
    });
    expect(restored).toEqual([
      "Bluetooth name",
      "serial numbers",
      "case icon",
      "EQ enable",
    ]);
    expect(sent).toContain("AT+CA=AirPods Pro");
    expect(sent).toContain("AT+SN=GX9CASE12345");
    expect(sent).toContain("AT+SNL=GX9LEFT12345");
    expect(sent).toContain("AT+SNR=GX9RGHT12345");
    expect(sent).toContain("AT+ICON=2");
    expect(sent).toContain("AT+EQE=1");
    await hr.close();
  });

  it("strictly profile-locks HR iOS 27 community patches by BullSuper deviceType and verifies bundled binaries", async () => {
    const m03 = COMMUNITY_FIRMWARES.find((f) => f.id === "hr-m03-eq2-v012-ios27");
    const m05 = COMMUNITY_FIRMWARES.find((f) => f.id === "hrplus-v007-ios27");
    expect(m03?.hrDeviceType).toBe("A5G_BY_G23_M03_EQ2");
    expect(m05?.hrDeviceType).toBe("A5G_BY_G23_M05_ST");

    // Exact match passes; cross-board HR (M05, M03_ST, unknown) and TigerBuilder are strictly blocked
    expect(
      isCatalogEntryCompatible({
        sessionChipset: "hr",
        connectedProject: null,
        connectedHrDeviceType: "A5G_BY_G23_M03_EQ2",
        entryChipset: "airoha-hr",
        entryProject: undefined,
        entryHrDeviceType: m03?.hrDeviceType,
      }),
    ).toBe(true);
    for (const wrongBoard of ["A5G_BY_G23_M05_ST", "A5G_BY_G23_M03_ST", null]) {
      expect(
        isCatalogEntryCompatible({
          sessionChipset: "hr",
          connectedProject: null,
          connectedHrDeviceType: wrongBoard,
          entryChipset: "airoha-hr",
          entryProject: undefined,
          entryHrDeviceType: m03?.hrDeviceType,
        }),
      ).toBe(false);
    }
    expect(
      isCatalogEntryCompatible({
        sessionChipset: "hr",
        connectedProject: null,
        connectedHrDeviceType: "A5G_BY_G23_M05_ST",
        entryChipset: "airoha-hr",
        entryProject: undefined,
        entryHrDeviceType: m05?.hrDeviceType,
      }),
    ).toBe(true);
    expect(
      isCatalogEntryCompatible({
        sessionChipset: "yfy",
        connectedProject: "S865",
        entryChipset: "airoha-hr",
        entryProject: undefined,
        entryHrDeviceType: m03?.hrDeviceType,
      }),
    ).toBe(false);

    // Both bundled HR iOS 27 binaries pass FOTA SHA-256 parsing and HR compatibility checks
    for (const entry of [m03!, m05!]) {
      const rel = entry.bundledUrl!.split("?")[0].replace(/^\.\//, "");
      const bytes = new Uint8Array(
        fs.readFileSync(path.resolve(process.cwd(), "public", rel)),
      );
      const pkg = await parseFotaPackage(bytes);
      expect(pkg.sha256Valid).toBe(true);
      expect(pkg.headerSha256).toBe(entry.sha256);
      expect(checkHrFotaCompatibility(pkg, "AB1562AE", "AB1562AE").ok).toBe(true);
    }
  });

  it("keeps the primary HR AT SPP transport open when opening a secondary RACE OTA channel", async () => {
    const makeMockPort = () => {
      let open = false;
      let cancelRead: (() => void) | null = null;
      return {
        closedCount: 0,
        get readable() {
          if (!open) return null;
          return new ReadableStream<Uint8Array>({
            start() {},
            cancel() {
              cancelRead?.();
            },
          });
        },
        get writable() {
          return open ? new WritableStream<Uint8Array>() : null;
        },
        async open() {
          open = true;
        },
        async close() {
          this.closedCount++;
          open = false;
          cancelRead?.();
        },
      };
    };

    const primaryPort = makeMockPort();
    const racePort = makeMockPort();
    let reqIdx = 0;
    const origNav = globalThis.navigator;
    Object.defineProperty(globalThis, "navigator", {
      configurable: true,
      value: {
        serial: {
          async requestPort() {
            return reqIdx++ === 0 ? primaryPort : racePort;
          },
        },
      },
    });
    const origWin = globalThis.window;
    Object.defineProperty(globalThis, "window", {
      configurable: true,
      value: { isSecureContext: true },
    });

    try {
      const primary = await WebSerialTransport.connectSpp(
        "00001101-0000-1000-8000-00805f9b34fb",
      );
      let primaryDisconnected = false;
      primary.onDisconnect(() => {
        primaryDisconnected = true;
      });

      const secondary = await WebSerialTransport.connect({ secondary: true });
      expect(primary.connected).toBe(true);
      expect(primaryDisconnected).toBe(false);
      expect(primaryPort.closedCount).toBe(0);
      expect(secondary.connected).toBe(true);

      await secondary.close();
      expect(primary.connected).toBe(true);
      expect(primaryDisconnected).toBe(false);

      await primary.close();
    } finally {
      Object.defineProperty(globalThis, "navigator", {
        configurable: true,
        value: origNav,
      });
      Object.defineProperty(globalThis, "window", {
        configurable: true,
        value: origWin,
      });
    }
  });
});
