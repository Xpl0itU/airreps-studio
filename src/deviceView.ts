import { SUPPORTED_MODELS, type AirRepsModelSpec, type ChipsetFamily } from "./lib/models";
import type { HuilianDeviceInfo } from "./lib/huilian";
import type { Chipset, Session } from "./session";
import { resolveModel } from "./util";

/** Chipset-agnostic snapshot of the connected earbuds, used by hero, QC card and tabs. */
export interface DeviceView {
  chipset: Chipset;
  /** Catalog chipset family (drives the yellow TB / blue Huilian / teal HR accents). */
  family: ChipsetFamily;
  model: AirRepsModelSpec | null;
  modelName: string;
  /** Large store render — hero showcases only. */
  image: string;
  /** Small Apple-style white SVG glyph — inline icons and diagrams. */
  iconSvg: string;
  /** Rounded chipset app logo. */
  chipIcon: string;
  chipLabel: string;
  firmware: string | null;
  sdk: string | null;
  buildDate: string | null;
  serial: string | null;
  btName: string | null;
  modelNumber: string | null;
  mac: string | null;
  battery: {
    left: number | null;
    right: number | null;
    case: number | null;
    /** True when the device reported real left/right values (not just primary/partner). */
    hasLR: boolean;
    primary: number | null;
    partner: number | null;
  };
  linked: boolean;
  /** True for single-unit over-ear headsets (e.g. AB1561M AirPods Max H20/H21/H22/H23/H230). */
  singleUnit: boolean;
  verifiedLabel: string;
  isDemo: boolean;
  /** Session is the in-Studio emulator's virtual device (no real hardware). */
  isEmulator: boolean;
}

export function resolveHuilianModel(
  info: Pick<HuilianDeviceInfo, "productModel" | "productType"> & {
    chipModel?: string;
  },
): AirRepsModelSpec | null {
  const p = (info.productModel ?? "").toLowerCase();
  const c = (info.chipModel ?? "").toLowerCase();
  const byId = (id: string) => SUPPORTED_MODELS.find((m) => m.id === id) ?? null;
  // AirPods Pro 3 V7/V6 Huilian uses the H3Pro / 377H3 chip, even when firmware still reports
  // generic productType "03" ("AirPods Pro") or productModel "AirPods Pro" without "3".
  if (
    /pro\s*3|\bv7\b|\bv6\b|a306[345]/i.test(p) ||
    /\bh3\s*pro\b|377\s*h3|\bh3\b/i.test(c)
  ) {
    return byId("pro3-v7-huilian");
  }
  if (/airpods\s*4|gen\s*5|\b4\b|a305\d/i.test(p)) {
    return byId("airpods4-v2-huilian");
  }
  if (/pro/.test(p) || info.productType === "03") {
    return byId("pro2-v54-huilian");
  }
  return byId("pro3-v7-huilian");
}

export function describeSession(s: Session): DeviceView {
  if (s.chipset === "hr") {
    const i = s.info;
    const model = SUPPORTED_MODELS.find((m) => m.id === "pro2-v53-hr") ?? null;
    return {
      chipset: "hr",
      family: "airoha-hr",
      model,
      modelName: model?.name ?? "HR Airoha earbuds",
      image: model?.image ?? "./buds/airpods-pro-2.png",
      iconSvg: model?.iconSvg ?? "./buds/airpods-pro.svg",
      chipIcon: model?.chipIcon ?? "./chips/bullsuper.png",
      chipLabel: i.chipModel,
      firmware: i.firmwareVersion || null,
      sdk: null,
      buildDate: null,
      serial: i.serial || null,
      btName: i.bluetoothName || null,
      modelNumber: null,
      mac: null,
      battery: {
        left: i.batteryLeft,
        right: i.batteryRight,
        case: i.batteryCase,
        hasLR: i.batteryLeft !== null || i.batteryRight !== null,
        primary: i.batteryLeft,
        partner: i.batteryRight,
      },
      linked: i.leftConnected && i.rightConnected,
      singleUnit: false,
      verifiedLabel: "BullSuper HR AT+CB handshake verified",
      isDemo: s.kind === "demo",
      isEmulator: s.kind === "emulator",
    };
  }
  if (s.chipset === "huilian") {
    const i = s.info;
    const model = resolveHuilianModel(i);
    return {
      chipset: "huilian",
      family: "huilian",
      model,
      modelName: model?.name ?? i.productModel ?? "Huilian earbuds",
      image: model?.image ?? "./buds/airpods-pro-3.png",
      iconSvg: model?.iconSvg ?? "./buds/airpods-pro.svg",
      chipIcon: model?.chipIcon ?? "./chips/starfun.png",
      chipLabel: `Huilian ${i.chipModel} · StarFun`,
      firmware: i.firmwareVersion || null,
      sdk: null,
      buildDate: null,
      serial: i.serial || null,
      btName: i.bluetoothName || null,
      modelNumber: i.productModel || null,
      mac: i.btAddress || null,
      battery: {
        left: i.batteryLeft,
        right: i.batteryRight,
        case: i.batteryCase,
        hasLR: i.batteryLeft !== null || i.batteryRight !== null,
        primary: i.batteryLeft,
        partner: i.batteryRight,
      },
      linked: i.leftConnected && i.rightConnected,
      singleUnit: false,
      verifiedLabel: "Huilian LFSR handshake verified",
      isDemo: s.kind === "demo",
      isEmulator: s.kind === "emulator",
    };
  }
  const i = s.info;
  const model = resolveModel(i.firmwareVersion, {
    isAirPodsMax: s.settings.isAirPodsMax,
    modelNumber: i.modelNumber,
    sdkVersion: i.sdkVersion,
    buildInfo: i.buildInfo,
    fotaCompany: i.fotaCompany,
    fotaModule: i.fotaModule,
  });
  const build = i.buildInfo.find((x) => /\d{4}\/\d{2}\/\d{2}/.test(x)) ?? null;
  const singleUnit = Boolean(
    (s.settings.isAirPodsMax || model?.category === "max") &&
      (!i.peer || (i.batteryLeft === null) !== (i.batteryRight === null)),
  );
  return {
    chipset: "yfy",
    family: model?.chipset ?? "airoha-yfy",
    model,
    modelName: model?.name ?? "YFY Airoha earbuds",
    image: model?.image ?? "./buds/airpods-pro-3.png",
    iconSvg: model?.iconSvg ?? "./buds/airpods-pro.svg",
    chipIcon: model?.chipIcon ?? "./chips/flycc.png",
    chipLabel: model?.chipLabel ?? "Airoha · YFY",
    firmware: i.firmwareVersion,
    sdk: i.sdkVersion?.replace("IoT_SDK_for_BT_Audio_", "") ?? null,
    buildDate: build ? build.slice(0, 10) : null,
    serial: i.serial,
    btName: i.bluetoothName,
    modelNumber: i.modelNumber,
    mac: null,
    battery: {
      left: i.batteryLeft,
      right: i.batteryRight,
      case: i.batteryCase,
      hasLR: i.batteryLeft !== null || i.batteryRight !== null,
      primary: i.batteryAgent,
      partner: i.batteryPartner,
    },
    linked: Boolean(i.peer),
    singleUnit,
    verifiedLabel: "YFY 0x2100 handshake verified",
    isDemo: s.kind === "demo",
      isEmulator: s.kind === "emulator",
  };
}
