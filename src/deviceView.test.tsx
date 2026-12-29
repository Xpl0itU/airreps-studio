import fs from "node:fs";
import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it, vi } from "vitest";
import { buildsForPair } from "./firmware/compatible";
import { I18nProvider } from "./i18n";
import { MESSAGES } from "./testing/messages";
import { isCatalogEntryCompatible } from "./lib/fota";
import { checkHuilianSafetyGates, parseHuilianUpPackage } from "./lib/huilianFota";
import { COMMUNITY_FIRMWARES, SUPPORTED_MODELS } from "./lib/models";
import {
  HR_PROFILE_FAMILY_MODELS,
  HUILIAN_PRODUCT_MODE_MODELS,
  describeSession,
  inReport,
  resolveHuilianModel,
} from "./deviceView";
import type { HuilianDeviceInfo } from "./lib/huilian";
import type { Session } from "./session";

const state = vi.hoisted(() => ({ session: null as unknown }));
vi.mock("./session", () => ({
  useSession: () => ({
    session: state.session,
    disconnect: () => {},
    act: async () => {},
    pending: {},
    setModelsOpen: () => {},
    refreshBattery: async () => {},
    patchHrInfo: () => {},
    fotaLock: false,
  }),
  asYfy: () => null,
  errorMessage: (e: unknown) => String(e),
}));

const huilianInfo = (productModel: string, chipModel = "247B"): HuilianDeviceInfo => ({
  chipset: "huilian",
  chipModel,
  productModel,
  firmwareVersion: "2501160926",
  productType: "03",
  btAddress: "",
  serial: "",
  bluetoothName: "AirPods",
  batteryLeft: 80,
  batteryRight: 80,
  batteryCase: 60,
  leftConnected: true,
  rightConnected: true,
  supportsAnc: true,
  supportsAdaptive: false,
  supportsSpatial: false,
  supportsEq: true,
  supportsHearing: true,
});

const huilianSession = (productModel: string, chipModel?: string) =>
  ({
    id: 1,
    kind: "live",
    chipset: "huilian",
    connectedAt: 1,
    transportName: "test",
    hl: {},
    info: huilianInfo(productModel, chipModel),
    settings: {},
  }) as unknown as Session;

const huilianCatalog = COMMUNITY_FIRMWARES.filter((f) => f.huilianProductMode);

