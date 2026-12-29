import { describe, expect, it } from "vitest";
import { COMMUNITY_FIRMWARES, SUPPORTED_MODELS } from "../lib/models";
import { describeSession } from "../deviceView";
import type { Session } from "../session";
import { buildsFor, dependsOnVersion, heldBackFor } from "./builds";
import { iosVerdict } from "./iosPairing";
import { lineFor } from "./news";
import { abilities } from "./WhichPage";
import {
  decodeFirmwareText,
  numberOf,
  subjectFromToken,
  subjectOfModel,
  subjectOfSession,
  subjectToken,
  type Subject,
} from "./subject";

const pair = (text: string): Subject => {
  const d = decodeFirmwareText(text);
  if (d.kind !== "pair") throw new Error(`${text} decoded as ${d.kind}`);
  return d.subject;
};
const ids = (s: Subject) => s.models.map((m) => m.id);

describe("decodeFirmwareText", () => {
  it.each([
    ["V310.1.865.10", "pro3-v7-tb", "S865", "310.1.865.10"],
    ["310.1.865.10.ULTRA.v1.7.0", "pro3-v7-tb", "S865", "310.1.865.10"],
    ["Firmware: V310.1.705.59.CC, both sides", "pro2-v53-tb", "S705", "310.1.705.59"],
    ["31.6.505.190", "pro2-v52-tb", "S505", "31.6.505.190"],
    // The maker names this file 310.6, the earbuds say 31.6.
    ["S505_cc ultra_AB1562AE_V310.6.505.190_left_FotaPackage.bin", "pro2-v52-tb", "S505", "31.6.505.190"],
    ["31.6.62.17", "airpods4-v3-tb", "S62", "31.6.62.17"],
    ["31.6.82.8", "pro3-v6-tb", "S82", "31.6.82.8"],
    ["130.6.52.29", "pro2-v52-tb", "S52", "130.6.52.29"],
    ["S52_cc pro_AB1562F_V130.6.52.128_left_FotaPackage.bin", "pro2-v52-tb", "S52", "130.6.52.128"],
    ["52.128", "pro2-v52-tb", "S52", "130.6.52.128"],
    ["152.6.23.50", "max-v3-tb", "H23", "152.6.23.50"],
    ["152.6.230.5", "max-v3-tb", "H230", "152.6.230.5"],
    ["31.6.25.13", "max-v3-tb", "H25", "31.6.25.13"],
    ["865.10", "pro3-v7-tb", "S865", "310.1.865.10"],
    ["22.131", "max-v3-tb", "H22", "152.6.22.131"],
    ["45.153", "airpods3-v1e-tb", "S45", "31.6.45.153"],
    ["H23", "max-v3-tb", "H23", null],
  ])("reads the TigerBuilder number %s", (text, model, board, version) => {
    const s = pair(text);
    expect(s.maker).toBe("airoha-yfy");
    expect(ids(s)).toEqual([model]);
    expect(s.board).toBe(board);
    expect(s.version).toBe(version);
  });

  it("names the maker, and no model, for a board the catalog doesn't know", () => {
    for (const text of ["31.6.305.162", "31.6.999.1"]) {
      expect(pair(text).maker).toBe("airoha-yfy");
      expect(ids(pair(text))).toEqual([]);
    }
  });

  it("reads HR profiles and the version HR pairs show", () => {
    const m05 = pair("VER=A5G_BY_G23_M05_ST_007_20260122_L");
    expect(m05).toMatchObject({ maker: "airoha-hr", hrProfile: "A5G_BY_G23_M05_ST" });
    expect(ids(m05)).toEqual(["pro2-v53-hr"]);
    expect(ids(pair("A6E_BY_G02_A6F_ST"))).toEqual([]);
    expect(ids(pair("03E_HR_V53_20250901,1"))).toEqual(["pro2-v53-hr"]);
    expect(pair("15E_HR_V60_20250901")).toMatchObject({ maker: "airoha-hr", models: [] });
  });

  it("knows that the version HR pairs show names no board, and keeps it", () => {
    const shown = "03E_HR_V53_1_1_100503_20250901_L";
    expect(pair(shown)).toMatchObject({ hrProfile: null, version: shown });
    expect(numberOf(pair(shown))).toBe(shown);
  });

  it("reads letters that look like digits, and refuses a number with any other letter in it", () => {
    for (const [typed, meant] of [
      ["152.6.23.5O", "152.6.23.50"],
      ["152.6.23.4l", "152.6.23.41"],
      ["3I0.1.865.1o", "310.1.865.10"],
      ["865.1O", "310.1.865.10"],
    ]) {
      expect(pair(typed).version, typed).toBe(meant);
    }
    for (const text of ["152.6.23.5x", "152.6.23.50x", "865.1x"]) {
      expect(decodeFirmwareText(text), text).toEqual({ kind: "unknown" });
    }
  });

  it("knows a number that isn't finished, and doesn't take it for one of Apple's", () => {
    const numbers = ["152.6.23.50", "31.6.505.190", "V310.1.865.10", "A5G_BY_G23_M05_ST", "03E_HR_V53", "2312191611"];
    for (const number of numbers) {
      for (let n = 4; n < number.length; n++) {
        const { kind } = decodeFirmwareText(number.slice(0, n));
        expect(["pair", "unfinished"], number.slice(0, n)).toContain(kind);
      }
    }
    expect(decodeFirmwareText("31.6.505")).toEqual({ kind: "unfinished" });
  });

  it("reads Huilian build times and product modes, and says when two models share one", () => {
    expect(ids(pair("2312191611"))).toEqual(["pro2-v54-huilian"]);
    expect(pair("2312191611").huilianMode).toBe("H2S Ultra");
    expect(ids(pair("2307011406")).sort()).toEqual(["airpods4-v2-huilian", "pro2-v54-huilian"]);
    expect(pair("2307011406").huilianMode).toBeNull();
    expect(pair("2508141530")).toMatchObject({ maker: "huilian", models: [] });
    expect(ids(pair("H2S Ultra"))).toEqual(["pro2-v54-huilian"]);
  });

  it("recognises what an iPhone shows as an imitated number", () => {
    const settings = "Model Name AirPods Pro 3 Model Number A3064 Serial Number ABCDEF1234 Version 8B40";
    expect(decodeFirmwareText(settings)).toEqual({ kind: "imitated", shell: "AirPods Pro 3" });
    for (const text of ["8B40", "7E93", "76.1.11", "MFHP4LL/A"]) {
      expect(decodeFirmwareText(text), text).toEqual({ kind: "imitated", shell: null });
    }
  });

  it.each(["", "   ", "hello", "iOS 27.1", "26.1", "18.5", "192.168.1.1", "1.2.3.4", "ABCDEF1234", "2599999999", "12"])(
    "does not guess from %j",
    (text) => expect(decodeFirmwareText(text)).toEqual({ kind: "unknown" }),
  );

  it("decodes every catalog version to its own model and finds that build again", () => {
    for (const f of COMMUNITY_FIRMWARES) {
      const s = pair(f.hrDeviceType ?? f.version);
      expect(ids(s), f.id).toContain(f.modelId);
      // One Huilian number is two builds for two versions of the earbuds, so it finds neither.
      if (!f.supersededBy && !dependsOnVersion(s)) expect(buildsFor(s).map((b) => b.id), f.id).toContain(f.id);
    }
  });
});

describe("subjectOfSession", () => {
  const connected = (session: object) =>
    subjectOfSession({ id: 1, kind: "webserial", settings: {}, ...session } as unknown as Session);

  it("names a Bluetrum pair as the header does, and doesn't take its equalizer for a firmware number", () => {
    const s = connected({ chipset: "bluetrum", info: { eqCaps: {}, modelNumber: "A3064", firmwareVersion: "EQv1 (12-band)" } });
    expect(s).toMatchObject({ models: [], name: "AirPods Pro 3 (Bluetrum)", version: null });
    expect(numberOf(s)).toBe("");
  });

  it("only names the board of an HR pair that says which one it is", () => {
    const hr = (otaVersion: string | null) => connected({ chipset: "hr", info: { chipCode: "03E", firmwareVersion: "HR", otaVersion } });
    expect(hr("A5G_BY_G23_M05_ST_007_20260122_L").hrProfile).toBe("A5G_BY_G23_M05_ST");
    expect(hr("03E_HR_V53_1_1_100503_20250901_L").hrProfile).toBeNull();
    expect(hr(null)).toMatchObject({ hrProfile: null, version: "HR" });
  });

  it("promises nothing to a pair that borrowed the number of another model", () => {
    for (const [firmwareVersion, company] of [
      ["31.3.45.121", "S45_cc ultra"],
      ["31.6.505.121", "S505_cc pro"],
      ["152.6.23.41", "H23_cc ultra max"],
    ]) {
      const info = { firmwareVersion, fotaModule: "AB1562A_L", buildInfo: [] };
      const tb = (fotaCompany: string) => connected({ chipset: "yfy", info: { ...info, fotaCompany } });
      expect(tb(company).board, firmwareVersion).toBe(company.split("_")[0]);
      const s = tb("Airoha_L");
      expect(s).toMatchObject({ models: [], board: null, borrowed: true, version: firmwareVersion });
      expect([buildsFor(s), heldBackFor(s)], firmwareVersion).toEqual([[], []]);
      expect(iosVerdict(s)).toEqual({ kind: "none" });
      expect(lineFor(s, firmwareVersion, [])).toBeNull();
    }
  });

  it("promises a headset with a borrowed number no popup and no Find Me", () => {
    const info = { firmwareVersion: "152.6.23.41", fotaCompany: "Airoha_L", fotaModule: "AB1562A_L", buildInfo: [] };
    const session = { chipset: "yfy", info, settings: { isAirPodsMax: true } } as unknown as Session;
    const s = subjectOfSession(session);
    expect(s).toMatchObject({ models: [], borrowed: true });
    const [max, unknown] = [describeSession(session).model, null].map((model) => abilities(s, model));
    for (const key of ["help.can.popup", "help.can.findMe"] as const) {
      expect(max, key).not.toContain(key);
      expect(unknown, key).toContain(key);
    }
  });
});

describe("links to one answer", () => {
  it("survive the round trip for every model and never carry pasted text", () => {
    for (const m of SUPPORTED_MODELS) {
      expect(ids(subjectFromToken(subjectToken(subjectOfModel(m)))!), m.id).toEqual([m.id]);
    }
    const s = pair("S/N ABCDEF1234 firmware V152.6.23.41.CC");
    expect(subjectToken(s)).toBe("152.6.23.41");
    expect(subjectFromToken("152.6.23.41")).toEqual(s);
    const hr = pair("03E_HR_V53_1_1_100503_20250901_L");
    expect(subjectFromToken(subjectToken(hr))).toEqual(hr);
    expect(subjectFromToken("nonsense")).toBeNull();
    expect(subjectFromToken(null)).toBeNull();
  });
});