describe("Huilian model resolution", () => {
  it("leaves A12 Pro unrecognised instead of calling it Pro 2", () => {
    // A community report: AirPods 4 V2 Huilian, chip 247B, product mode "A12 Pro". Nothing in
    // the repo ties "A12 Pro" to a model, so Studio does not pick one.
    for (const productType of ["03", "04", ""]) {
      expect(
        resolveHuilianModel({ productModel: "A12 Pro", productType, chipModel: "247B" }),
        productType,
      ).toBeNull();
    }
    // Containing "Pro" (or "4") is never enough on its own.
    for (const mode of ["A12Pro", "X Pro", "Pro Max", "A4 Pro", "H9 Pro 2", "Gen 5"]) {
      expect(resolveHuilianModel({ productModel: mode, productType: "03" }), mode).toBeNull();
    }
    expect(resolveHuilianModel({ productModel: "", productType: "03" })).toBeNull();
  });

  it("resolves every catalog product mode to the model its catalog entries name", () => {
    const modes = new Set(huilianCatalog.map((f) => f.huilianProductMode));
    expect([...modes].sort()).toEqual(["A10", "A6 Pro", "A8", "H2S Ultra", "H2SPro"]);
    expect(HUILIAN_PRODUCT_MODE_MODELS.size).toBe(modes.size);
    for (const entry of huilianCatalog) {
      for (const spelling of [
        entry.huilianProductMode!,
        entry.huilianProductMode!.toLowerCase(),
        entry.huilianProductMode!.replace(/\s+/g, ""),
      ]) {
        expect(
          resolveHuilianModel({ productModel: spelling, productType: "03", chipModel: "SL6801" })?.id,
          `${entry.id}: ${spelling}`,
        ).toBe(entry.modelId);
      }
    }
  });

  it("keeps detecting Pro 3 by chip and by name", () => {
    for (const chipModel of ["H3Pro", "H3 Pro", "377H3", "377 H3"]) {
      for (const productModel of ["AirPods Pro", "", "A12 Pro", "H2S Ultra"]) {
        expect(
          resolveHuilianModel({ chipModel, productModel, productType: "03" })?.id,
          `${chipModel} / ${productModel}`,
        ).toBe("pro3-v7-huilian");
      }
    }
    for (const productModel of ["AirPods Pro 3", "Pro 3 Huilian", "Pro 3 V7 HL", "A3064", "A3065"]) {
      expect(resolveHuilianModel({ productModel, productType: "03" })?.id, productModel).toBe(
        "pro3-v7-huilian",
      );
    }
  });

  it("still reads the Apple names that firmware reports in place of a product mode", () => {
    expect(resolveHuilianModel({ productModel: "AirPods Pro", productType: "03" })?.id).toBe(
      "pro2-v54-huilian",
    );
    expect(resolveHuilianModel({ productModel: "AirPods Pro 2", productType: "03" })?.id).toBe(
      "pro2-v54-huilian",
    );
    expect(resolveHuilianModel({ productModel: "AirPods 4", productType: "04" })?.id).toBe(
      "airpods4-v2-huilian",
    );
    expect(resolveHuilianModel({ productModel: "A3056", productType: "04" })?.id).toBe(
      "airpods4-v2-huilian",
    );
  });

  it("recognizes H2S Turbo (277Pro Max, type 03) for display without adding it to catalog firmware locks", () => {
    expect(
      resolveHuilianModel({ productModel: "H2S Turbo", productType: "03", chipModel: "277Pro Max" })?.id,
    ).toBe("pro2-v54-huilian");
    expect(HUILIAN_PRODUCT_MODE_MODELS.has("h2sturbo")).toBe(false);
    expect(
      resolveHuilianModel({ productModel: "H2S Turbo", productType: "04", chipModel: "277Pro Max" }),
    ).toBeNull();
  });

  it("names H2S Ultra. (277, type 03) for display only, and offers it nothing made for the SL6801", () => {
    const seen = { productModel: "H2S Ultra.", productType: "03", chipModel: "277" };
    expect(resolveHuilianModel(seen)?.id).toBe("pro2-v54-huilian");
    expect(resolveHuilianModel({ ...seen, productType: "04" })).toBeNull();
    expect(resolveHuilianModel({ ...seen, chipModel: "SL6801" })).toBeNull();
    for (const entry of huilianCatalog) {
      expect(
        isCatalogEntryCompatible({
          sessionChipset: "huilian",
          connectedProject: null,
          connectedHrDeviceType: null,
          connectedHuilianProductMode: "H2S Ultra.",
          entryChipset: "huilian",
          entryProject: undefined,
          entryHrDeviceType: undefined,
          entryHuilianProductMode: entry.huilianProductMode,
        }),
        entry.id,
      ).toBe(false);
    }
  });

  it("names H3sProMax. (377H3, type 03) a Pro 2, although its chip is otherwise a Pro 3", () => {
    const seen = { productModel: "H3sProMax.", productType: "03", chipModel: "377H3" };
    expect(resolveHuilianModel(seen)?.id).toBe("pro2-v54-huilian");
    // Only the exact combination the report shows: anything else keeps the chip rule.
    expect(resolveHuilianModel({ ...seen, productType: "04" })?.id).toBe("pro3-v7-huilian");
    expect(resolveHuilianModel({ ...seen, productModel: "H3sProMax" })?.id).toBe("pro3-v7-huilian");
    expect(HUILIAN_PRODUCT_MODE_MODELS.has("h3spromax.")).toBe(false);
    // The Pro 2 builds are for the SL6801 pairs and must not follow the new name to this one.
    for (const entry of huilianCatalog) {
      expect(
        isCatalogEntryCompatible({
          sessionChipset: "huilian",
          connectedProject: null,
          connectedHrDeviceType: null,
          connectedHuilianProductMode: "H3sProMax.",
          entryChipset: "huilian",
          entryProject: undefined,
          entryHrDeviceType: undefined,
          entryHuilianProductMode: entry.huilianProductMode,
        }),
        entry.id,
      ).toBe(false);
    }
  });

  it.each(["247B", "247"])("names H3slimC (%s, type 03) for display only, and still offers it no firmware", (chipModel) => {
    const seen = { productModel: "H3slimC", productType: "03", chipModel };
    expect(resolveHuilianModel(seen)?.id).toBe("pro3-v7-huilian");
    // Only the exact combination the reports show, and never as a flashable product mode.
    expect(resolveHuilianModel({ ...seen, productType: "04" })).toBeNull();
    expect(resolveHuilianModel({ ...seen, chipModel: "277" })).toBeNull();
    expect(resolveHuilianModel({ ...seen, chipModel: "2477" })).toBeNull();
    expect(resolveHuilianModel({ ...seen, productModel: "H2slimC" })).toBeNull();
    expect(HUILIAN_PRODUCT_MODE_MODELS.has("h3slimc")).toBe(false);
    for (const entry of huilianCatalog) {
      expect(
        isCatalogEntryCompatible({
          sessionChipset: "huilian",
          connectedProject: null,
          connectedHrDeviceType: null,
          connectedHuilianProductMode: "H3slimC",
          entryChipset: "huilian",
          entryProject: undefined,
          entryHrDeviceType: undefined,
          entryHuilianProductMode: entry.huilianProductMode,
        }),
        entry.id,
      ).toBe(false);
    }
  });

  it("shows an unknown mode under a neutral name and picture, with no model", () => {
    const view = describeSession(huilianSession("A12 Pro"));
    expect(view.model).toBeNull();
    expect(view.unrecognizedModelCode).toBe("A12 Pro");
    expect(view.modelName).toBe("Huilian earbuds (A12 Pro)");
    expect(view.modelName).not.toMatch(/Pro 2|Pro 3|AirPods 4/);
    expect(view.image).toBe("./buds/airpods.webp");
    // Not the shape of the Pro or the Max, which would say what the pair is.
    for (const m of SUPPORTED_MODELS.filter((m) => /Pro|Max/.test(m.name))) {
      expect(view.image, m.id).not.toBe(m.image);
    }

    const known = describeSession(huilianSession("H2S Ultra", "SL6801"));
    expect(known.model?.id).toBe("pro2-v54-huilian");
    expect(known.unrecognizedModelCode).toBeNull();
  });

  it("is never offered a catalog .up, and a catalog .up loaded by hand is refused", async () => {
    for (const entry of huilianCatalog) {
      const model = SUPPORTED_MODELS.find((m) => m.id === entry.modelId)!;
      expect(
        isCatalogEntryCompatible({
          sessionChipset: "huilian",
          connectedProject: null,
          connectedHrDeviceType: null,
          connectedHuilianProductMode: "A12 Pro",
          entryChipset: model.chipset,
          entryProject: entry.targetProject ?? model.yfyProject,
          entryHrDeviceType: entry.hrDeviceType,
          entryHuilianProductMode: entry.huilianProductMode,
        }),
        entry.id,
      ).toBe(false);
    }
    // The manual file and official StarFun download paths both end in the product-mode gate.
    const files = new Set(huilianCatalog.map((f) => f.bundledUrl!.split("?")[0].replace(/^\.\//, "")));
    for (const rel of files) {
      const pkg = await parseHuilianUpPackage(new Uint8Array(fs.readFileSync(`public/${rel}`)));
      const gates = checkHuilianSafetyGates({
        pkg,
        livePartitionTable: null,
        deviceProductModel: "A12 Pro",
        deviceChipModel: "247B",
        deviceFirmwareVersion: "2501160926",
      });
      expect(gates.productModeOk, rel).toBe(false);
      expect(gates.productModeDetail, rel).toMatch(/A12 Pro/);
    }
  });

  it.each(["en", "zh"] as const)("shows the unrecognised name and a report link on Home in %s", async (locale) => {
    const { Stage } = await import("./home/Stage");
    const render = () =>
      renderToStaticMarkup(
        <I18nProvider initialLocale={locale}>
          <Stage session={state.session as Session} noise={undefined} />
        </I18nProvider>,
      );
    const m = MESSAGES[locale];

    state.session = huilianSession("A12 Pro");
    const unknown = render();
    expect(unknown).toContain(m["hero.huilianUnknownModel"].replace("{code}", "A12 Pro"));
    expect(unknown).toContain("data-unrecognized-model");
    expect(unknown).toContain(m["home.newModel.body"].slice(0, 20));
    expect(unknown).toContain(m["report.reportThis"]);
    expect(unknown).not.toMatch(/AirPods Pro 2 V5\.4/);

    state.session = huilianSession("H2S Ultra", "SL6801");
    const known = render();
    expect(known).not.toContain("data-unrecognized-model");
    expect(known).toContain("AirPods Pro 2</h1>");
  });
});

const hrSession = (otaVersion: string | null, chipCode: string) =>
  ({
    id: 2,
    kind: "live",
    chipset: "hr",
    connectedAt: 1,
    transportName: "test",
    hr: {},
    info: {
      chipset: "hr",
      chipCode,
      chipModel: "Airoha AB1563E · BullSuper",
      firmwareVersion: `${chipCode},1`,
      otaVersion,
      bluetoothName: "AirPods",
      serial: "",
      serialLeft: "",
      serialRight: "",
      batteryLeft: 80,
      batteryRight: 80,
      batteryCase: 60,
      batteryCharging: { left: false, right: false, case: false },
      leftConnected: true,
      rightConnected: true,
      productModel: null,
      manufacturer: null,
      hardwareVersion: null,
      caseHardwareVersion: null,
      caseSoftwareVersion: null,
      isTapLayout: false,
      supportsAnc: true,
      supportsHeadGestures: false,
      supportsConversationAwareness: false,
    },
    settings: {},
  }) as unknown as Session;

it("names the earbuds and their firmware for the log of a report", () => {
  expect(inReport(huilianSession("H2S Ultra", "SL6801"))).toMatch(/^AirPods Pro 2 V5\.4 .*, firmware \S/);
});

describe("HR model on Home", () => {
  it("shows an HR board Studio cannot place under a neutral name and picture", () => {
    const view = describeSession(hrSession("A6E_BY_G02_A6F_ST_009_20250705_L", "15E"));
    expect(view.model).toBeNull();
    expect(view.unrecognizedModelCode).toBe("A6E_BY_G02_A6F_ST");
    expect(view.modelName).toBe("HR earbuds (A6E_BY_G02_A6F_ST)");
    expect(view.modelName).not.toMatch(/Pro 2/);
    expect(view.image).toBe("./buds/airpods.webp");

    const known = describeSession(hrSession("A5G_BY_G23_M03_EQ2_012_20250715_L", "05E"));
    expect(known.model?.id).toBe("pro2-v53-hr");
    expect(known.unrecognizedModelCode).toBeNull();
  });

  it("names the G25 board for display only, and offers it no firmware", () => {
    const profile = "A5G_BY_G25_M05_ST";
    const session = hrSession(`${profile}_001_20250701_L`, "05E");
    expect(describeSession(session).model?.id).toBe("pro2-v53-hr");
    expect(describeSession(hrSession(`${profile}_001_20250701_L`, "15E")).model).toBeNull();
    expect(describeSession(hrSession("A5G_BY_G25_M03_ST_001_20250701_L", "05E")).model).toBeNull();
    expect(HR_PROFILE_FAMILY_MODELS.has("A5G_BY_G25")).toBe(false);
    expect(buildsForPair(session)).toEqual([]);
  });

  it.each(["en", "zh"] as const)("shows the HR unrecognised name and a report link in %s", async (locale) => {
    const { Stage } = await import("./home/Stage");
    const render = () =>
      renderToStaticMarkup(
        <I18nProvider initialLocale={locale}>
          <Stage session={state.session as Session} noise={undefined} />
        </I18nProvider>,
      );
    const m = MESSAGES[locale];

    state.session = hrSession("A6E_BY_G02_A6F_ST_009_20250705_L", "15E");
    const unknown = render();
    expect(unknown).toContain(m["hero.hrUnknownModel"].replace("{code}", "A6E_BY_G02_A6F_ST"));
    expect(unknown).toContain("data-unrecognized-model");
    expect(unknown).toContain(m["home.newModel.body"].slice(0, 20));
    expect(unknown).not.toMatch(/AirPods Pro 2 V5\.3/);

    state.session = hrSession("A5G_BY_G23_M05_ST_007_20260122_R", "05E");
    const known = render();
    expect(known).not.toContain("data-unrecognized-model");
    expect(known).toContain("AirPods Pro 2</h1>");
    expect(known).toContain("V5.3");
  });
});
